#pragma once
#include "xenon/XSP/Hach/ProcessorResult.hpp"
#include <chrono>
#include <string_view>
namespace xenon::hach {
class CommandProcessor final {
public:
    [[nodiscard]] static ProcessorResult execute(std::string_view input,
        std::chrono::steady_clock::duration uptime, bool runtime_healthy);
};
}
