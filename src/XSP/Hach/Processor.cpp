#include "xenon/XSP/Hach/Processor.hpp"

#include "xenon/Atlanta/ATX/Address.hpp"
#include "xenon/Atlanta/ATX/Operation.hpp"
#include "xenon/XSP/Hach/CommandProcessor.hpp"

namespace xenon::hach {

ProcessorResult Processor::execute(const atx::Request& request) {
    if (request.version != atx::PROTOCOL_VERSION) {
        return {
            false,
            {},
            {
                "unsupported_protocol_version",
                "ATX protocol version is not supported"
            }
        };
    }

    if (request.destination != atx::Destination::hach) {
        return {
            false,
            {},
            {
                "wrong_destination",
                "ATX request is not addressed to Hach"
            }
        };
    }

    if (!atx::is_request_operation(request.operation)) {
        return {
            false,
            {},
            {
                "unknown_operation",
                "ATX operation is not a valid Hach request"
            }
        };
    }

    std::unique_lock<std::mutex> lock{mutex_};

    if (request.operation == atx::Operation::initialize) {
        if (state_ == State::stopped) {
            return {
                false,
                {},
                {
                    "hach_stopped",
                    "A stopped Hach runtime cannot be restarted"
                }
            };
        }

        if (state_ == State::cold) {
            started_at_ = std::chrono::steady_clock::now();
            state_ = State::running;
        }

        return {
            true,
            "Hach initialized",
            {}
        };
    }

    if (request.operation == atx::Operation::shutdown) {
        if (state_ == State::stopped) {
            return {
                true,
                "Hach already stopped",
                {}
            };
        }

        state_ = State::stopped;

        return {
            true,
            "Hach stopped",
            {}
        };
    }

    if (request.operation == atx::Operation::health_check) {
        if (state_ == State::stopped) {
            return {
                false,
                {},
                {
                    "hach_stopped",
                    "Hach is shut down"
                }
            };
        }

        if (state_ == State::running) {
            return {
                true,
                "ready",
                {}
            };
        }

        return {
            true,
            "not_initialized",
            {}
        };
    }

    if (state_ == State::cold) {
        return {
            false,
            {},
            {
                "not_initialized",
                "Hach must be initialized before processing"
            }
        };
    }

    if (state_ == State::stopped) {
        return {
            false,
            {},
            {
                "hach_stopped",
                "Hach is shut down"
            }
        };
    }

    const auto uptime =
        std::chrono::steady_clock::now() - started_at_;

    const bool healthy = state_ == State::running;

    lock.unlock();

    return CommandProcessor::execute(
        request.payload,
        uptime,
        healthy,
        request.request_id
    );
}

bool Processor::is_running() const {
    const std::lock_guard<std::mutex> lock{mutex_};

    return state_ == State::running;
}

}
