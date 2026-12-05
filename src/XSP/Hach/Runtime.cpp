#include "xenon/XSP/Hach/Runtime.hpp"

#include "xenon/Atlanta/ATX/Address.hpp"
#include "xenon/XSP/Hach/SoftwareResponse.hpp"

namespace xenon::hach {

std::uint8_t Runtime::address() const noexcept {
    return atx::HACH_ADDRESS;
}

atx::Response Runtime::handle(const atx::Request& request) {
    const auto result = processor_.execute(request);

    return SoftwareResponse::from_result(request, result);
}

bool Runtime::is_running() const {
    return processor_.is_running();
}

}
