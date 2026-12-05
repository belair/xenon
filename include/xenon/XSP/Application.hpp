#pragma once
#include "xenon/Atlanta/Interface.hpp"
#include "xenon/XSP/CP/Endpoint.hpp"
#include "xenon/XSP/Hach/Runtime.hpp"

namespace xenon::xsp {
class Application final {
public:
    Application();
    [[nodiscard]] atx::Response initialize();
    [[nodiscard]] atx::Response submit(const atx::Request&);
    [[nodiscard]] atx::Response shutdown();
    [[nodiscard]] bool is_running() const;
private:
    cp::Endpoint cp_;
    hach::Runtime hach_;
    atx_service::Service service_;
    atlanta::Interface atlanta_;
};
}
