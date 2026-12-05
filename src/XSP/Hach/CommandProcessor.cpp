#include "xenon/XSP/Hach/CommandProcessor.hpp"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
namespace xenon::hach {
namespace {
std::string trim(std::string_view value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos) return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return std::string{value.substr(first, last - first + 1)};
}
std::string lowercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}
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
    if (days > 0) output << days << "d ";
    if (hours > 0 || days > 0) output << hours << "h ";
    if (minutes > 0 || hours > 0 || days > 0) output << minutes << "m ";
    output << seconds << "s";
    return output.str();
}
ProcessorResult success(std::string value) { return {true, std::move(value), {}}; }
}
ProcessorResult CommandProcessor::execute(std::string_view input,
    std::chrono::steady_clock::duration uptime, bool runtime_healthy) {
    const std::string command_line = trim(input);
    if (command_line.empty())
        return success("Send a command after mentioning Xenon. Use help to see commands.");
    const auto separator = command_line.find_first_of(" \t\r\n");
    const std::string command = lowercase(command_line.substr(0, separator));
    const std::string arguments = separator == std::string::npos
        ? std::string{} : trim(std::string_view{command_line}.substr(separator + 1));
    if (command == "help" || command == "commands" || command == "?") {
        return success(
            "**Xenon commands**\n"
            "help — show this command list\n"
            "ping — check whether Xenon responds\n"
            "health — inspect runtime health\n"
            "uptime — show runtime uptime\n"
            "about — information about Xenon\n"
            "echo <text> — repeat text");
    }
    if (command == "ping" || command == "latency")
        return success("Pong. Xenon is responding.");
    if (command == "health" || command == "status") {
        return success(runtime_healthy
            ? "Xenon status: operational\nAtlanta: ready\nATX Service: ready\nXSP: ready\nHach: running"
            : "Xenon status: degraded\nHach is not running");
    }
    if (command == "uptime") return success("Hach uptime: " + format_uptime(uptime));
    if (command == "about") {
        return success("**Xenon**\nA C++20 Discord bot. Atlanta handles Discord communication, "
                       "ATX routes binary requests, and XSP runs CP and Hach.");
    }
    if (command == "echo") {
        if (arguments.empty()) return success("Usage: echo <text>");
        return success(arguments);
    }
    return success("Unknown command: " + command + ". Use help to see the available commands.");
}
}
