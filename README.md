# Xenon

Xenon is a Discord bot built around the **Hach** system architecture. Its core is implemented in **C++20**.

The project separates the Discord-facing interface from the internal operation protocol and processing engine. The core is being implemented before the Discord gateway adapter and before any user-facing commands.

## Architecture

- **Hach** — system architecture and composition root.
- **Atlanta** — platform-facing interface boundary. It currently accepts platform-neutral requests; Discord integration is intentionally deferred.
- **ATX Service** — validates and dispatches ATX requests.
- **ATX** — numeric operation protocol. Each number has one stable operation meaning.
- **XSP (Xenon Software Processor)** — executes internal operations.
- **CP** — constructs processor responses.
- **ATX SR (Software Response)** — the structured response returned by CP through ATX Service to Atlanta.

See [Architecture](docs/architecture.md), [ATX protocol](docs/atx-operations.md), and [Core implementation](docs/core-implementation.md).

## Build

Requirements:
- CMake 3.20 or newer
- A C++20 compiler (GCC 10+, Clang 12+, or a recent MSVC)

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

The core has no third-party runtime dependencies.

## Core status

The architecture foundation is implemented and its automated build/test workflow passes:
- Hach runtime composition and lifecycle
- Atlanta's platform-neutral interface boundary
- ATX Service validation and dispatch
- Numeric ATX operation registry
- XSP initialization, processing, health check, and shutdown lifecycle
- Serialized XSP lifecycle/operation execution
- CP-owned ATX SR success and error responses
- Core tests and continuous integration

## Not implemented yet

- Discord gateway/client integration
- Slash, prefix, or message commands
- Command registration or handlers
- Feature modules built on top of commands

The intended deployment target remains Android through Termux. Discord integration will be added after the core architecture is established and tested.
