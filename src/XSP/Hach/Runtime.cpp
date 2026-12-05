#include "xenon/XSP/Hach/Runtime.hpp"

#include "xenon/XSP/CP/SoftwareResponse.hpp"

namespace xenon::hach {

std::uint8_t Runtime::address() const noexcept {
    return atx::HACH_ADDRESS;
}

atx::Response Runtime::handle(const atx::Request& request) {
    return cp::SoftwareResponse::from_result(
        request, address(), processor_.execute(request));
}

bool Runtime::is_running() const {
    return processor_.is_running();
}

} // namespace xenon::hach
