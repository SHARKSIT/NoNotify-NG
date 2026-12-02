# Interception Feasibility — SDK Source Audit

## Audit date

2026-12-02

## Scope

This audit checks what the current public PS5Dev/PS5SDK source actually provides for resolving `sceKernelSendNotificationRequest`. It does not inspect a retail console binary and is not a reverse-engineered specification of the notification subsystem.

## Sources inspected

- `PS5Dev/PS5SDK` current `main` tree.
- `crt/libkernel.c`.
- `crt/dlsym.c`.
- `docs/dlsym.md`.
- Public payload examples in `ps5-payload-dev/shsrv/notify.c` and `ps5-payload-dev/elfldr/notify.c`.

## Findings

1. The public payload examples declare `sceKernelSendNotificationRequest` directly and call it with a request structure. This demonstrates use of the API by those payloads; it does not demonstrate a global hook or caller-identification facility.
2. The current PS5SDK `crt/libkernel.c` source does not contain a `_Fn_` entry for `sceKernelSendNotificationRequest`. Therefore the SDK's standard libkernel CRT resolver does not expose this function through its generated libkernel function-stub table at the audited revision.
3. The SDK's DLSym documentation describes resolving symbols from loaded modules using `DYNLIB_RESOLVE` and `dynlib_resolve_symbol`, after module initialization. That is a module symbol-resolution mechanism, not a documented facility for replacing an existing function in other processes.
4. The absence of this API from the SDK CRT table does not prove that the symbol is unavailable from the console's libkernel, nor does it prove that a manually resolved symbol would be interceptable. Those questions require target-firmware investigation.
5. The SDK's documented `payload_main()` entrypoint and CRT initialization order do not, by themselves, provide a supported system-wide interception point.

## Consequence for NoNotify-NG

A normal payload that merely resolves or declares `sceKernelSendNotificationRequest` cannot be assumed to intercept calls made by unrelated processes or native system components. Adding a local wrapper would only be a controlled experiment for calls that are demonstrably routed through that wrapper.

No global patch, kernel offset, function prologue, syscall number, or firmware support claim is justified by this audit.

## Next experiments

1. Build a harmless symbol-resolution probe that reports only whether the target process can resolve the API from the expected module; it must not patch or replace the function.
2. Compare the result on each target firmware independently (initial targets: PS5 Slim 7.61 and PS5 Pro 10.01).
3. Trace representative payload call paths and determine whether calls are direct imports, explicit dynamic lookups, or routed through a shared helper.
4. Identify a reliable caller-provenance signal before considering selective suppression.
5. Keep all unclassified calls on the original behavior path (fail open).

## References

- PS5SDK: https://github.com/PS5Dev/PS5SDK
- DLSym documentation: https://github.com/PS5Dev/PS5SDK/blob/main/docs/dlsym.md
- SDK libkernel CRT source: https://github.com/PS5Dev/PS5SDK/blob/main/crt/libkernel.c
- shsrv notification example: https://github.com/ps5-payload-dev/shsrv/blob/master/notify.c
- elfldr notification example: https://github.com/ps5-payload-dev/elfldr/blob/master/notify.c
