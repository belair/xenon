#include "xenon/XSP/CP/Endpoint.hpp"

#include "xenon/XSP/CP/SoftwareResponse.hpp"

namespace xenon::cp {

std::uint8_t Endpoint::address() const noexcept {
    return atx::CP_ADDRESS;
}

atx::Response Endpoint::handle(const atx::Request& request) {
    if (request.operation != atx::Operation::process) {
        return SoftwareResponse::failure(
            request, address(), "unsupported_cp_operation",
            "CP currently accepts process requests only");
    }

    return SoftwareResponse::success(request, address(), request.payload);
}

} // namespace xenon::cp
