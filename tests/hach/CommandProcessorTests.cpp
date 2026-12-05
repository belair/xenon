#include "support/Test.hpp"

#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
#include "xenon/XSP/Hach/ArgumentParser.hpp"
#include "xenon/XSP/Hach/CommandProcessor.hpp"
#include "xenon/XSP/Hach/CommandRegistry.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace {

xenon::atx::Response run_command(
    xenon::hach::Runtime& runtime,
    std::string payload
) {
    xenon::atx::Request request;

    request.request_id = "command-test";
    request.destination = xenon::atx::Destination::hach;
    request.operation = xenon::atx::Operation::process;
    request.payload = std::move(payload);

    return runtime.handle(request);
}

xenon::hach::ProcessorResult successful_result(std::string value) {
    return {
        true,
        std::move(value),
        {}
    };
}

}

void test_hach_command_engine() {
    xenon::hach::Runtime runtime;

    xenon::atx::Request initialize;

    initialize.request_id = "command-init";
    initialize.destination = xenon::atx::Destination::hach;
    initialize.operation = xenon::atx::Operation::initialize;

    require(
        runtime.handle(initialize).status == xenon::atx::Status::success,
        "command engine should start with Hach"
    );

    const auto help = run_command(runtime, "help");

    require(
        help.status == xenon::atx::Status::success,
        "help should succeed"
    );

    require(
        help.result.find("ping") != std::string::npos,
        "help should list ping"
    );

    require(
        help.result.find("uptime") != std::string::npos,
        "help should list uptime"
    );

    const auto ping = run_command(runtime, "PiNg");

    require(
        ping.result == "Pong. Xenon is responding.",
        "commands should be case-insensitive"
    );

    const auto alias = run_command(runtime, "LATENCY");

    require(
        alias.result == "Pong. Xenon is responding.",
        "aliases should dispatch to their command"
    );

    const auto echo = run_command(runtime, "echo   hello Xenon  ");

    require(
        echo.result == "hello Xenon",
        "echo should preserve argument text and trim edges"
    );

    const auto health = run_command(runtime, "health");

    require(
        health.result.find("Hach: running") != std::string::npos,
        "health should report the running runtime"
    );

    const auto unknown = run_command(runtime, "not-a-command");

    require(
        unknown.status == xenon::atx::Status::success,
        "unknown commands should return a user-facing result"
    );

    require(
        unknown.result.find("Unknown command") != std::string::npos,
        "unknown commands should explain how to get help"
    );

    const auto empty = run_command(runtime, "   ");

    require(
        empty.result.find("help") != std::string::npos,
        "empty input should provide a useful hint"
    );

    const auto uptime = run_command(runtime, "uptime");

    require(
        uptime.result.find("Hach uptime:") == 0,
        "uptime should be available"
    );

    const auto about = run_command(runtime, "about");

    require(
        about.result.find("C++20") != std::string::npos,
        "about should describe the actual runtime"
    );

    const auto quoted = xenon::hach::ArgumentParser::parse(
        "echo \"hello world\" 'again'"
    );

    require(
        quoted.success,
        "parser should accept quoted arguments"
    );

    require(
        quoted.command.arguments.size() == 2,
        "parser should preserve the number of quoted arguments"
    );

    require(
        quoted.command.arguments[0] == "hello world",
        "parser should preserve double-quoted spaces"
    );

    require(
        quoted.command.arguments[1] == "again",
        "parser should preserve single-quoted arguments"
    );

    const auto escaped_quote = xenon::hach::ArgumentParser::parse(
        R"(echo \"quoted\")"
    );

    require(
        escaped_quote.success,
        "parser should accept escaped quote characters"
    );

    require(
        escaped_quote.command.arguments.at(0) == R"("quoted")",
        "parser should preserve escaped quote characters"
    );

    const auto escaped_backslash = xenon::hach::ArgumentParser::parse(
        "echo path\\\\file"
    );

    require(
        escaped_backslash.success,
        "parser should accept escaped backslashes"
    );

    require(
        escaped_backslash.command.arguments.at(0) == "path\\file",
        "parser should preserve escaped backslashes"
    );

    const auto escaped = xenon::hach::ArgumentParser::parse(
        "echo hello\\ world"
    );

    require(
        escaped.success,
        "parser should accept escaped whitespace"
    );

    require(
        escaped.command.arguments.size() == 1,
        "escaped whitespace should remain inside one argument"
    );

    require(
        escaped.command.arguments[0] == "hello world",
        "parser should remove the escape marker"
    );

    const auto empty_quotes = xenon::hach::ArgumentParser::parse(
        "echo \"\""
    );

    require(
        empty_quotes.success,
        "parser should accept an empty quoted argument"
    );

    require(
        empty_quotes.command.arguments.size() == 1,
        "parser should preserve an empty quoted argument"
    );

    require(
        empty_quotes.command.arguments[0].empty(),
        "empty quoted arguments should remain empty"
    );

    require(
        !xenon::hach::ArgumentParser::parse("echo \"unfinished").success,
        "parser should reject an unterminated quote"
    );

    require(
        !xenon::hach::ArgumentParser::parse("echo trailing\\").success,
        "parser should reject an unfinished escape"
    );

    const auto whitespace_only = xenon::hach::ArgumentParser::parse(
        " \t\r\n"
    );

    require(
        whitespace_only.success && whitespace_only.command.name.empty(),
        "parser should treat whitespace-only input as an empty command"
    );

        !xenon::hach::ArgumentParser::parse(R"(echo"invalid)").success,
        !xenon::hach::ArgumentParser::parse("echo\\"invalid").success,
        "parser should reject quotes inside command names"
    );

        !xenon::hach::ArgumentParser::parse(R"(echo\invalid)").success,
        !xenon::hach::ArgumentParser::parse("echo\\\\invalid").success,
        "parser should reject escape characters inside command names"
    );

    require(
        !xenon::hach::ArgumentParser::parse("   \"").success,
        "parser should reject an unmatched quote after leading whitespace"
    );

    require(
        xenon::hach::CommandProcessor::register_command({
            "test-custom",
            {"tc"},
            "test externally registered commands",
            "<value>",
            [](const xenon::hach::CommandContext& context) {
                return successful_result(
                    "custom[" + context.request_id + "]: " + context.raw_arguments
                );
            }
        }),
        "Hach should expose runtime command registration"
    );

    const auto custom = run_command(runtime, "tc registered");

    require(
        custom.status == xenon::atx::Status::success,
        "runtime-registered commands should return a successful response"
    );

    require(
        custom.result == "custom[command-test]: registered",
        "runtime-registered commands should receive the ATX request identifier"
    );

    require(
        xenon::hach::CommandProcessor::unregister_command("tc"),
        "Hach should expose runtime command unregistration by alias"
    );

    const auto removed_custom = run_command(runtime, "test-custom unavailable");

    require(
        removed_custom.result.find("Unknown command") != std::string::npos,
        "unregistered commands should no longer be executable"
    );

    xenon::hach::CommandRegistry registry;

    require(
        registry.add({
            "sample",
            {"s"},
            "sample command",
            "<value>",
            [](const xenon::hach::CommandContext& context) {
                return successful_result(context.arguments.at(0));
            }
        }),
        "registry should accept a valid command"
    );

    require(
        !registry.add({
            "SAMPLE",
            {},
            "duplicate",
            "",
            [](const xenon::hach::CommandContext&) {
                return successful_result("duplicate");
            }
        }),
        "registry should reject duplicate names case-insensitively"
    );

    require(
        !registry.add({
            "other",
            {"s"},
            "alias conflict",
            "",
            [](const xenon::hach::CommandContext&) {
                return successful_result("other");
            }
        }),
        "registry should reject aliases already in use"
    );

    require(
        !registry.add({
            "other",
            {"first", "first"},
            "duplicate aliases",
            "",
            [](const xenon::hach::CommandContext&) {
                return successful_result("other");
            }
        }),
        "registry should reject duplicate aliases in one command"
    );

    require(
        !registry.add({
            "s",
            {},
            "name conflicts with an alias",
            "",
            [](const xenon::hach::CommandContext&) {
                return successful_result("other");
            }
        }),
        "registry should reject command names that conflict with aliases"
    );

    require(
        !registry.add({
            "other",
            {"sample"},
            "alias conflicts with a command name",
            "",
            [](const xenon::hach::CommandContext&) {
                return successful_result("other");
            }
        }),
        "registry should reject aliases that conflict with command names"
    );

    const auto parsed = xenon::hach::ArgumentParser::parse(
        "S \"registry works\""
    );

    require(
        parsed.success,
        "registry test command should parse successfully"
    );

    const auto dispatched = registry.execute(
        parsed.command,
        {},
        true
    );

    require(
        dispatched.succeeded,
        "registry should successfully dispatch aliases"
    );

    require(
        dispatched.value == "registry works",
        "registry should pass parsed arguments to handlers"
    );

    const auto listed = registry.help();

    require(
        listed.find("sample <value>") != std::string::npos,
        "registry help should be generated from registered metadata"
    );

    require(
        !registry.add({
            "bad name",
            {},
            "invalid key",
            "",
            [](const xenon::hach::CommandContext&) {
                return successful_result("bad");
            }
        }),
        "registry should reject command names containing whitespace"
    );

    require(
        registry.remove("s"),
        "registry should remove a command by alias"
    );

    require(
        !registry.remove("sample"),
        "registry should no longer resolve a removed command"
    );

    require(
        !registry.add({
            "broken",
            {},
            "broken handler",
            "",
            {}
        }),
        "registry should reject commands without handlers"
    );

    xenon::hach::CommandRegistry self_removing;

    require(
        self_removing.add({
            "self-remove",
            {},
            "remove itself while executing",
            "",
            [&self_removing](const xenon::hach::CommandContext&) {
                const bool removed = self_removing.remove("self-remove");

                return successful_result(
                    removed ? "removed" : "not removed"
                );
            }
        }),
        "registry should accept a self-removing command"
    );

    const auto self_removed = self_removing.execute(
        xenon::hach::ArgumentParser::parse("self-remove").command,
        {},
        true
    );

    require(
        self_removed.succeeded && self_removed.value == "removed",
        "handlers should execute without holding the registry lock"
    );

    require(
        self_removing.help().find("self-remove") == std::string::npos,
        "a command should be removable from inside its own handler"
    );

    xenon::hach::CommandRegistry failing;

    require(
        failing.add({
            "fail",
            {},
            "throws",
            "",
            [](const xenon::hach::CommandContext&) -> xenon::hach::ProcessorResult {
                throw std::runtime_error("expected test failure");
            }
        }),
        "registry should accept a command with a valid handler"
    );

    const auto failure = failing.execute(
        xenon::hach::ArgumentParser::parse("fail").command,
        {},
        true
    );

    require(
        !failure.succeeded,
        "registry should report handler exceptions as failures"
    );

    require(
        failure.error.code == "command_execution_failed",
        "registry should return the command execution error code"
    );

    xenon::hach::CommandRegistry unexpected_failure;

    require(
        unexpected_failure.add({
            "fail-unknown",
            {},
            "throws an unknown exception",
            "",
            [](const xenon::hach::CommandContext&) -> xenon::hach::ProcessorResult {
                throw 42;
            }
        }),
        "registry should accept a handler that throws an unknown exception"
    );

    const auto unknown_failure = unexpected_failure.execute(
        xenon::hach::ArgumentParser::parse("fail-unknown").command,
        {},
        true
    );

    require(
        !unknown_failure.succeeded,
        "registry should catch unknown handler exceptions"
    );

    require(
        unknown_failure.error.code == "command_execution_failed",
        "registry should normalize unknown handler exceptions"
    );
}
