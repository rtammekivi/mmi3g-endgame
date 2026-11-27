/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

int fbus_getCodec(const char *name)
{
    int ret = -1;
    int i = 0;
    const char *c;

    while (name != 0) {
        c = fbus_codecs[i].name;
        if (c == 0)
            break;
        if (StarRec_PAL_strncmp(name, c, StarRec_PAL_strlen(c)) == 0) {
            ret = i;
            break;
        }
        i++;
    }
    return ret;
}
