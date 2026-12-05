#pragma once

#include "xenon/Atlanta/ATX/Protocol.hpp"

#include <string>

namespace xenon::cp {

struct ProcessorResult {
    bool succeeded{true};
    std::string value;
    atx::Error error;
};

class SoftwareResponse final {
public:
    [[nodiscard]] static atx::Response success(
        const atx::Request& request, std::uint8_t responder, std::string result);
    [[nodiscard]] static atx::Response failure(
        const atx::Request& request, std::uint8_t responder,
        std::string code, std::string message);
    [[nodiscard]] static atx::Response from_result(
        const atx::Request& request, std::uint8_t responder,
        const ProcessorResult& result);
};

} // namespace xenon::cp
