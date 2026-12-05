# ATX Protocol and Numeric Registries

ATX is Xenon's numeric operation and context protocol. Every operation and context field has a hardcoded numeric identifier. These identifiers are protocol allocations: their meanings must never be silently changed, renumbered, or reused.

## 1. Request envelope

An ATX request contains:

| Field | Meaning |
|---|---|
| `protocol_version` | ATX protocol version |
| `request_id` | Unique identifier used to correlate request and response |
| `operation` | Numeric operation ID |
| `payload` | Operation-specific data |
| `context` | Optional list of numeric context-field IDs and their values |

The wire encoding is not fixed yet. The logical contract is independent of serialization.

## 2. Operation registry

Operation IDs identify **what the system must execute**.

| Number | Constant | Operation | Purpose |
|---:|---|---|---|
| 1 | `ATX_OP_INITIALIZE` | Initialize | Prepare XSP/CP for processing |
| 2 | `ATX_OP_PROCESS` | Process | Submit an internal request |
| 3 | `ATX_OP_RESPONSE` | Response | Carry a completed result |
| 4 | `ATX_OP_ERROR` | Error | Report a protocol or processing error |
| 5 | `ATX_OP_HEALTH_CHECK` | Health check | Request processor health |
| 6 | `ATX_OP_SHUTDOWN` | Shutdown | Request orderly shutdown |

These IDs are explicit constants and explicit enum assignments in the C++ protocol header. The implementation checks each registered value rather than assuming that every number in a range is valid.

## 3. Context registry

Context IDs describe **how the system should understand a request**. They are in a separate numeric namespace from operation IDs.

| Number | Constant | Field | Meaning |
|---:|---|---|---|
| 101 | `ATX_CTX_WHAT` | WHAT | The requested action, subject, or object |
| 102 | `ATX_CTX_WHO` | WHO | The actor, target, owner, or involved party |
| 103 | `ATX_CTX_WHEN` | WHEN | Time, date, deadline, or temporal condition |
| 104 | `ATX_CTX_WHERE` | WHERE | Location, channel, server, or system scope |
| 105 | `ATX_CTX_HOW` | HOW | Method, constraints, or execution approach |
| 106 | `ATX_CTX_WHY` | WHY | Purpose, intent, or reason |

Each context entry contains a numeric `field_id` and a string value. XSP receives the complete request, including its context, and can retrieve a known value through `context_value(request, ContextField::...)`.

Context is optional per request. Not every operation needs all six dimensions, and missing context must not be invented. If a context field is supplied, ATX Service rejects unknown numeric IDs and duplicate IDs. Empty values are allowed when the caller explicitly needs to represent an empty or unspecified value.

## 4. ATX SR — Software Response

ATX SR is the structured response constructed by CP. A successful response uses operation token **3 (Response)**; a failed response uses **4 (Error)**. The original operation is preserved separately in `request_operation`.

| Field | Meaning |
|---|---|
| `request_id` | Matches the originating request |
| `operation` | Numeric response token: 3 or 4 |
| `request_operation` | Original operation being answered |
| `status` | `success` or `failure` |
| `result` | Operation result |
| `error` | Optional structured error |

A successful response contains no error. A failed response contains a stable machine-readable error code and human-readable message.

## 5. Compatibility and safety rules

- Never change the meaning of an allocated numeric ID.
- Never reuse a retired numeric ID.
- Add new operations or context fields with new IDs and documented contracts.
- Increment the protocol version for breaking envelope/response changes.
- Unknown operation or context IDs fail explicitly; they are never guessed.
- Context values are data, not executable instructions. XSP must not treat a context value as permission to bypass authorization, safety checks, or validation.
- Do not place bot tokens, credentials, or secrets in context values, protocol errors, or logs.
- ATX Service validates the envelope and context before dispatching to XSP.

## 6. Serialization

The logical protocol is now defined, but its external wire format (JSON or binary) remains a separate implementation decision. Numeric IDs are the canonical identifiers regardless of the eventual encoding.
