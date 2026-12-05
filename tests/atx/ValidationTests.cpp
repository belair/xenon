#include "support/Test.hpp"
#include "xenon/Atlanta/ATX/RequestValidator.hpp"
#include "xenon/Atlanta/ATX/Limits.hpp"
#include <string>
void test_atx_request_validation(){
using namespace xenon::atx; Request r; r.request_id="valid";
require(!RequestValidator::validate(r).has_value(),"valid request passes");
r.version=9; require(RequestValidator::validate(r)->code==std::string("unsupported_version"),"bad version rejected");
r.version=PROTOCOL_VERSION;r.destination=static_cast<Destination>(0);
require(RequestValidator::validate(r)->code==std::string("unknown_destination"),"bad destination rejected");
}
void test_atx_request_validation_rejects_oversized_payload() {
    using namespace xenon::atx;
    Request request;
    request.request_id = "large";
    request.payload.resize(MAX_PAYLOAD_SIZE + 1U);
    const auto error = RequestValidator::validate(request);
    require(error.has_value(), "oversized payload must fail validation");
    require(error->code == std::string("payload_too_large"), "payload limit error should be explicit");
}
