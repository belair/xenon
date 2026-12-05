#pragma once

#include "xenon/Atlanta/ATX/Response.hpp"

#include <string>

namespace xenon::hach {

struct ProcessorResult {
    bool succeeded{true};
    std::string value;
    atx::Error error;
};

}
