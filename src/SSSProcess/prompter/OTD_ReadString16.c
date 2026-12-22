/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "otd.h"

unsigned short *OTD_ReadString16(void *s)
{
    unsigned short *buf = 0;
    int len = 0;

    if (s != 0 && StarRec_BStrStrLen(s, &len) == 0 && len >= 0) {
        buf = internStarRec_PAL_calloc(len + 1, 2);
        if (buf != 0) {
            if (StarRec_BStrReadString16(s, buf) != 0) {
                internStarRec_PAL_free(buf);
                buf = 0;
            }
        }
    }
    return buf;
}
