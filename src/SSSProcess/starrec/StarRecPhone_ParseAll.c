/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

int StarRecPhone_ParseAll(const char *text, short *codes, int max)
{
    int len;
    int n = 0;
    int code = 0;
    short *out;

    if (text == 0)
        return 0;
    if (*text == 0)
        goto out;
    out = codes;
    while (*text != 0) {
        if (*text == ' ') {
            text++;
        } else {
            if (n >= max)
                return -2;
            code = StarRecPhone_Parse(text, &len);
            if (code == -1)
                return -1;
            *out++ = code;
            n++;
            text += len;
        }
    }
out:
    if (code >= 0)
        return n;
    return code;
}
