/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

extern const short StarRecPhone_chars[] __asm__("d_08179b24");

int StarRecPhone_Print(short code, char *text)
{
    int n;
    short c;

    if ((unsigned short)code > 0xff)
        return 0;
    c = StarRecPhone_chars[code];
    if (c == 0)
        return 0;
    n = 0;
    if (code < 32)
        text[n++] = '[';
    if (c > 0xff) {
        text[n++] = (unsigned short)c >> 8;
        text[n++] = c;
    } else
        text[n++] = c;
    if (code < 32)
        text[n++] = ']';
    text[n] = 0;
    return n;
}
