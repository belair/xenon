#pragma once
#include "xenon/Atlanta/ATX/Request.hpp"
#include "xenon/XSP/Hach/ProcessorResult.hpp"
#include <mutex>
namespace xenon::hach {
class Processor final { public:
[[nodiscard]] ProcessorResult execute(const atx::Request&);
[[nodiscard]] bool is_running() const;
private: mutable std::mutex mutex_; bool initialized_{false}; bool running_{true}; };
}