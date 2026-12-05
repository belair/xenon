#include "xenon/XSP/Hach/Runtime.hpp"
#include "xenon/XSP/Hach/SoftwareResponse.hpp"
#include "xenon/Atlanta/ATX/Address.hpp"
namespace xenon::hach {
std::uint8_t Runtime::address() const noexcept{return atx::HACH_ADDRESS;}
atx::Response Runtime::handle(const atx::Request& r){return SoftwareResponse::from_result(r,processor_.execute(r));}
bool Runtime::is_running() const{return processor_.is_running();}
}