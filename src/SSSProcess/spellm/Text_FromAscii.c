/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Text_FromAscii(const unsigned char *in, void *out, int charset)
{
    if (charset == 4) {
        char *p = out;

        while (*in != 0)
            *p++ = *in++;
        *p = 0;
    } else if (charset == 1000) {
        short *p = out;

        while (*in != 0)
            *p++ = *in++;
        *p = 0;
    } else if (charset == 106) {
        char *p = out;

        while (*in != 0) {
            if (Utf8_Write(*in++, &p) != 0)
                return 5;
        }
        *p = 0;
    }
    return 0;
}
