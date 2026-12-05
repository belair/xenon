#include "xenon/XSP/Hach/CommandProcessor.hpp"

#include "xenon/XSP/Hach/ArgumentParser.hpp"
#include "xenon/XSP/Hach/CommandRegistry.hpp"

#include <chrono>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace xenon::hach {

namespace {

std::string format_uptime(std::chrono::steady_clock::duration uptime) {
    using namespace std::chrono;

    auto seconds = duration_cast<std::chrono::seconds>(uptime).count();

    const auto days = seconds / 86400;
    seconds %= 86400;

    const auto hours = seconds / 3600;
    seconds %= 3600;

    const auto minutes = seconds / 60;
    seconds %= 60;

    std::ostringstream output;

    if (days > 0) {
        output << days << "d ";
    }

    if (hours > 0 || days > 0) {
        output << hours << "h ";
    }

    if (minutes > 0 || hours > 0 || days > 0) {
        output << minutes << "m ";
    }

    output << seconds << "s";

    return output.str();
}

ProcessorResult success(std::string value) {
    return {true, std::move(value), {}};
}

CommandRegistry& builtins() {
    static CommandRegistry registry;

    static const bool initialized = [] {
        const auto add = [](CommandDefinition command) {
            if (!registry.add(std::move(command))) {
                throw std::logic_error("Failed to register a built-in Hach command");
            }
        };

        add({
            "help",
            {"commands", "?"},
            "show registered commands",
            "",
            [](const CommandContext&) {
                return success(registry.help());
            }
        });

        (void)registry.add({
            "ping",
            {"latency"},
            "check whether Xenon responds",
            "",
            [](const CommandContext&) {
                return success("Pong. Xenon is responding.");
            }
        });

        (void)registry.add({
            "health",
            {"status"},
            "inspect runtime health",
            "",
            [](const CommandContext& context) {
                if (context.runtime_healthy) {
                    return success(
                        "Hach status: operational\n"
                        "Command processor: ready\n"
                        "Command registry: ready"
                    );
                }

                return success(
                    "Hach status: unavailable\n"
                    "Command processing is not available"
                );
            }
        });

        (void)registry.add({
            "uptime",
            {},
            "show Hach runtime uptime",
            "",
            [](const CommandContext& context) {
                return success(
                    "Hach uptime: " + format_uptime(context.uptime)
                );
            }
        });

        (void)registry.add({
            "about",
            {},
            "show Xenon system information",
            "",
            [](const CommandContext&) {
                return success(
                    "**Xenon**\n"
                    "A C++20 Discord bot. Atlanta handles Discord communication, "
                    "ATX routes binary requests, and XSP runs CP and Hach."
                );
            }
        });

        (void)registry.add({
            "echo",
            {},
            "repeat the supplied text",
            "<text>",
            [](const CommandContext& context) {
                if (context.raw_arguments.empty()) {
                    return success("Usage: echo <text>");
                }

                return success(context.raw_arguments);
            }
        });

        return true;
    }();

    (void)initialized;

    return registry;
}

}

bool CommandProcessor::register_command(CommandDefinition command) {
    return builtins().add(std::move(command));
}

bool CommandProcessor::unregister_command(std::string_view name_or_alias) {
    return builtins().remove(name_or_alias);
}

ProcessorResult CommandProcessor::execute(
    std::string_view input,
    std::chrono::steady_clock::duration uptime,
    bool runtime_healthy,
    std::string_view request_id
) {
    const auto parsed = ArgumentParser::parse(input);

    if (!parsed.success) {
        return {
            false,
            {},
            {"invalid_command_syntax", parsed.error}
        };
    }

    if (parsed.command.name.empty()) {
        return success(
            "Send a command after mentioning Xenon. Use help to see commands."
        );
    }

    return builtins().execute(
        parsed.command,
        uptime,
        runtime_healthy,
        request_id
    );
}

}
