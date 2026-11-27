/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char TRANSPORT_RFCOMM[] __asm__("s_0837b9e8");
extern const char TRANSPORT_L2CAP[] __asm__("s_0837b9fc");

int fbus_getTransport(const char *s, int *out)
{
    int ret = 1;
    int t = 0;

    if (s != 0) {
        if (StarRec_PAL_strcmp(s, TRANSPORT_RFCOMM) == 0) {
            ret = 0;
        } else if (StarRec_PAL_strcmp(s, TRANSPORT_L2CAP) == 0) {
            t = 1;
            ret = 0;
        }
    }
    if (ret == 0 && out != 0)
        *out = t;
    return ret;
}
