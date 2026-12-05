#pragma once

#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/Atlanta/ATX/Response.hpp"
#include "xenon/XSP/Hach/ProcessorResult.hpp"

namespace xenon::hach {

class SoftwareResponse final {
public:
    [[nodiscard]] static atx::Response from_result(
        const atx::Request& request,
        const ProcessorResult& result
    );
};

}
