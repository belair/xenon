#include "xenon/XSP/Hach/Processor.hpp"

namespace xenon::hach {
ProcessorResult Processor::execute(const atx::Request& request) {
    const std::lock_guard lock{mutex_};

    if (request.operation == atx::Operation::initialize) {
        if (state_ == State::stopped)
            return {false, {}, {"hach_stopped", "A stopped Hach runtime cannot be restarted"}};
        state_ = State::running;
        return {true, "Hach initialized", {}};
    }

    if (request.operation == atx::Operation::shutdown) {
        if (state_ == State::stopped) return {true, "Hach already stopped", {}};
        state_ = State::stopped;
        return {true, "Hach stopped", {}};
    }

    if (request.operation == atx::Operation::health_check) {
        if (state_ == State::stopped)
            return {false, {}, {"hach_stopped", "Hach is shut down"}};
        return {true, state_ == State::running ? "ready" : "not_initialized", {}};
    }

    if (state_ == State::cold)
        return {false, {}, {"not_initialized", "Hach must be initialized before processing"}};
    if (state_ == State::stopped)
        return {false, {}, {"hach_stopped", "Hach is shut down"}};

    if (request.operation == atx::Operation::process)
        return {true, request.payload, {}};

    return {false, {}, {"unknown_operation", "ATX operation is not recognized"}};
}

bool Processor::is_running() const {
    const std::lock_guard lock{mutex_};
    return state_ == State::running;
}
}
