#pragma once

#include "xenon/XSP/Hach/CommandRegistry.hpp"
#include "xenon/XSP/Hach/ProcessorResult.hpp"

#include <chrono>
#include <string_view>

namespace xenon::hach {

class CommandProcessor final {
public:
    [[nodiscard]] static bool register_command(CommandDefinition command);

    [[nodiscard]] static bool unregister_command(std::string_view name_or_alias);

    [[nodiscard]] static ProcessorResult execute(
        std::string_view input,
        std::chrono::steady_clock::duration uptime,
        bool runtime_healthy,
        std::string_view request_id = {}
    );
};

}
