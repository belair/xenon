#include "xenon/XSP/CP/SoftwareResponse.hpp"
#include "xenon/Atlanta/ATX/Address.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
#include <utility>
namespace xenon::cp {
atx::Response SoftwareResponse::success(const atx::Request& r,std::string value){
return {atx::PROTOCOL_VERSION,r.request_id,atx::CP_ADDRESS,atx::Operation::response,r.operation,atx::Status::success,std::move(value),std::nullopt};
}
atx::Response SoftwareResponse::failure(const atx::Request& r,std::string code,std::string message){
return atx::make_error_response(r.request_id,r.operation,atx::CP_ADDRESS,std::move(code),std::move(message));
}
}