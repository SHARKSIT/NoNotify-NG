#include <fcntl.h>
#include <unistd.h>

#include <ps5/payload_main.h>
#include <ps5/libkernel.h>

/*
 * NoNotify-NG diagnostic symbol-resolution probe.
 *
 * Writes a plain-text result to /data/NoNotify-NG-diagnostic.txt so the
 * result can be inspected with a PS5 file manager. The probe does not call
 * the notification API, install hooks, patch memory, or suppress anything.
 *
 * Return codes:
 *   0 = symbol resolved and result file written
 *   1 = invalid payload arguments
 *   2 = symbol not resolved (result file written)
 *   3 = result file could not be written completely
 */

static int write_result(const char *message)
{
    const char *path = "/data/NoNotify-NG-diagnostic.txt";
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fd < 0) {
        return -1;
    }

    size_t length = 0;
    while (message[length] != '\0') {
        length++;
    }

    ssize_t written = write(fd, message, length);
    int close_result = close(fd);

    if (written != (ssize_t)length || close_result < 0) {
        return -1;
    }

    return 0;
}

int payload_main(struct payload_args *args)
{
    if (args == 0) {
        return 1;
    }

    uint64_t address = dynlib_resolve_symbol(
        __DLSYM_MODULE_ID_LIBKERNEL,
        "sceKernelSendNotificationRequest"
    );

    if (address != 0) {
        return write_result(
            "NoNotify-NG diagnostic\n"
            "result: RESOLVED\n"
            "symbol: sceKernelSendNotificationRequest\n"
            "scope: payload process only\n"
            "notifications blocked: NO\n"
        ) == 0 ? 0 : 3;
    }

    return write_result(
        "NoNotify-NG diagnostic\n"
        "result: NOT_RESOLVED\n"
        "symbol: sceKernelSendNotificationRequest\n"
        "scope: payload process only\n"
        "notifications blocked: NO\n"
    ) == 0 ? 2 : 3;
}
