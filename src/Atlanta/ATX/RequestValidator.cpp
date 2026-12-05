#include "xenon/Atlanta/ATX/RequestValidator.hpp"
#include "xenon/Atlanta/ATX/Limits.hpp"

namespace xenon::atx {
std::optional<ValidationError> RequestValidator::validate(const Request& request) noexcept {
    if (request.version != PROTOCOL_VERSION)
        return ValidationError{"unsupported_version", "ATX protocol version is not supported"};
    if (request.request_id.empty())
        return ValidationError{"missing_request_id", "ATX request ID must not be empty"};
    if (request.request_id.size() > MAX_REQUEST_ID_SIZE)
        return ValidationError{"request_id_too_large", "ATX request ID exceeds the protocol limit"};
    if (request.payload.size() > MAX_PAYLOAD_SIZE)
        return ValidationError{"payload_too_large", "ATX payload exceeds the protocol limit"};
    if (!is_request_operation(request.operation))
        return ValidationError{"invalid_operation", "Response operations cannot be submitted as requests"};
    if (!is_known_destination(destination_address(request.destination)))
        return ValidationError{"unknown_destination", "ATX destination address is not registered"};
    return std::nullopt;
}
}
