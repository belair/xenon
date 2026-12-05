#include "xenon/XSP/Hach/ArgumentParser.hpp"

#include <cctype>
#include <utility>

namespace xenon::hach {

namespace {

std::string lower(std::string value) {
    for (char& character : value) {
        character = static_cast<char>(
            std::tolower(static_cast<unsigned char>(character))
        );
    }

    return value;
}

bool whitespace(char value) {
    return value == ' '
        || value == '\t'
        || value == '\r'
        || value == '\n';
}

}

ParseResult ArgumentParser::parse(std::string_view input) {
    std::size_t begin = 0;

    while (begin < input.size() && whitespace(input[begin])) {
        ++begin;
    }

    if (begin == input.size()) {
        return {true, {}, {}};
    }

    std::size_t name_end = begin;

    while (name_end < input.size() && !whitespace(input[name_end])) {
        ++name_end;
    }

    ParsedCommand parsed;

    const std::string_view command_name = input.substr(
        begin,
        name_end - begin
    );

    for (const char character : command_name) {
        if (
            character == '\'' ||
            character == '"' ||
            character == '\\'
        ) {
            return {
                false,
                {},
                "A command name cannot contain quotes or escape characters"
            };
        }
    }

    parsed.name = lower(std::string{command_name});

    std::size_t raw_begin = name_end;

    while (raw_begin < input.size() && whitespace(input[raw_begin])) {
        ++raw_begin;
    }

    std::size_t raw_end = input.size();

    while (raw_end > raw_begin && whitespace(input[raw_end - 1])) {
        --raw_end;
    }

    parsed.raw_arguments = std::string{
        input.substr(raw_begin, raw_end - raw_begin)
    };

    std::string token;
    char quote = '\0';
    bool escaping = false;
    bool token_started = false;

    for (std::size_t index = raw_begin; index < raw_end; ++index) {
        const char character = input[index];

        if (escaping) {
            token.push_back(character);
            escaping = false;
            token_started = true;
            continue;
        }

        if (character == '\\') {
            escaping = true;
            token_started = true;
            continue;
        }

        if (quote != '\0') {
            if (character == quote) {
                quote = '\0';
            } else {
                token.push_back(character);
            }

            token_started = true;
            continue;
        }

        if (character == '\'' || character == '"') {
            quote = character;
            token_started = true;
        } else if (whitespace(character)) {
            if (token_started) {
                parsed.arguments.push_back(std::move(token));
                token.clear();
                token_started = false;
            }
        } else {
            token.push_back(character);
            token_started = true;
        }
    }

    if (escaping) {
        return {false, {}, "A command cannot end with an unfinished escape"};
    }

    if (quote != '\0') {
        return {false, {}, "A quoted argument is missing its closing quote"};
    }

    if (token_started) {
        parsed.arguments.push_back(std::move(token));
    }

    return {true, std::move(parsed), {}};
}

}
