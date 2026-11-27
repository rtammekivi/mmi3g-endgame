/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

int DeviceData_enumFromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_08089a68");

extern const struct enumtab adrTypeTab[] __asm__("d_08299e74");

int AdrType_fromStr(const char *s, int *out) __asm__("FUN_0808a018");

int AdrType_fromStr(const char *s, int *out)
{
    int ret = DeviceData_enumFromStr(s, out, adrTypeTab);

    if (ret != 0) {
        if (out != 0) {
            *out = 0;
            ret = 0;
        } else
            ret = 1;
    }
    return ret;
}
