#include "xenon/XSP/Hach/CommandRegistry.hpp"

#include <algorithm>
#include <cctype>
#include <exception>
#include <sstream>
#include <utility>

namespace xenon::hach {

namespace {

bool valid_key(std::string_view value, bool allow_question) {
    if (value.empty()) {
        return false;
    }

    if (allow_question && value == "?") {
        return true;
    }

    for (const unsigned char character : value) {
        const bool alpha_numeric =
            (character >= 'a' && character <= 'z')
            || (character >= '0' && character <= '9');

        if (!alpha_numeric && character != '-' && character != '_') {
            return false;
        }
    }

    return true;
}

bool has_visible_text(std::string_view value) {
    for (const unsigned char character : value) {
        if (
            character != ' '
            && character != '\\t'
            && character != '\\r'
            && character != '\\n'
        ) {
            return true;
        }
    }

    return false;
}

bool is_single_line(std::string_view value) {
    return value.find('\\n') == std::string_view::npos
        && value.find('\\r') == std::string_view::npos;
}

}

std::string CommandRegistry::normalize(std::string_view value) {
    std::string result{value};

    for (char& character : result) {
        character = static_cast<char>(
            std::tolower(static_cast<unsigned char>(character))
        );
    }

    return result;
}

bool CommandRegistry::add(CommandDefinition command) {
    command.name = normalize(command.name);

    if (!valid_key(command.name, false)) {
        return false;
    }

    if (!command.handler) {
        return false;
    }

    if (!has_visible_text(command.description)) {
        return false;
    }

    if (!is_single_line(command.description)) {
        return false;
    }

    if (!is_single_line(command.usage)) {
        return false;
    }

    for (auto& alias : command.aliases) {
        alias = normalize(alias);

        if (!valid_key(alias, true)) {
            return false;
        }

        if (alias == command.name) {
            return false;
        }
    }

    std::sort(command.aliases.begin(), command.aliases.end());

    const auto duplicate_alias = std::adjacent_find(
        command.aliases.begin(),
        command.aliases.end()
    );

    if (duplicate_alias != command.aliases.end()) {
        return false;
    }

    const std::lock_guard lock{mutex_};

    const auto conflicts = [this](const std::string& name) {
        return std::any_of(
            commands_.begin(),
            commands_.end(),
            [&name](const auto& existing) {
                if (existing.name == name) {
                    return true;
                }

                return std::find(
                    existing.aliases.begin(),
                    existing.aliases.end(),
                    name
                ) != existing.aliases.end();
            }
        );
    };

    if (conflicts(command.name)) {
        return false;
    }

    for (const auto& alias : command.aliases) {
        if (conflicts(alias)) {
            return false;
        }
    }

    commands_.push_back(std::move(command));

    return true;
}

bool CommandRegistry::remove(std::string_view name_or_alias) {
    const auto key = normalize(name_or_alias);

    const std::lock_guard lock{mutex_};

    const auto found = std::find_if(
        commands_.begin(),
        commands_.end(),
        [&key](const auto& command) {
            if (command.name == key) {
                return true;
            }

            return std::find(
                command.aliases.begin(),
                command.aliases.end(),
                key
            ) != command.aliases.end();
        }
    );

    if (found == commands_.end()) {
        return false;
    }

    commands_.erase(found);

    return true;
}

ProcessorResult CommandRegistry::execute(
    const ParsedCommand& parsed,
    std::chrono::steady_clock::duration uptime,
    bool runtime_healthy,
    std::string_view request_id
) const {
    CommandDefinition selected;

    {
        const std::lock_guard lock{mutex_};

        const auto found = std::find_if(
            commands_.begin(),
            commands_.end(),
            [&parsed](const auto& command) {
                if (command.name == parsed.name) {
                    return true;
                }

                return std::find(
                    command.aliases.begin(),
                    command.aliases.end(),
                    parsed.name
                ) != command.aliases.end();
            }
        );

        if (found == commands_.end()) {
            return {
                true,
                "Unknown command: " + parsed.name + ". Use help to see available commands.",
                {}
            };
        }

        selected = *found;
    }

    CommandContext context{
        selected.name,
        std::string{request_id},
        parsed.raw_arguments,
        parsed.arguments,
        uptime,
        runtime_healthy
    };

    try {
        return selected.handler(context);
    } catch (const std::exception& error) {
        return {
            false,
            {},
            {"command_execution_failed", error.what()}
        };
    } catch (...) {
        return {
            false,
            {},
            {"command_execution_failed", "Command handler failed unexpectedly"}
        };
    }
}

std::string CommandRegistry::help() const {
    std::vector<CommandDefinition> snapshot;

    {
        const std::lock_guard lock{mutex_};
        snapshot = commands_;
    }

    std::sort(
        snapshot.begin(),
        snapshot.end(),
        [](const auto& left, const auto& right) {
            return left.name < right.name;
        }
    );

    std::ostringstream output;

    output << "**Xenon commands**";

    for (const auto& command : snapshot) {
        output << '\n' << command.name;

        if (!command.usage.empty()) {
            output << ' ' << command.usage;
        }

        output << " — " << command.description;

        if (!command.aliases.empty()) {
            output << " (";

            for (std::size_t index = 0; index < command.aliases.size(); ++index) {
                if (index != 0) {
                    output << ", ";
                }

                output << command.aliases[index];
            }

            output << ')';
        }
    }

    return output.str();
}

}
