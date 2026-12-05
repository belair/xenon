#include "xenon/Atlanta/ATXService.hpp"
#include "xenon/Atlanta/ATX/RequestValidator.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
namespace xenon::atx_service {
Service::Service(atx::Endpoint& cp,atx::Endpoint& hach):cp_(cp),hach_(hach){}
atx::Response Service::dispatch(const atx::Request& r){
const std::lock_guard lock{dispatch_mutex_};
if(const auto error=atx::RequestValidator::validate(r))
return atx::make_error_response(r.request_id,r.operation,atx::destination_address(r.destination),error->code,error->message);
const auto target=atx::destination_address(r.destination);
atx::Endpoint& endpoint=target==atx::CP_ADDRESS?cp_:hach_;
if(endpoint.address()!=target)return atx::make_error_response(r.request_id,r.operation,target,"endpoint_address_mismatch","Selected endpoint does not own the requested address");
return endpoint.handle(r);
}
}