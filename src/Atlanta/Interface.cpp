#include "xenon/Atlanta/Interface.hpp"
namespace xenon::atlanta {
Interface::Interface(atx_service::Service& s) noexcept:service_(s){}
atx::Response Interface::submit(const atx::Request& r){return service_.dispatch(r);}
}