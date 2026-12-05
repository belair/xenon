#include "xenon/XSP/Hach/SoftwareResponse.hpp"
#include "xenon/Atlanta/ATX/Address.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
namespace xenon::hach {
atx::Response SoftwareResponse::from_result(const atx::Request& r,const ProcessorResult& result){
if(result.succeeded)return {atx::PROTOCOL_VERSION,r.request_id,atx::HACH_ADDRESS,atx::Operation::response,r.operation,atx::Status::success,result.value,std::nullopt};
return atx::make_error_response(r.request_id,r.operation,atx::HACH_ADDRESS,result.error.code,result.error.message);
}
}