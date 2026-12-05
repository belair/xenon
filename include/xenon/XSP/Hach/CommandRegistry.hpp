#pragma once

#include "xenon/XSP/Hach/ArgumentParser.hpp"
#include "xenon/XSP/Hach/ProcessorResult.hpp"

#include <chrono>
#include <functional>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

namespace xenon::hach {

struct CommandContext {
    std::string command;
    std::string request_id;
    std::string raw_arguments;
    std::vector<std::string> arguments;
    std::chrono::steady_clock::duration uptime{};
    bool runtime_healthy{false};
};

struct CommandDefinition {
    std::string name;
    std::vector<std::string> aliases;
    std::string description;
    std::string usage;
    std::function<ProcessorResult(const CommandContext&)> handler;
};

class CommandRegistry final {
public:
    [[nodiscard]] bool add(CommandDefinition command);

    [[nodiscard]] bool remove(std::string_view name_or_alias);

    [[nodiscard]] ProcessorResult execute(
        const ParsedCommand& command,
        std::chrono::steady_clock::duration uptime,
        bool runtime_healthy,
        std::string_view request_id = {}
    ) const;

    [[nodiscard]] std::string help() const;

private:
    [[nodiscard]] static std::string normalize(std::string_view value);

    mutable std::mutex mutex_;
    std::vector<CommandDefinition> commands_;
};

}
