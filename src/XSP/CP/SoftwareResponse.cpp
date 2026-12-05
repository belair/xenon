#include "xenon/XSP/CP/SoftwareResponse.hpp"

#include <utility>

namespace xenon::cp {

atx::Response SoftwareResponse::success(
    const atx::Request& request, std::uint8_t responder, std::string result) {
    return {atx::PROTOCOL_VERSION, request.request_id, responder,
            atx::Operation::response, request.operation,
            atx::Status::success, std::move(result), std::nullopt};
}

atx::Response SoftwareResponse::failure(
    const atx::Request& request, std::uint8_t responder,
    std::string code, std::string message) {
    return {atx::PROTOCOL_VERSION, request.request_id, responder,
            atx::Operation::error, request.operation,
            atx::Status::failure, {},
            atx::Error{std::move(code), std::move(message)}};
}

atx::Response SoftwareResponse::from_result(
    const atx::Request& request, std::uint8_t responder,
    const ProcessorResult& result) {
    if (result.succeeded) {
        return success(request, responder, result.value);
    }
    return failure(request, responder, result.error.code, result.error.message);
}

} // namespace xenon::cp
