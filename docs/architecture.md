# Xenon Architecture

## 1. Architectural model

Xenon follows **Hach**. Hach is the system-level architecture; the component names below describe responsibilities inside that architecture.

```text
Discord
   |
   v
Atlanta
   |
   v
ATX Service
   |  ATX operation + payload
   v
XSP (Xenon Software Processor)
   |
   v
CP
   |
   +---- ATX SR (Software Response)
   |
   v
ATX Service
   |
   v
Atlanta
   |
   v
Discord
```

The diagram describes the logical request/response path. It does not require CP to be a separate process.

## 2. Components

### Atlanta — interface layer

Atlanta is Xenon's Discord-facing interface.

Responsibilities:
- Receive Discord gateway events.
- Convert relevant events into internal interface requests.
- Pass requests to ATX Service.
- Receive completed responses and present them through Discord.

Atlanta does not execute Xenon operations itself. It does not contain the processor's business logic.

### ATX Service — protocol and dispatch boundary

ATX Service sits between Atlanta and XSP.

Responsibilities:
- Validate incoming interface requests.
- Select the corresponding numeric ATX operation.
- Construct the ATX envelope.
- Dispatch the operation to XSP.
- Receive and validate the returned ATX SR.
- Return the response to Atlanta.

This is the boundary that prevents Discord-specific event structures from leaking into XSP.

### ATX — numeric operation protocol

ATX is the protocol used for communication between Atlanta/ATX Service and XSP.

Every operation has a stable numeric identifier. The identifier selects an operation; its payload carries the data required by that operation. Numeric identifiers are protocol constants, not user-facing commands.

The initial registry is in [ATX Operations](atx-operations.md).

### XSP — Xenon Software Processor

XSP is the operation-processing core.

Responsibilities:
- Accept valid ATX envelopes.
- Resolve the numeric operation.
- Execute the corresponding internal operation.
- Produce a structured result for CP.
- Avoid depending on Discord gateway or presentation types.

XSP is not the Discord command handler. It is the processor behind the interface.

### CP — processing/control boundary

CP receives processor outcomes and owns the software-response representation.

CP contains **ATX SR (ATX Software Response)**. ATX SR is the structured response returned through ATX Service to Atlanta.

### ATX SR — Software Response

ATX SR represents the outcome of an operation. It carries:
- The request identifier.
- The operation identifier.
- A success or failure status.
- A result payload when successful.
- A structured error when unsuccessful.

The response format is specified in the protocol document.

## 3. Request lifecycle

1. Discord delivers an event to Atlanta.
2. Atlanta converts the event into an internal request. It does not choose or execute processor logic.
3. ATX Service validates the request and maps it to a numeric ATX operation.
4. ATX Service sends the ATX envelope to XSP.
5. XSP resolves and executes the operation.
6. XSP reports the outcome to CP.
7. CP constructs ATX SR.
8. ATX Service validates the response and returns it to Atlanta.
9. Atlanta presents the result through Discord.

## 4. Architectural boundaries

- Discord-specific types stay in Atlanta.
- Numeric operation definitions belong to the ATX protocol contract.
- Dispatch and protocol validation belong to ATX Service.
- Operation execution belongs to XSP.
- ATX SR ownership belongs to CP.
- Hach defines the system-wide organization and interaction rules.

## 5. Initial implementation boundary

The first implementation milestone establishes the protocol, component boundaries, and processor lifecycle. It intentionally excludes:
- Slash commands.
- Prefix/message commands.
- Command registration and command handlers.
- Feature modules built on top of commands.

The runtime language and Discord transport library are not frozen in this architecture document.
