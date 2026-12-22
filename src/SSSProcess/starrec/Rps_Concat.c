/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

extern char s_08179f5c[];

void Rps_Concat(struct Rps *rps, const char *text, ...)
{
    va_list ap;
    char *buf = StarRec_PAL_strcpy(rps->buf, s_08179f5c);
    unsigned int len = StarRec_PAL_strlen(buf);

    va_start(ap, text);
    while (text != 0) {
        len += StarRec_PAL_strlen(text);
        if (len > 512) {
            text = 0;
        } else {
            StarRec_PAL_strcat(buf, text);
            text = va_arg(ap, const char *);
        }
    }
    va_end(ap);
}
