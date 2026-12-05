# Core Implementation

## Language and build

The Xenon core uses C++20 and CMake. It has no third-party runtime dependencies, allowing the architecture to be built and tested on desktop Linux and later on Android/Termux with a suitable C++ toolchain.

## Source layout

| Path | Responsibility |
|---|---|
| `include/xenon/atx/protocol.hpp` | ATX request/response types and operation identifiers |
| `include/xenon/atx_service/` | ATX validation and dispatch boundary |
| `include/xenon/atlanta/` | Platform-neutral interface boundary |
| `include/xenon/cp/` | ATX SR construction |
| `include/xenon/xsp/` | Xenon Software Processor |
| `include/xenon/hach/` | System composition root |
| `src/` | Component implementations |
| `tests/` | Dependency-free core tests |

## Implemented request path

1. Hach constructs XSP, ATX Service, and Atlanta and wires their dependencies.
2. Hach initializes XSP by submitting ATX operation 1 through ATX Service.
3. Atlanta receives a platform-neutral interface request and creates an ATX operation 2 request.
4. ATX Service validates the protocol version, request identifier, and request-direction operation.
5. XSP executes the operation.
6. CP converts the processor result into ATX SR. Success uses response token 3; failure uses error token 4. The originating request operation is preserved.
7. Atlanta maps ATX SR into a platform-neutral interface response.

## Deliberate boundaries

- No Discord library is linked into the core.
- No command model, command registry, slash command, or prefix command exists.
- Atlanta is the seam where a future Discord gateway adapter will connect.
- XSP currently implements a neutral process operation that returns its input payload. This is an architectural integration test, not a finished bot feature.
- The ATX payload is currently a string and the protocol is represented as C++ types. A wire serialization format has not yet been selected.
- The core lifecycle is synchronous and in-process. XSP serializes lifecycle transitions and operation execution with an internal mutex, so shutdown cannot race past an operation's running-state check. Parallel request scheduling and process isolation remain future design decisions.

## Test coverage

The test executable covers numeric operation assignments, the full Hach-to-Atlanta request/response path, ATX validation, response/error token selection, XSP initialization, health checks, and orderly shutdown.
