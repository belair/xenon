#include "xenon/Atlanta/ATX/BinaryCodec.hpp"
#include "xenon/Atlanta/ATX/Address.hpp"
#include <limits>

namespace xenon::atx {
namespace {
constexpr std::size_t HEADER_SIZE = 9;
constexpr std::uint32_t MAX_PAYLOAD_SIZE = 4U * 1024U * 1024U;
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
}
std::vector<std::uint8_t> BinaryCodec::encode(const Request& request) {
    if (request.request_id.size() > std::numeric_limits<std::uint16_t>::max() ||
        request.payload.size() > MAX_PAYLOAD_SIZE) return {};
    std::vector<std::uint8_t> output;
    output.reserve(HEADER_SIZE + request.request_id.size() + request.payload.size());
    output.push_back(request.version);
    output.push_back(destination_address(request.destination));
    output.push_back(static_cast<std::uint8_t>(request.operation));
    write_u16(output, static_cast<std::uint16_t>(request.request_id.size()));
    write_u32(output, static_cast<std::uint32_t>(request.payload.size()));
    output.insert(output.end(), request.request_id.begin(), request.request_id.end());
    output.insert(output.end(), request.payload.begin(), request.payload.end());
    return output;
}
DecodeResult BinaryCodec::decode(std::span<const std::uint8_t> data) {
    if (data.size() < HEADER_SIZE) return {std::nullopt, "frame_too_short"};
    const auto id_size = static_cast<std::size_t>(read_u16(data, 3));
    const auto payload_size = static_cast<std::size_t>(read_u32(data, 5));
    if (payload_size > MAX_PAYLOAD_SIZE) return {std::nullopt, "payload_too_large"};
    if (data.size() != HEADER_SIZE + id_size + payload_size) return {std::nullopt, "frame_size_mismatch"};
    if (data[0] != PROTOCOL_VERSION) return {std::nullopt, "unsupported_protocol_version"};
    if (!is_known_destination(data[1])) return {std::nullopt, "unknown_destination"};
    const auto operation = static_cast<Operation>(data[2]);
    if (!is_request_operation(operation)) return {std::nullopt, "invalid_request_operation"};
    const auto id_begin = data.begin() + static_cast<std::ptrdiff_t>(HEADER_SIZE);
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
}
