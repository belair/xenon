#pragma once
#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace xenon::atx {
struct DecodeResult final {
    std::optional<Request> request;
    std::string error;
    [[nodiscard]] explicit operator bool() const noexcept { return request.has_value(); }
};
struct ResponseDecodeResult final {
    std::optional<Response> response;
    std::string error;
    [[nodiscard]] explicit operator bool() const noexcept { return response.has_value(); }
};
class BinaryCodec final {
public:
    [[nodiscard]] static std::vector<std::uint8_t> encode(const Request&);
    [[nodiscard]] static DecodeResult decode(std::span<const std::uint8_t>);
    [[nodiscard]] static std::vector<std::uint8_t> encode(const Response&);
    [[nodiscard]] static ResponseDecodeResult decode_response(std::span<const std::uint8_t>);
};
}
