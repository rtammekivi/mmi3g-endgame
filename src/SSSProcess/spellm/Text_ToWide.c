/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spellm.h"

int Text_ToWide(const void *in, unsigned int *out, int charset, int max)
{
    if (charset == 4) {
        const unsigned char *p = in;
        int n = 0;

        while (*p != 0) {
            n++;
            if (n > max)
                return 11;
            *out++ = *p++;
        }
        *out = 0;
    } else if (charset == 1000) {
        const unsigned short *p = in;
        int n = 0;

        while (*p != 0) {
            n++;
            if (n > max)
                return 11;
            *out++ = *p++;
        }
        *out = 0;
    } else if (charset == 106) {
        const char *p = in;
        unsigned int c;
        int n = 0;

        while (*p != 0) {
            n++;
            if (n > max)
                return 11;
            if (*p >= 0) {
                *out++ = (unsigned char)*p++;
            } else {
                if (Utf8_Read(&p, &c) == 0)
                    return 7;
                *out++ = c;
            }
        }
        *out = 0;
    }
    return 0;
}
