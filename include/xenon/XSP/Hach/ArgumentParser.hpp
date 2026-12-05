#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace xenon::hach {

struct ParsedCommand {
    std::string name;
    std::string raw_arguments;
    std::vector<std::string> arguments;
};

struct ParseResult {
    bool success{false};
    ParsedCommand command;
    std::string error;
};

class ArgumentParser final {
public:
    [[nodiscard]] static ParseResult parse(std::string_view input);
};

}
