# Xenon

Xenon is a Discord bot built around the Hach architecture.

The implementation is intentionally divided into a Discord-facing interface, a numeric operation protocol, and a processing core. Discord commands are not part of the initial implementation; the core architecture is being established first.

## Architecture

- **Atlanta** — the Discord-facing interface. It receives platform events and presents responses.
- **ATX Service** — translates Atlanta requests into ATX operations and routes them to the processor.
- **ATX** — the numeric operation protocol exchanged between Atlanta and XSP. Each assigned number identifies one operation.
- **CP** — the processing/control boundary. It contains **ATX SR (Software Response)**, which represents processor results for the service/interface.
- **XSP (Xenon Software Processor)** — executes operations and produces software responses.
- **Hach** — the system architecture that defines how these components interact.

See [Architecture](docs/architecture.md) and the [ATX operation registry](docs/atx-operations.md).

## Current development scope

The first milestone establishes the architecture and protocol contracts. It does not implement Discord slash commands, message commands, or command handlers.

## Runtime target

The bot is intended to run on Android through Termux. The implementation language and concrete Discord transport library remain to be finalized before runtime code is committed.
