#include "xenon/XSP/Application.hpp"

#include <chrono>
#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <thread>
#include <utility>

#ifdef XENON_HAS_DPP
#include "xenon/Atlanta/DppGateway.hpp"
#endif

namespace {
volatile std::sig_atomic_t shutdown_requested = 0;

void request_shutdown(int) {
    shutdown_requested = 1;
}

std::string trim(std::string value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

bool load_dotenv(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        line = trim(std::move(line));
        if (line.empty() || line.front() == '#') continue;
        if (line.rfind("export ", 0) == 0) line = trim(line.substr(7));

        const auto separator = line.find('=');
        if (separator == std::string::npos) continue;

        const std::string key = trim(line.substr(0, separator));
        std::string value = trim(line.substr(separator + 1));
        if (key != "DISCORD_TOKEN") continue;

        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        } else {
            const auto comment = value.find(" #");
            if (comment != std::string::npos) value = trim(value.substr(0, comment));
        }

        // An explicitly exported process variable takes precedence over .env.
        if (std::getenv(key.c_str()) != nullptr) continue;
#ifdef _WIN32
        _putenv_s(key.c_str(), value.c_str());
#else
        setenv(key.c_str(), value.c_str(), 0);
#endif
    }
    return true;
}

bool succeeded(const xenon::atx::Response& response) {
    if (response.status == xenon::atx::Status::success) return true;
    std::cerr << "Xenon operation failed";
    if (response.error) std::cerr << ": " << response.error->message;
    std::cerr << '\n';
    return false;
}
}

int main() {
    std::signal(SIGINT, request_shutdown);
    std::signal(SIGTERM, request_shutdown);

    static_cast<void>(load_dotenv(".env"));

    xenon::xsp::Application application;
    if (!succeeded(application.initialize())) return 1;

#ifdef XENON_HAS_DPP
    const char* token = std::getenv("DISCORD_TOKEN");
    if (token == nullptr || *token == '\0') {
        std::cerr << "DISCORD_TOKEN is missing. Add it to .env or the process environment.\n";
        static_cast<void>(application.shutdown());
        return 2;
    }

    xenon::atlanta::DppGateway gateway{token};
    if (!application.start_transport(gateway)) {
        std::cerr << "Unable to start the Discord Gateway.\n";
        static_cast<void>(application.shutdown());
        return 3;
    }

    std::cout << "Xenon Discord Gateway is starting.\n";
#else
    std::cerr << "Xenon was built without D++ support. Install D++ and rebuild to enable Discord.\n";
    static_cast<void>(application.shutdown());
    return 4;
#endif

    while (shutdown_requested == 0 && application.is_running()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return succeeded(application.shutdown()) ? 0 : 1;
}
