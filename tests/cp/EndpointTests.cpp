#include "support/Test.hpp"
#include "xenon/XSP/CP/Endpoint.hpp"
void test_cp_processes_its_own_requests(){
xenon::cp::Endpoint cp;xenon::atx::Request r;r.request_id="cp-test";r.destination=xenon::atx::Destination::cp;r.payload="CP payload";
auto response=cp.handle(r);require(response.result=="CP payload","CP returns its processed payload");
require(response.responder==xenon::atx::CP_ADDRESS,"CP response uses CP address");
}