#include "support/Test.hpp"
#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"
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
}
