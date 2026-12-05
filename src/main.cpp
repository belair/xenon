#include "xenon/XSP/Application.hpp"

#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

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

    std::cout << "Xenon foundation ready\n";
    std::cout << "Runtime active. Send SIGINT or SIGTERM to stop.\n";

    while (shutdown_requested == 0 && application.is_running()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return succeeded(application.shutdown()) ? 0 : 1;
}
