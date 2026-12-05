#include "xenon/Atlanta/ATXService.hpp"

#include "xenon/XSP/CP/SoftwareResponse.hpp"

namespace xenon::atx_service {

Service::Service(atx::Endpoint& cp, atx::Endpoint& hach)
    : cp_(cp), hach_(hach) {}

atx::Response Service::dispatch(const atx::Request& request) {
    const std::lock_guard lock{dispatch_mutex_};

    if (request.version != atx::PROTOCOL_VERSION) {
        return cp::SoftwareResponse::failure(
            request, atx::destination_address(request.destination),
            "unsupported_version", "ATX protocol version is not supported");
    }
    if (request.request_id.empty()) {
        return cp::SoftwareResponse::failure(
            request, atx::destination_address(request.destination),
            "missing_request_id", "ATX request ID must not be empty");
    }
    if (!atx::is_request_operation(request.operation)) {
        return cp::SoftwareResponse::failure(
            request, atx::destination_address(request.destination),
            "invalid_operation", "ATX response operations cannot be sent as requests");
    }

    const auto target = atx::destination_address(request.destination);
    if (!atx::is_known_destination(target)) {
        return cp::SoftwareResponse::failure(
            request, target, "unknown_destination", "ATX destination address is not registered");
    }

    // Exactly one endpoint is selected for this request. No broadcast or fan-out.
    auto& endpoint = target == atx::CP_ADDRESS ? cp_ : hach_;
    if (endpoint.address() != target) {
        return cp::SoftwareResponse::failure(
            request, target, "endpoint_address_mismatch",
            "The selected ATX endpoint does not own the requested address");
    }

    return endpoint.handle(request);
}

} // namespace xenon::atx_service
