#pragma once

#include "xenon/atlanta/interface.hpp"
#include "xenon/atx_service/service.hpp"
#include "xenon/xsp/processor.hpp"

namespace xenon::hach {

// Hach is the composition root: it owns the core and wires its boundaries.
class Runtime final {
public:
    Runtime() noexcept;
    [[nodiscard]] bool initialize();
    [[nodiscard]] atlanta::InterfaceResponse process(
        const atlanta::InterfaceRequest& request);
    [[nodiscard]] bool health_check();
    [[nodiscard]] bool shutdown();
    [[nodiscard]] bool is_running() const noexcept;

private:
    xsp::Processor processor_;
    atx_service::Service atx_service_;
    atlanta::Interface atlanta_;
};

} // namespace xenon::hach
