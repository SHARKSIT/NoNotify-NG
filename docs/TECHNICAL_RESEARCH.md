# Technical Research

## Problem definition

PS5 payloads commonly display on-screen messages through the undocumented Sony function `sceKernelSendNotificationRequest`. Public PS5 payload examples demonstrate how to call this function, but an API call example does not establish a safe way to intercept every caller.

The project requirement is selective suppression:

- payload-originated notifications: suppress;
- native system notifications: preserve;
- NoNotify-NG's own notifications: do not emit any.

## Candidate approaches

### 1. Cooperative wrapper

Payloads that explicitly use a shared wrapper can route their own notification requests through a no-op or policy function.

**Advantages**
- Simple and low risk.
- No kernel patching.
- Does not affect unrelated system processes.

**Limitations**
- Does not affect existing payloads that call the Sony function directly.
- Does not meet the requirement to work without modifying payloads.

This is useful as a diagnostic/control experiment, not as the final solution.

### 2. Per-process userland interception

Intercepting a function inside one process may affect calls made by that process.

**Advantages**
- Potentially narrower blast radius than a global kernel hook.

**Limitations**
- Does not automatically cover other processes.
- The notification call may be resolved or invoked through different paths.
- A per-process hook cannot be assumed to distinguish every payload from native code.

No implementation should be selected until the actual call path and execution contexts are verified.

### 3. System-wide or kernel-level interception

A system-wide hook could potentially observe notification requests from multiple processes.

**Advantages**
- Could cover unmodified payloads if all relevant requests pass through the intercepted path.

**Risks and unknowns**
- The notification function and its internal implementation are undocumented.
- Firmware-specific offsets, signatures, calling conventions, and synchronization requirements may differ.
- A global block can suppress native system notifications.
- Incorrect patching can cause crashes, hangs, or loss of system functionality.
- The caller identity may not be sufficient by itself if a native service forwards a request on behalf of another component.

A kernel-level design is not approved until the call chain, caller provenance, and safe pass-through behavior are demonstrated on each target firmware.

## Public payload source audit (2026-12-02)

The following source files were inspected directly:

- `itsPLK/ps5-payload-manager/src/notification.c`: `pldmgr_notify()` formats text into `req.message` and calls `sceKernelSendNotificationRequest(0, &req, sizeof(req), 0)`.
- `ps5-payload-dev/ftpsrv/notify.c`: `notify()` formats text into the same request shape and calls the same Sony API on PS5 builds.
- `ps5-payload-dev/websrv/src/ps5/notify.c`: `notify()` also calls the same Sony API.

This is concrete evidence that at least these independent payload projects use the same exported notification API. It does **not** prove that every payload uses it, that the API's internal implementation is a single interceptable path, or that the caller can be safely classified as a payload rather than native system code.

The request structures in these examples reserve 45 bytes followed by a 3075-byte message buffer. This observed layout is not treated as a guaranteed ABI for every firmware or caller.

## Required evidence before implementation

1. Identify the actual notification entry point used by representative payloads.
2. Determine whether the call path is common across relevant firmware versions.
3. Establish how the original caller can be identified reliably.
4. Determine whether native notifications use the same path and how they can be distinguished.
5. Verify thread-safety, re-entrancy, and safe restoration/unload behavior.
6. Confirm that the payload can initialize silently and fail open (pass notifications through) if setup is incomplete.

## SDK source-audit update (2026-12-02)

A source audit of the current public PS5SDK confirms that `ps5/libkernel.h` declares `sceKernelSendNotificationRequest` and `crt/libkernel.c` includes a `DYNLIB_RESOLVE` entry for it. This allows normal symbol resolution in the payload's own process/module context. The SDK DLSym mechanism does not document a supported system-wide function replacement mechanism, nor does the resolver establish interception of calls from unrelated processes. See [Interception Feasibility](INTERCEPTION_FEASIBILITY.md) for the audit scope and next experiments.

## Initial conclusion

A global unconditional block is explicitly rejected because it conflicts with the system-notification preservation requirement.

No firmware offsets, kernel patches, or binary signatures are published here as verified. Research must be based on reproducible source evidence and on-console tests, not guessed constants.
