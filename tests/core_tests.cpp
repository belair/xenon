#include "xenon/Atlanta/ATXService.hpp"
#include "xenon/Atlanta/Interface.hpp"
#include "xenon/XSP/CP/Endpoint.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"

#include <cstdlib>
#include <iostream>

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void test_binary_addresses_and_operations() {
    require(xenon::atx::CP_ADDRESS == 0b10110110, "CP address is the assigned binary address");
    require(xenon::atx::HACH_ADDRESS == 0b10101011, "Hach address is the assigned binary address");
    require(static_cast<std::uint8_t>(xenon::atx::Operation::process) == 0b00000010,
            "ATX process operation is an 8-bit binary token");
    require(xenon::atx::is_known_destination(0b10110110), "CP address is registered");
    require(xenon::atx::is_known_destination(0b10101011), "Hach address is registered");
    require(!xenon::atx::is_known_destination(0b00000000), "unknown address is rejected");
}

void test_atx_routes_to_only_selected_endpoint() {
    xenon::cp::Endpoint cp;
    xenon::hach::Runtime hach;
    xenon::atx_service::Service service(cp, hach);
    xenon::atlanta::Interface atlanta(service);

    xenon::atx::Request cp_request;
    cp_request.request_id = "cp-001";
    cp_request.destination = xenon::atx::Destination::cp;
    cp_request.payload = "message for CP";
    const auto cp_response = atlanta.submit(cp_request);

    require(cp_response.status == xenon::atx::Status::success, "CP returns a response");
    require(cp_response.responder == xenon::atx::CP_ADDRESS, "CP response identifies CP as responder");
    require(cp_response.result == "message for CP", "CP receives the request payload");
    require(cp_response.request_id == cp_request.request_id, "CP response preserves request ID");

    xenon::atx::Request hach_init;
    hach_init.request_id = "hach-init";
    hach_init.destination = xenon::atx::Destination::hach;
    hach_init.operation = xenon::atx::Operation::initialize;
    require(atlanta.submit(hach_init).status == xenon::atx::Status::success,
            "Hach receives its own initialization request");

    xenon::atx::Request hach_request;
    hach_request.request_id = "hach-001";
    hach_request.destination = xenon::atx::Destination::hach;
    hach_request.payload = "message for Hach";
    const auto hach_response = atlanta.submit(hach_request);

    require(hach_response.status == xenon::atx::Status::success, "Hach returns a response");
    require(hach_response.responder == xenon::atx::HACH_ADDRESS,
            "Hach response identifies Hach as responder");
    require(hach_response.result == "message for Hach", "Hach receives the request payload");
}

void test_invalid_destination_and_request() {
    xenon::cp::Endpoint cp;
    xenon::hach::Runtime hach;
    xenon::atx_service::Service service(cp, hach);

    xenon::atx::Request invalid;
    invalid.request_id = "invalid-destination";
    invalid.destination = static_cast<xenon::atx::Destination>(0b00000000);
    const auto response = service.dispatch(invalid);
    require(response.status == xenon::atx::Status::failure, "unknown destination fails");
    require(response.error.has_value() && response.error->code == "unknown_destination",
            "unknown destination has a typed error");

    invalid.destination = xenon::atx::Destination::cp;
    invalid.operation = xenon::atx::Operation::response;
    const auto bad_operation = service.dispatch(invalid);
    require(bad_operation.error.has_value() && bad_operation.error->code == "invalid_operation",
            "response token cannot be submitted as a request");
}

void test_hach_lifecycle_and_atx_software_response() {
    xenon::cp::Endpoint cp;
    xenon::hach::Runtime hach;
    xenon::atx_service::Service service(cp, hach);

    xenon::atx::Request initialize;
    initialize.request_id = "init";
    initialize.destination = xenon::atx::Destination::hach;
    initialize.operation = xenon::atx::Operation::initialize;
    require(service.dispatch(initialize).status == xenon::atx::Status::success,
            "Hach initializes");

    xenon::atx::Request process;
    process.request_id = "process";
    process.destination = xenon::atx::Destination::hach;
    process.payload = "hello Xenon";
    const auto success = service.dispatch(process);
    require(success.operation == xenon::atx::Operation::response,
            "successful processing returns the ATX response token");
    require(success.request_operation == xenon::atx::Operation::process,
            "ATX SR retains the originating operation");

    xenon::atx::Request shutdown;
    shutdown.request_id = "shutdown";
    shutdown.destination = xenon::atx::Destination::hach;
    shutdown.operation = xenon::atx::Operation::shutdown;
    require(service.dispatch(shutdown).status == xenon::atx::Status::success,
            "Hach shuts down through ATX");
    require(!hach.is_running(), "Hach reports stopped");
}

} // namespace

int main() {
    test_binary_addresses_and_operations();
    test_atx_routes_to_only_selected_endpoint();
    test_invalid_destination_and_request();
    test_hach_lifecycle_and_atx_software_response();
    std::cout << "All Xenon core tests passed\n";
}
