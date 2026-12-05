#include "support/Test.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"
void test_hach_lifecycle_and_software_response(){
xenon::hach::Runtime h;xenon::atx::Request init;init.request_id="init";init.destination=xenon::atx::Destination::hach;init.operation=xenon::atx::Operation::initialize;
require(h.handle(init).status==xenon::atx::Status::success,"Hach initializes");
xenon::atx::Request p;p.request_id="p";p.destination=xenon::atx::Destination::hach;p.payload="hello Xenon";
auto response=h.handle(p);require(response.operation==xenon::atx::Operation::response,"Hach returns response operation");
require(response.request_operation==xenon::atx::Operation::process,"response preserves request operation");
require(response.responder==xenon::atx::HACH_ADDRESS,"Hach constructs its own response");
xenon::atx::Request stop;stop.request_id="stop";stop.destination=xenon::atx::Destination::hach;stop.operation=xenon::atx::Operation::shutdown;
require(h.handle(stop).status==xenon::atx::Status::success,"Hach shuts down");require(!h.is_running(),"Hach reports stopped");
}
void test_hach_starts_cold_and_cannot_restart_after_shutdown() {
    xenon::hach::Runtime runtime;
    require(!runtime.is_running(), "Hach must begin in the cold state");

    xenon::atx::Request process;
    process.request_id = "before-init";
    process.destination = xenon::atx::Destination::hach;
    process.operation = xenon::atx::Operation::process;
    require(runtime.handle(process).status == xenon::atx::Status::failure,
            "Hach must reject processing before initialization");

    xenon::atx::Request initialize;
    initialize.request_id = "cold-init";
    initialize.destination = xenon::atx::Destination::hach;
    initialize.operation = xenon::atx::Operation::initialize;
    require(runtime.handle(initialize).status == xenon::atx::Status::success,
            "Hach should transition from cold to running");
    require(runtime.is_running(), "Hach should report running after initialization");

    xenon::atx::Request shutdown;
    shutdown.request_id = "cold-stop";
    shutdown.destination = xenon::atx::Destination::hach;
    shutdown.operation = xenon::atx::Operation::shutdown;
    require(runtime.handle(shutdown).status == xenon::atx::Status::success,
            "Hach should transition to stopped");

    initialize.request_id = "restart";
    require(runtime.handle(initialize).status == xenon::atx::Status::failure,
            "Hach should reject restart after shutdown");
}
