/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Utf8_Write(unsigned int c, char **out)
{
    int mask = 0xff;
    int lead = 0;
    int shift = 0;

    if (c > 0x7f) {
        lead = 0xc0;
        shift = 6;
        if (c > 0x7ff) {
            lead = 0xe0;
            shift = 12;
            if (c > 0xffff) {
                lead = 0xf0;
                shift = 18;
                if (c > 0x1fffff)
                    return 7;
            }
        }
    }
    for (; shift >= 0; shift -= 6) {
        if (out != 0)
            *(*out)++ = lead | (mask & (c >> shift));
        lead = 0x80;
        mask = 0x3f;
    }
    return 0;
}
