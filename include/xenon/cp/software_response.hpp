#pragma once

#include "xenon/atx/protocol.hpp"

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
        const atx::Request& request, std::string result);
    [[nodiscard]] static atx::Response failure(
        const atx::Request& request, std::string code, std::string message);
    [[nodiscard]] static atx::Response from_result(
        const atx::Request& request, const ProcessorResult& result);
};

} // namespace xenon::cp
