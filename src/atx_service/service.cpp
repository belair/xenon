#include "xenon/atx_service/service.hpp"

#include "xenon/cp/software_response.hpp"

namespace xenon::atx_service {

Service::Service(xsp::Processor& processor) noexcept : processor_(processor) {}

atx::Response Service::dispatch(const atx::Request& request) const {
    if (request.version != atx::protocol_version) {
        return cp::SoftwareResponse::failure(
            request, "unsupported_version", "ATX protocol version is not supported");
    }
    if (request.request_id.empty()) {
        return cp::SoftwareResponse::failure(
            request, "missing_request_id", "ATX request ID must not be empty");
    }
    if (!atx::is_request_operation(request.operation)) {
        return cp::SoftwareResponse::failure(
            request, "invalid_operation", "ATX operation is not valid in a request");
    }

    const auto result = processor_.execute(request);
    return cp::SoftwareResponse::from_result(request, result);
}

} // namespace xenon::atx_service
