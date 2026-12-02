#include <ps5/payload_main.h>

/*
 * NoNotify-NG diagnostic smoke test.
 *
 * This first ELF only verifies that a PS5SDK payload can be built and
 * entered by the payload loader. It deliberately does not send, suppress,
 * hook, or modify any notification.
 */
int payload_main(struct payload_args *args)
{
    return args != 0 ? 0 : 1;
}
