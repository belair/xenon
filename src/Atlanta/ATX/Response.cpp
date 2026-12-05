#include "xenon/Atlanta/ATX/Response.hpp"
#include "xenon/Atlanta/ATX/Request.hpp"
#include <utility>
namespace xenon::atx {
Response make_error_response(const std::string& id,Operation op,std::uint8_t responder,std::string code,std::string message){
return {PROTOCOL_VERSION,id,responder,Operation::error,op,Status::failure,{},Error{std::move(code),std::move(message)}};
}
}