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

## SDK declaration and CRT resolution

The current public PS5SDK source includes:
- A declaration for `sceKernelSendNotificationRequest` in `ps5/libkernel.h`.
- A corresponding `DYNLIB_RESOLVE(M_libkernel, sceKernelSendNotificationRequest)` entry in `crt/libkernel.c`.

This means the audited SDK revision provides a normal CRT resolver stub for this API. An earlier project note incorrectly stated that the entry was absent; that statement has been corrected.

The SDK resolves symbols for the payload's own process/module context before calling `payload_main(struct payload_args *)`. This does not prove that the API can be replaced globally, that calls from other processes pass through the payload's stub, or that caller provenance is available.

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

## Build system

The SDK README documents a CMake + Ninja build flow, using Clang/LLD and the SDK toolchain file. It requires CMake 3.20 or newer. The SDK must be available locally and referenced through the `PS5SDK` environment variable.

These are build-system prerequisites only. They do not establish that NoNotify-NG has a functional notification interceptor or can run on a particular firmware.

## Design constraints

- Do not globally suppress every call to the notification API.
- Do not assume that a notification's message text identifies its origin.
- Do not assume that the current process alone is sufficient to classify a notification.
- Do not publish firmware offsets or signatures without a reproducible source and target-firmware validation.
- If the origin cannot be classified safely, preserve the original behavior (fail open).

## References

- https://github.com/PS5Dev/PS5SDK
- https://github.com/PS5Dev/PS5SDK/blob/main/ps5/libkernel.h
- https://github.com/PS5Dev/PS5SDK/blob/main/crt/libkernel.c
- https://github.com/ps5-payload-dev/shsrv/blob/master/notify.c
- https://github.com/ps5-payload-dev/elfldr/blob/master/notify.c
