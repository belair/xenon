#include "support/Test.hpp"

#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"

#include <string>
#include <utility>

namespace {

xenon::atx::Request make_request(
    std::string request_id,
    xenon::atx::Operation operation,
    std::string payload = {}
) {
    xenon::atx::Request request;

    request.request_id = std::move(request_id);
    request.destination = xenon::atx::Destination::hach;
    request.operation = operation;
    request.payload = std::move(payload);

    return request;
}

}

void test_hach_lifecycle_and_software_response() {
    xenon::hach::Runtime runtime;

    const auto initialize = make_request(
        "init",
        xenon::atx::Operation::initialize
    );

    require(
        runtime.handle(initialize).status == xenon::atx::Status::success,
        "Hach initializes"
    );

    const auto process = make_request(
        "process",
        xenon::atx::Operation::process,
        "hello Xenon"
    );

    const auto response = runtime.handle(process);

    require(
        response.operation == xenon::atx::Operation::response,
        "Hach returns the response operation"
    );

    require(
        response.request_operation == xenon::atx::Operation::process,
        "Hach response preserves the request operation"
    );

    require(
        response.responder == xenon::atx::HACH_ADDRESS,
        "Hach constructs its own software response"
    );

    const auto shutdown = make_request(
        "shutdown",
        xenon::atx::Operation::shutdown
    );

    require(
        runtime.handle(shutdown).status == xenon::atx::Status::success,
        "Hach shuts down"
    );

    require(
        !runtime.is_running(),
        "Hach reports stopped after shutdown"
    );
}

void test_hach_starts_cold_and_cannot_restart_after_shutdown() {
    xenon::hach::Runtime runtime;

    require(
        !runtime.is_running(),
        "Hach must begin in the cold state"
    );

    const auto cold_health = make_request(
        "cold-health",
        xenon::atx::Operation::health_check
    );

    require(
        runtime.handle(cold_health).status == xenon::atx::Status::success,
        "Hach health check should report the cold state"
    );

    const auto process_before_initialize = make_request(
        "before-init",
        xenon::atx::Operation::process
    );

    require(
        runtime.handle(process_before_initialize).status == xenon::atx::Status::failure,
        "Hach must reject processing before initialization"
    );

    const auto initialize = make_request(
        "cold-init",
        xenon::atx::Operation::initialize
    );

    require(
        runtime.handle(initialize).status == xenon::atx::Status::success,
        "Hach should transition from cold to running"
    );

    require(
        runtime.is_running(),
        "Hach should report running after initialization"
    );

    const auto running_health = make_request(
        "running-health",
        xenon::atx::Operation::health_check
    );

    require(
        runtime.handle(running_health).status == xenon::atx::Status::success,
        "Hach health check should succeed while running"
    );

    const auto shutdown = make_request(
        "cold-stop",
        xenon::atx::Operation::shutdown
    );

    require(
        runtime.handle(shutdown).status == xenon::atx::Status::success,
        "Hach should transition to stopped"
    );

    require(
        runtime.handle(shutdown).status == xenon::atx::Status::success,
        "Hach shutdown should be idempotent"
    );

    require(
        !runtime.is_running(),
        "Hach should remain stopped after repeated shutdown"
    );

    const auto stopped_health = make_request(
        "stopped-health",
        xenon::atx::Operation::health_check
    );

    require(
        runtime.handle(stopped_health).status == xenon::atx::Status::failure,
        "Hach health check should fail after shutdown"
    );

    const auto process_after_shutdown = make_request(
        "after-shutdown",
        xenon::atx::Operation::process
    );

    require(
        runtime.handle(process_after_shutdown).status == xenon::atx::Status::failure,
        "Hach must reject processing after shutdown"
    );

    const auto restart = make_request(
        "restart",
        xenon::atx::Operation::initialize
    );

    require(
        runtime.handle(restart).status == xenon::atx::Status::failure,
        "Hach should reject restart after shutdown"
    );
}
