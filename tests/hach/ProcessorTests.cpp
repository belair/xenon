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