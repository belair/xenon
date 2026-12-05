# ATX Protocol and Operation Registry

ATX is Xenon's numeric operation protocol. Each numeric identifier represents exactly one operation. Identifiers are stable once published; they must not be silently reassigned.

## 1. Envelope

An ATX request uses this logical structure:

| Field | Meaning |
|---|---|
| `protocol_version` | ATX protocol version |
| `request_id` | Unique identifier used to correlate request and response |
| `operation` | Numeric operation identifier |
| `payload` | Operation-specific data |

The wire encoding is intentionally not fixed yet. The logical contract is independent of serialization.

## 2. Initial operation registry

The initial identifiers are reserved for internal lifecycle operations. They are not Discord commands.

| Number | Constant | Operation | Purpose |
|---:|---|---|---|
| 1 | `ATX_OP_INITIALIZE` | Initialize | Prepare XSP/CP for operation processing |
| 2 | `ATX_OP_PROCESS` | Process | Submit an internal request for execution |
| 3 | `ATX_OP_RESPONSE` | Response | Carry a completed operation result |
| 4 | `ATX_OP_ERROR` | Error | Report a structured processing or protocol error |
| 5 | `ATX_OP_HEALTH_CHECK` | Health check | Request processor health information |
| 6 | `ATX_OP_SHUTDOWN` | Shutdown | Request an orderly processor shutdown |

These numbers are the first protocol allocation. Future operations must be added to this registry with a unique number and a documented payload/response contract.

## 3. ATX SR — Software Response

ATX SR is the standard response object owned by CP. A successful ATX SR uses operation token **3 (Response)**; a failed ATX SR uses operation token **4 (Error)**. The original request operation is retained separately in `request_operation`.

| Field | Meaning |
|---|---|
| `request_id` | Matches the originating ATX request |
| `operation` | Numeric response token: 3 for success, 4 for failure |\n| `request_operation` | Original request operation being answered |
| `status` | `success` or `failure` |
| `result` | Optional operation result |
| `error` | Optional structured error |

A successful response contains a result and no error. A failed response contains an error and no success result. The response must preserve the originating request identifier.

## 4. Error model

An ATX error should have a stable machine-readable `code` and a human-readable `message`. Additional diagnostic details may be included, but secrets, bot tokens, and private credentials must never be placed in protocol errors or logs.

## 5. Compatibility rules

- Never change the meaning of an allocated operation number.
- Never reuse a retired number.
- Add new operations with new numbers.
- Increment the protocol version when a change breaks envelope or response compatibility.
- Unknown operation numbers must fail explicitly; they must not be guessed or silently ignored.
- ATX Service validates envelopes before dispatch and validates ATX SR before returning it to Atlanta.

## 6. Not yet specified

The following are deliberately left open for the implementation phase:
- JSON, binary, or in-process typed representation.
- Synchronous versus asynchronous dispatch.
- Exact error-code catalogue.
- Whether ATX Service and XSP communicate in-process or across a process boundary.
