#include "xenon/Atlanta/ATX/RequestValidator.hpp"
namespace xenon::atx {
std::optional<ValidationError> RequestValidator::validate(const Request& r) noexcept {
if(r.version!=PROTOCOL_VERSION)return ValidationError{"unsupported_version","ATX protocol version is not supported"};
if(r.request_id.empty())return ValidationError{"missing_request_id","ATX request ID must not be empty"};
if(!is_request_operation(r.operation))return ValidationError{"invalid_operation","Response operations cannot be submitted as requests"};
if(!is_known_destination(destination_address(r.destination)))return ValidationError{"unknown_destination","ATX destination address is not registered"};
return std::nullopt;
}
}