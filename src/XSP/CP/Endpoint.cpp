#include "xenon/XSP/CP/Endpoint.hpp"
#include "xenon/XSP/CP/SoftwareResponse.hpp"
#include "xenon/Atlanta/ATX/Address.hpp"
namespace xenon::cp {
std::uint8_t Endpoint::address() const noexcept{return atx::CP_ADDRESS;}
atx::Response Endpoint::handle(const atx::Request& r){
if(r.operation!=atx::Operation::process)return SoftwareResponse::failure(r,"unsupported_cp_operation","CP currently accepts process requests only");
return SoftwareResponse::success(r,r.payload);
}
}