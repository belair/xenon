#include "xenon/atx/protocol.hpp"
#include "xenon/atx_service/service.hpp"
#include "xenon/hach/runtime.hpp"
#include "xenon/xsp/processor.hpp"

#include <cstdlib>
#include <iostream>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void test_operation_registry() {
    using xenon::atx::Operation;
    require(xenon::atx::operation_code(Operation::initialize) == 1, "initialize token is 1");
    require(xenon::atx::operation_code(Operation::process) == 2, "process token is 2");
    require(xenon::atx::operation_code(Operation::response) == 3, "response token is 3");
    require(xenon::atx::operation_code(Operation::error) == 4, "error token is 4");
    require(xenon::atx::operation_code(Operation::health_check) == 5, "health token is 5");
    require(xenon::atx::operation_code(Operation::shutdown) == 6, "shutdown token is 6");
    require(!xenon::atx::is_known_operation(99), "unknown token is rejected");
}

void test_hach_request_response_path() {
    xenon::hach::Runtime runtime;
    require(runtime.initialize(), "Hach initializes XSP through ATX Service and CP");
    require(runtime.health_check(), "Hach health check reports ready");
    const auto response = runtime.process({"test-001", "hello Xenon"});
    require(response.succeeded, "Atlanta request succeeds");
    require(response.request_id == "test-001", "request ID is preserved");
    require(response.content == "hello Xenon", "payload returns through ATX SR");
}

void test_validation() {
    xenon::xsp::Processor processor;
    xenon::atx_service::Service service(processor);

    const xenon::atx::Request bad_version{99, "version-test", xenon::atx::Operation::process, {}};
    const auto version_response = service.dispatch(bad_version);
    require(version_response.error.has_value(), "unsupported version returns an error");
    require(version_response.error->code == "unsupported_version", "version error is typed");
    require(version_response.operation == xenon::atx::Operation::error, "failure uses ATX error token");

    const xenon::atx::Request missing_id{xenon::atx::protocol_version, "", xenon::atx::Operation::process, {}};
    const auto id_response = service.dispatch(missing_id);
    require(id_response.error.has_value(), "missing request ID returns an error");

    const xenon::atx::Request response_as_request{xenon::atx::protocol_version, "direction-test", xenon::atx::Operation::response, {}};
    const auto direction_response = service.dispatch(response_as_request);
    require(direction_response.error.has_value(), "response token cannot be dispatched as a request");
    require(direction_response.error->code == "invalid_operation", "direction error is typed");
}

void test_response_contract() {
    xenon::xsp::Processor processor;
    xenon::atx_service::Service service(processor);
    const xenon::atx::Request initialize{
        xenon::atx::protocol_version, "response-init",
        xenon::atx::Operation::initialize, {}
    };
    require(service.dispatch(initialize).status == xenon::atx::Status::success,
            "processor initializes through ATX Service");

    const xenon::atx::Request process{
        xenon::atx::protocol_version, "response-process",
        xenon::atx::Operation::process, "payload"
    };
    const auto response = service.dispatch(process);
    require(response.status == xenon::atx::Status::success, "process returns success");
    require(response.operation == xenon::atx::Operation::response,
            "successful ATX SR uses response operation token");
    require(response.request_operation == xenon::atx::Operation::process,
            "ATX SR preserves the originating request operation");
}

void test_error_response_contract() {
    xenon::xsp::Processor processor;
    xenon::atx_service::Service service(processor);
    const xenon::atx::Request process{
        xenon::atx::protocol_version, "failure-contract",
        xenon::atx::Operation::process, "payload"
    };
    const auto response = service.dispatch(process);
    require(response.status == xenon::atx::Status::failure,
            "processing before initialization returns failure");
    require(response.operation == xenon::atx::Operation::error,
            "failed ATX SR uses error operation token");
    require(response.request_operation == xenon::atx::Operation::process,
            "error ATX SR preserves originating request operation");
    require(response.error.has_value() && response.error->code == "not_initialized",
            "error ATX SR contains a stable error code");
}

void test_processor_lifecycle() {
    xenon::xsp::Processor processor;
    const xenon::atx::Request process{xenon::atx::protocol_version, "early", xenon::atx::Operation::process, "payload"};
    const auto early = processor.execute(process);
    require(!early.succeeded, "processing before initialization fails");
    require(early.error.code == "not_initialized", "pre-initialization error is typed");

    const xenon::atx::Request initialize{xenon::atx::protocol_version, "init", xenon::atx::Operation::initialize, {}};
    require(processor.execute(initialize).succeeded, "processor initializes");

    const xenon::atx::Request health{xenon::atx::protocol_version, "health", xenon::atx::Operation::health_check, {}};
    const auto health_result = processor.execute(health);
    require(health_result.succeeded && health_result.value == "ready", "health check reports ready");

    const xenon::atx::Request shutdown{xenon::atx::protocol_version, "shutdown", xenon::atx::Operation::shutdown, {}};
    require(processor.execute(shutdown).succeeded, "processor shuts down cleanly");
    require(!processor.is_running(), "processor reports stopped");
    const auto after_shutdown = processor.execute(health);
    require(!after_shutdown.succeeded, "processor rejects work after shutdown");
}

void test_hach_shutdown() {
    xenon::hach::Runtime runtime;
    require(runtime.initialize(), "runtime initializes before shutdown test");
    require(runtime.shutdown(), "Hach requests orderly shutdown through ATX Service");
    require(!runtime.is_running(), "Hach reports stopped after shutdown");
}

} // namespace

int main() {
    test_operation_registry();
    test_hach_request_response_path();
    test_validation();
    test_response_contract();
    test_error_response_contract();
    test_processor_lifecycle();
    test_hach_shutdown();
    std::cout << "All Xenon core tests passed\n";
}
