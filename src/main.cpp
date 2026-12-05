#include "xenon/XSP/Application.hpp"
#include <iostream>

int main() {
    xenon::xsp::Application application;
    const auto startup = application.initialize();
    if (startup.status != xenon::atx::Status::success) {
        std::cerr << "Xenon startup failed";
        if (startup.error) std::cerr << ": " << startup.error->message;
        std::cerr << '\n';
        return 1;
    }
    std::cout << "Xenon foundation ready\n";
    return 0;
}
