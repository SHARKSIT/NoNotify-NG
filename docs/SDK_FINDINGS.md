# PS5 SDK Findings

## Scope

This note records findings from public PS5 SDK and payload source code reviewed for NoNotify-NG. It is not a reverse-engineered specification of the PS5 notification subsystem.

## Observed notification interface

Public payload examples declare and call:

```c
int sceKernelSendNotificationRequest(int,
                                    notify_request_t *,
                                    size_t,
                                    int);
```

The public examples use a request structure containing a 45-byte reserved prefix followed by a 3075-byte message buffer. This is an observed convention in those examples, not a guarantee that every firmware or caller uses an identical internal representation.

Examples:
- ps5-payload-dev/shsrv: `notify.c`
- ps5-payload-dev/elfldr: `notify.c`

These examples establish that payload code can call the notification function. They do **not** establish that all native and payload notifications have an identical caller path, nor do they provide a safe interception mechanism.

## SDK status and firmware-specific kernel support

The PS5Dev/PS5SDK README describes the SDK as work in progress. Its documented kernel-hacking firmware list is limited to:
- 3.00
- 3.20
- 3.21
- 4.02
- 4.03
- 4.50
- 4.51

The list is not evidence of support for 7.61 or 10.01. No offsets from another firmware may be copied into a target build and treated as valid.

## Design constraints

- Do not globally suppress every call to the notification API.
- Do not assume that a notification's message text identifies its origin.
- Do not assume that the current process alone is sufficient to classify a notification.
- Do not publish firmware offsets or signatures without a reproducible source and target-firmware validation.
- If the origin cannot be classified safely, preserve the original behavior (fail open).

## Next research tasks

1. Inspect the SDK's symbol-resolution mechanism and determine whether the API is dynamically resolved in the payload process.
2. Trace the actual call paths for selected homebrew payloads.
3. Establish whether a source-aware classification is technically possible without modifying those payloads.
4. Identify a non-destructive way to test native notification preservation.
5. Only then select an implementation and define firmware-specific prerequisites.

## References

- https://github.com/PS5Dev/PS5SDK
- https://github.com/ps5-payload-dev/shsrv/blob/master/notify.c
- https://github.com/ps5-payload-dev/elfldr/blob/master/notify.c

This document summarizes publicly visible source patterns. It does not claim that a working interceptor or ELF exists.
