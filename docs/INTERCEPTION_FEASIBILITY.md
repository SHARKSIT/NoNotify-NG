# Interception Feasibility — SDK Source Audit

## Audit date

2026-12-02

## Scope

This audit checks what the current public PS5Dev/PS5SDK source provides for resolving `sceKernelSendNotificationRequest`. It does not inspect a retail console binary and is not a reverse-engineered specification of the notification subsystem.

## Sources inspected

- `PS5Dev/PS5SDK` current `main` tree.
- `ps5/libkernel.h`.
- `crt/libkernel.c`.
- `docs/dlsym.md`.
- Public payload examples in `ps5-payload-dev/shsrv/notify.c` and `ps5-payload-dev/elfldr/notify.c`.

## Corrected findings

1. The public payload examples declare and call `sceKernelSendNotificationRequest`; this demonstrates use of the API, not a global hook or caller-identification facility.
2. **Correction to the earlier audit:** the current PS5SDK `ps5/libkernel.h` declares `sceKernelSendNotificationRequest`, and `crt/libkernel.c` contains `DYNLIB_RESOLVE(M_libkernel, sceKernelSendNotificationRequest)`. The SDK CRT therefore includes a resolver stub for this API at the audited revision.
3. This CRT resolution is performed for the payload's own process/module context. It does not document a supported mechanism for replacing the function in unrelated processes or for distinguishing payload-originated calls from native system calls.
4. The DLSym documentation describes resolving symbols from loaded modules. It does not describe a system-wide interception facility.
5. The presence of a resolver entry is useful for building and linking a payload, but it does not establish that selective suppression is safe or possible on a given retail firmware.

## Consequence for NoNotify-NG

A payload can link against the SDK's notification API, but a local wrapper cannot be assumed to intercept calls made by unrelated processes or native system components. Any interception design must first establish its actual scope and caller provenance.

No global patch, kernel offset, function prologue, syscall number, or firmware support claim is justified by this audit.

## Current prototype

The current `NoNotify-NG.elf` is a non-mutating symbol-resolution probe. It checks whether `dynlib_resolve_symbol()` can resolve `sceKernelSendNotificationRequest` from the libkernel module in the payload's own process context. It does not call the resolved function, hook other callers, suppress notifications, or modify notification behavior.

## Next experiments

1. Verify the smoke-test ELF builds and loads on the first target console.
2. Develop a separate, non-mutating symbol-resolution probe using verified module handles and API signatures for each target firmware.
3. Trace representative payload call paths and determine whether calls are direct imports, explicit dynamic lookups, or routed through a shared helper.
4. Identify a reliable caller-provenance signal before considering selective suppression.
5. Keep all unclassified calls on the original behavior path (fail open).

## References

- PS5SDK: https://github.com/PS5Dev/PS5SDK
- DLSym documentation: https://github.com/PS5Dev/PS5SDK/blob/main/docs/dlsym.md
- SDK libkernel header: https://github.com/PS5Dev/PS5SDK/blob/main/ps5/libkernel.h
- SDK libkernel CRT source: https://github.com/PS5Dev/PS5SDK/blob/main/crt/libkernel.c
- shsrv notification example: https://github.com/ps5-payload-dev/shsrv/blob/master/notify.c
- elfldr notification example: https://github.com/ps5-payload-dev/elfldr/blob/master/notify.c
