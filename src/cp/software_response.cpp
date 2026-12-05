#include "xenon/cp/software_response.hpp"

#include <utility>

namespace xenon::cp {

atx::Response SoftwareResponse::success(
    const atx::Request& request, std::string result) {
    return {atx::protocol_version, request.request_id, atx::Operation::response,
            request.operation, atx::Status::success, std::move(result), std::nullopt};
}

atx::Response SoftwareResponse::failure(
    const atx::Request& request, std::string code, std::string message) {
    return {atx::protocol_version, request.request_id, atx::Operation::error,
            request.operation, atx::Status::failure, {},
            atx::Error{std::move(code), std::move(message)}};
}

atx::Response SoftwareResponse::from_result(
    const atx::Request& request, const ProcessorResult& result) {
    if (result.succeeded) {
        return success(request, result.value);
    }
    return failure(request, result.error.code, result.error.message);
}

} // namespace xenon::cp
