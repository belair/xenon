#include "xenon/XSP/Application.hpp"

#include <chrono>
#include <csignal>
#include <cstdlib>
#include <iostream>
#include <thread>

#ifdef XENON_HAS_DPP
#include "xenon/Atlanta/DppGateway.hpp"
#endif

namespace {
volatile std::sig_atomic_t shutdown_requested = 0;

void request_shutdown(int) {
    shutdown_requested = 1;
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

    xenon::xsp::Application application;
    if (!succeeded(application.initialize())) return 1;

#ifdef XENON_HAS_DPP
    const char* token = std::getenv("XENON_DISCORD_TOKEN");
    if (token == nullptr || *token == '\0') {
        std::cerr << "XENON_DISCORD_TOKEN is required.\n";
        static_cast<void>(application.shutdown());
        return 2;
    }

    xenon::atlanta::DppGateway gateway{token};
    if (!application.start_transport(gateway)) {
        std::cerr << "Unable to start the Discord Gateway.\n";
        static_cast<void>(application.shutdown());
        return 3;
    }

    std::cout << "Xenon is ready. Discord Gateway is starting.\n";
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
