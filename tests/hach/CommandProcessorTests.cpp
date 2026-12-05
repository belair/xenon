#include "support/Test.hpp"
#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
#include "xenon/XSP/Hach/ArgumentParser.hpp"
#include "xenon/XSP/Hach/CommandRegistry.hpp"
#include "xenon/XSP/Hach/CommandProcessor.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"
#include <stdexcept>
#include <string>
#include <utility>

namespace {
xenon::atx::Response run_command(xenon::hach::Runtime& runtime, std::string payload) {
    xenon::atx::Request request;
    request.request_id = "command-test";
    request.destination = xenon::atx::Destination::hach;
    request.operation = xenon::atx::Operation::process;
    request.payload = std::move(payload);
    return runtime.handle(request);
}
}
void test_hach_command_engine() {
    xenon::hach::Runtime runtime;
    xenon::atx::Request initialize;
    initialize.request_id = "command-init";
    initialize.destination = xenon::atx::Destination::hach;
    initialize.operation = xenon::atx::Operation::initialize;
    require(runtime.handle(initialize).status == xenon::atx::Status::success,
            "command engine should start with Hach");
    const auto help = run_command(runtime, "help");
    require(help.status == xenon::atx::Status::success, "help should succeed");
    require(help.result.find("ping") != std::string::npos, "help should list ping");
    require(help.result.find("uptime") != std::string::npos, "help should list uptime");
    const auto ping = run_command(runtime, "PiNg");
    require(ping.result == "Pong. Xenon is responding.", "commands should be case-insensitive");
    const auto alias = run_command(runtime, "LATENCY");
    require(alias.result == "Pong. Xenon is responding.", "aliases should dispatch to their command");
    const auto echo = run_command(runtime, "echo   hello Xenon  ");
    require(echo.result == "hello Xenon", "echo should preserve argument text and trim edges");
    const auto health = run_command(runtime, "health");
    require(health.result.find("Hach: running") != std::string::npos,
            "health should report the running runtime");
    const auto unknown = run_command(runtime, "not-a-command");
    require(unknown.status == xenon::atx::Status::success,
            "unknown commands should return a user-facing result");
    require(unknown.result.find("Unknown command") != std::string::npos,
            "unknown commands should explain how to get help");
    const auto empty = run_command(runtime, "   ");
    require(empty.result.find("help") != std::string::npos,
            "empty input should provide a useful hint");
    const auto uptime = run_command(runtime, "uptime");
    require(uptime.result.find("Hach uptime:") == 0, "uptime should be available");
    const auto about = run_command(runtime, "about");
    require(about.result.find("C++20") != std::string::npos,
            "about should describe the actual runtime");
    const auto quoted = xenon::hach::ArgumentParser::parse("echo \"hello world\" 'again'");
    require(quoted.success && quoted.command.arguments.size() == 2 &&
            quoted.command.arguments[0] == "hello world" && quoted.command.arguments[1] == "again",
            "parser should preserve quoted arguments as single tokens");
    require(!xenon::hach::ArgumentParser::parse("echo \"unfinished").success,
            "parser should reject an unterminated quote");
    require(!xenon::hach::ArgumentParser::parse("echo trailing\\").success,
            "parser should reject an unfinished escape");

    require(xenon::hach::CommandProcessor::register_command({"test-custom", {"tc"},
        "test externally registered commands", "<value>",
        [](const xenon::hach::CommandContext& context) {
            return xenon::hach::ProcessorResult{true, "custom[" + context.request_id + "]: " + context.raw_arguments, {}};
        }}), "Hach should expose runtime command registration");
    const auto custom = run_command(runtime, "tc registered");
    require(custom.status == xenon::atx::Status::success &&
            custom.result == "custom[command-test]: registered",
            "runtime-registered commands should execute through Hach");

    xenon::hach::CommandRegistry registry;
    require(registry.add({"sample", {"s"}, "sample command", "<value>",
        [](const xenon::hach::CommandContext& context) {
            return xenon::hach::ProcessorResult{true, context.arguments.at(0), {}};
        }}), "registry should accept a valid command");
    require(!registry.add({"SAMPLE", {}, "duplicate", "",
        [](const xenon::hach::CommandContext&) {
            return xenon::hach::ProcessorResult{true, "duplicate", {}};
        }}), "registry should reject duplicate names case-insensitively");
    require(!registry.add({"other", {"s"}, "alias conflict", "",
        [](const xenon::hach::CommandContext&) {
            return xenon::hach::ProcessorResult{true, "other", {}};
        }}), "registry should reject aliases already in use");
    const auto parsed = xenon::hach::ArgumentParser::parse("S \"registry works\"");
    const auto dispatched = registry.execute(parsed.command, {}, true);
    require(dispatched.succeeded && dispatched.value == "registry works",
            "registry should dispatch aliases with parsed arguments");
    const auto listed = registry.help();
    require(listed.find("sample <value>") != std::string::npos,
            "registry help should be generated from registered metadata");
    require(!registry.add({"bad name", {}, "invalid key", "",
        [](const xenon::hach::CommandContext&) {
            return xenon::hach::ProcessorResult{true, "bad", {}};
        }}), "registry should reject command names containing whitespace");
    require(registry.remove("s"), "registry should remove a command by alias");
    require(!registry.remove("sample"), "registry should no longer resolve a removed command");
    require(!registry.add({"broken", {}, "broken handler", "", {}}),
            "registry should reject commands without handlers");

    xenon::hach::CommandRegistry failing;
    require(failing.add({"fail", {}, "throws", "", [](const xenon::hach::CommandContext&) -> xenon::hach::ProcessorResult {
        throw std::runtime_error("expected test failure");
    }}), "registry should accept handler");
    const auto failure = failing.execute(xenon::hach::ArgumentParser::parse("fail").command, {}, true);
    require(!failure.succeeded && failure.error.code == "command_execution_failed",
            "registry should convert handler exceptions into processor errors");
}
