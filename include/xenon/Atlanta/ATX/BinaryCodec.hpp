#pragma once
#include "xenon/Atlanta/ATX/Request.hpp"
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

class BinaryCodec final {
public:
    [[nodiscard]] static std::vector<std::uint8_t> encode(const Request&);
    [[nodiscard]] static DecodeResult decode(std::span<const std::uint8_t>);
};
}
