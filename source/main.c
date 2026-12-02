#include <ps5/payload_main.h>
#include <ps5/libkernel.h>

/*
 * NoNotify-NG diagnostic symbol-resolution probe.
 *
 * This ELF checks whether the PS5SDK resolver can find
 * sceKernelSendNotificationRequest in the current process context.
 *
 * It does not call the notification function, install hooks, patch memory,
 * suppress notifications, or change system behavior.
 *
 * Return codes:
 *   0 = symbol address resolved
 *   1 = invalid payload arguments
 *   2 = symbol not resolved
 */
int payload_main(struct payload_args *args)
{
    if (args == 0) {
        return 1;
    }

    uint64_t address = dynlib_resolve_symbol(
        __DLSYM_MODULE_ID_LIBKERNEL,
        "sceKernelSendNotificationRequest"
    );

    return address != 0 ? 0 : 2;
}
