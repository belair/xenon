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

    // Context is optional per request, but every supplied field must use a
    // registered numeric ID and may appear only once.
    for (std::size_t i = 0; i < request.context.size(); ++i) {
        const auto field_id = request.context[i].field_id;
        if (!atx::is_known_context_field(field_id)) {
            return cp::SoftwareResponse::failure(
                request, "unknown_context_field", "ATX context contains an unknown numeric field ID");
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (request.context[j].field_id == field_id) {
                return cp::SoftwareResponse::failure(
                    request, "duplicate_context_field", "ATX context field IDs must be unique per request");
            }
        }
    }

    const auto result = processor_.execute(request);
    return cp::SoftwareResponse::from_result(request, result);
}

} // namespace xenon::atx_service
