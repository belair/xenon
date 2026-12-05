#include "support/Test.hpp"
#include "xenon/Atlanta/ATXService.hpp"
#include "xenon/Atlanta/Interface.hpp"
#include "xenon/XSP/CP/Endpoint.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"
void test_atx_routes_to_selected_endpoint(){
xenon::cp::Endpoint cp; xenon::hach::Runtime hach;
xenon::atx_service::Service service(cp,hach); xenon::atlanta::Interface atlanta(service);
xenon::atx::Request a; a.request_id="cp-1";a.destination=xenon::atx::Destination::cp;a.payload="CP payload";
auto cr=atlanta.submit(a);require(cr.status==xenon::atx::Status::success,"CP responds");
require(cr.responder==xenon::atx::CP_ADDRESS&&cr.result=="CP payload","CP owns and receives addressed request");
xenon::atx::Request init;init.request_id="h-init";init.destination=xenon::atx::Destination::hach;init.operation=xenon::atx::Operation::initialize;
require(atlanta.submit(init).status==xenon::atx::Status::success,"Hach initializes");
xenon::atx::Request b;b.request_id="h-1";b.destination=xenon::atx::Destination::hach;b.payload="ping";
auto hr=atlanta.submit(b);require(hr.status==xenon::atx::Status::success,"Hach responds");
require(hr.responder==xenon::atx::HACH_ADDRESS&&hr.result=="Pong. Xenon is responding.","Hach owns and processes addressed request");
}