# Testing Plan

No firmware is currently marked as supported. A successful build is not proof of runtime compatibility.

## Initial target matrix

These are planned research targets, not confirmed support claims.

| Firmware | Console model | Build | Payload notices suppressed | Native notices preserved | Stability | Status |
|---|---|---|---|---|---|---|
| 7.61 | PS5 Slim | Not available | Not tested | Not tested | Not tested | Research target |
| 10.01 | PS5 Pro | Not available | Not tested | Not tested | Not tested | Research target |

Do not run a build against either target until the implementation has a verified firmware-specific path and a recovery plan.

## Required test cases

### A. Baseline
- Boot the console normally.
- Record representative native system notifications.
- Run representative payloads without NoNotify-NG and record their notifications.
- Confirm the baseline is repeatable.

### B. Suppression
- Load NoNotify-NG.
- Run each selected payload.
- Confirm payload-originated notifications are suppressed.
- Confirm NoNotify-NG itself produces no notification.

### C. System preservation
- Trigger the same native notifications recorded in the baseline.
- Confirm they remain visible and behave normally.
- Include alerts from different system components where safely reproducible.

### D. Stability and recovery
- Repeat tests across multiple launches.
- Test payload load order and repeated initialization.
- Check for freezes, kernel panics, hangs, and unexpected notification loss.
- Confirm a reboot restores the unmodified system state.
- Do not test Rest Mode or other sensitive transitions until a safe test plan exists.

## Release gate

A firmware may be listed as supported only when:
- the build is reproducible;
- payload-originated notifications are suppressed;
- native system notifications are preserved;
- repeated tests complete without crashes or hangs;
- the exact console model and firmware are recorded.

## Test report template

```text
Firmware:
Console model:
NoNotify-NG build/commit:
Payloads tested:
Payload notifications suppressed:
Native notifications preserved:
Stability observations:
Crashes / hangs:
Tester:
Date:
```
