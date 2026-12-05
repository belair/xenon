#include "xenon/Atlanta/ATX/BinaryCodec.hpp"
#include "xenon/Atlanta/ATX/Address.hpp"
#include "xenon/Atlanta/ATX/Limits.hpp"
#include <utility>

namespace xenon::atx {
namespace {
constexpr std::size_t REQUEST_HEADER_SIZE = 9;
constexpr std::size_t RESPONSE_HEADER_SIZE = 18;
void write_u16(std::vector<std::uint8_t>& out, std::uint16_t value) {
    out.push_back(static_cast<std::uint8_t>((value >> 8U) & 0xffU));
    out.push_back(static_cast<std::uint8_t>(value & 0xffU));
}
void write_u32(std::vector<std::uint8_t>& out, std::uint32_t value) {
    out.push_back(static_cast<std::uint8_t>((value >> 24U) & 0xffU));
    out.push_back(static_cast<std::uint8_t>((value >> 16U) & 0xffU));
    out.push_back(static_cast<std::uint8_t>((value >> 8U) & 0xffU));
    out.push_back(static_cast<std::uint8_t>(value & 0xffU));
}
std::uint16_t read_u16(std::span<const std::uint8_t> data, std::size_t at) {
    return static_cast<std::uint16_t>((static_cast<std::uint16_t>(data[at]) << 8U) | data[at + 1]);
}
std::uint32_t read_u32(std::span<const std::uint8_t> data, std::size_t at) {
    return (static_cast<std::uint32_t>(data[at]) << 24U) |
           (static_cast<std::uint32_t>(data[at + 1]) << 16U) |
           (static_cast<std::uint32_t>(data[at + 2]) << 8U) |
           static_cast<std::uint32_t>(data[at + 3]);
}
void append_text(std::vector<std::uint8_t>& out, const std::string& value) {
    out.insert(out.end(), value.begin(), value.end());
}
bool valid_status(std::uint8_t value) {
    return value == static_cast<std::uint8_t>(Status::success) ||
           value == static_cast<std::uint8_t>(Status::failure);
}
}
std::vector<std::uint8_t> BinaryCodec::encode(const Request& request) {
    if (request.version != PROTOCOL_VERSION ||
        !is_known_destination(destination_address(request.destination)) ||
        !is_request_operation(request.operation) ||
        request.request_id.empty() ||
        request.request_id.size() > MAX_REQUEST_ID_SIZE ||
        request.payload.size() > MAX_PAYLOAD_SIZE) return {};
    std::vector<std::uint8_t> output;
    output.reserve(REQUEST_HEADER_SIZE + request.request_id.size() + request.payload.size());
    output.push_back(request.version);
    output.push_back(destination_address(request.destination));
    output.push_back(static_cast<std::uint8_t>(request.operation));
    write_u16(output, static_cast<std::uint16_t>(request.request_id.size()));
    write_u32(output, static_cast<std::uint32_t>(request.payload.size()));
    append_text(output, request.request_id);
    append_text(output, request.payload);
    return output;
}
DecodeResult BinaryCodec::decode(std::span<const std::uint8_t> data) {
    if (data.size() < REQUEST_HEADER_SIZE) return {std::nullopt, "frame_too_short"};
    const auto id_size = static_cast<std::size_t>(read_u16(data, 3));
    const auto payload_size = static_cast<std::size_t>(read_u32(data, 5));
    if (payload_size > MAX_PAYLOAD_SIZE) return {std::nullopt, "payload_too_large"};
    if (data.size() != REQUEST_HEADER_SIZE + id_size + payload_size)
        return {std::nullopt, "frame_size_mismatch"};
    if (data[0] != PROTOCOL_VERSION) return {std::nullopt, "unsupported_protocol_version"};
    if (!is_known_destination(data[1])) return {std::nullopt, "unknown_destination"};
    const auto operation = static_cast<Operation>(data[2]);
    if (!is_request_operation(operation)) return {std::nullopt, "invalid_request_operation"};
    const auto id_begin = data.begin() + static_cast<std::ptrdiff_t>(REQUEST_HEADER_SIZE);
    const auto payload_begin = id_begin + static_cast<std::ptrdiff_t>(id_size);
    Request request;
    request.version = data[0];
    request.destination = static_cast<Destination>(data[1]);
    request.operation = operation;
    request.request_id.assign(id_begin, payload_begin);
    request.payload.assign(payload_begin, data.end());
    if (request.request_id.empty()) return {std::nullopt, "empty_request_id"};
    return {std::move(request), {}};
}
std::vector<std::uint8_t> BinaryCodec::encode(const Response& response) {
    const std::string empty;
    const auto& error_code = response.error ? response.error->code : empty;
    const auto& error_message = response.error ? response.error->message : empty;
    if (response.version != PROTOCOL_VERSION ||
        !is_known_destination(response.responder) ||
        !is_request_operation(response.request_operation) ||
        (response.operation != Operation::response && response.operation != Operation::error) ||
        !valid_status(static_cast<std::uint8_t>(response.status)) ||
        ((response.status == Status::failure) != response.error.has_value()) ||
        ((response.operation == Operation::error) != (response.status == Status::failure)) ||
        response.request_id.empty() ||
        response.request_id.size() > MAX_REQUEST_ID_SIZE ||
        response.result.size() > MAX_RESULT_SIZE ||
        error_code.size() > MAX_ERROR_CODE_SIZE ||
        error_message.size() > MAX_ERROR_MESSAGE_SIZE) return {};
    std::vector<std::uint8_t> output;
    output.reserve(RESPONSE_HEADER_SIZE + response.request_id.size() + response.result.size() +
                   error_code.size() + error_message.size());
    output.push_back(response.version);
    output.push_back(response.responder);
    output.push_back(static_cast<std::uint8_t>(response.operation));
    output.push_back(static_cast<std::uint8_t>(response.request_operation));
    output.push_back(static_cast<std::uint8_t>(response.status));
    output.push_back(response.error ? 1U : 0U);
    write_u16(output, static_cast<std::uint16_t>(response.request_id.size()));
    write_u32(output, static_cast<std::uint32_t>(response.result.size()));
    write_u16(output, static_cast<std::uint16_t>(error_code.size()));
    write_u32(output, static_cast<std::uint32_t>(error_message.size()));
    append_text(output, response.request_id);
    append_text(output, response.result);
    append_text(output, error_code);
    append_text(output, error_message);
    return output;
}
ResponseDecodeResult BinaryCodec::decode_response(std::span<const std::uint8_t> data) {
    if (data.size() < RESPONSE_HEADER_SIZE) return {std::nullopt, "frame_too_short"};
    const auto id_size = static_cast<std::size_t>(read_u16(data, 6));
    const auto result_size = static_cast<std::size_t>(read_u32(data, 8));
    const auto code_size = static_cast<std::size_t>(read_u16(data, 12));
    const auto message_size = static_cast<std::size_t>(read_u32(data, 14));
    if (result_size > MAX_RESULT_SIZE || message_size > MAX_ERROR_MESSAGE_SIZE)
        return {std::nullopt, "field_too_large"};
    if (data[0] != PROTOCOL_VERSION) return {std::nullopt, "unsupported_protocol_version"};
    if (!is_known_destination(data[1])) return {std::nullopt, "unknown_responder"};
    if (data[2] != static_cast<std::uint8_t>(Operation::response) &&
        data[2] != static_cast<std::uint8_t>(Operation::error))
        return {std::nullopt, "invalid_response_operation"};
    if (!is_request_operation(static_cast<Operation>(data[3])))
        return {std::nullopt, "invalid_original_operation"};
    if (!valid_status(data[4]) || data[5] > 1U)
        return {std::nullopt, "invalid_response_flags"};
    const auto expected = RESPONSE_HEADER_SIZE + id_size + result_size + code_size + message_size;
    if (data.size() != expected) return {std::nullopt, "frame_size_mismatch"};
    auto cursor = data.begin() + static_cast<std::ptrdiff_t>(RESPONSE_HEADER_SIZE);
    Response response;
    response.version = data[0];
    response.responder = data[1];
    response.operation = static_cast<Operation>(data[2]);
    response.request_operation = static_cast<Operation>(data[3]);
    response.status = static_cast<Status>(data[4]);
    response.request_id.assign(cursor, cursor + static_cast<std::ptrdiff_t>(id_size));
    cursor += static_cast<std::ptrdiff_t>(id_size);
    response.result.assign(cursor, cursor + static_cast<std::ptrdiff_t>(result_size));
    cursor += static_cast<std::ptrdiff_t>(result_size);
    std::string error_code(cursor, cursor + static_cast<std::ptrdiff_t>(code_size));
    cursor += static_cast<std::ptrdiff_t>(code_size);
    std::string error_message(cursor, cursor + static_cast<std::ptrdiff_t>(message_size));
    if (response.request_id.empty()) return {std::nullopt, "empty_request_id"};
    if (data[5] == 1U) {
        response.error = Error{std::move(error_code), std::move(error_message)};
    } else if (code_size != 0U || message_size != 0U) {
        return {std::nullopt, "unexpected_error_fields"};
    }
    if ((response.status == Status::failure) != response.error.has_value() ||
        ((response.operation == Operation::error) != (response.status == Status::failure)))
        return {std::nullopt, "response_status_mismatch"};
    return {std::move(response), {}};
}
}
