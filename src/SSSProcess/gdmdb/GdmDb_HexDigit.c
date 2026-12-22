/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_HexDigit(unsigned char value, char *out) __asm__("FUN_080e4dc4");

int GdmDb_HexDigit(unsigned char value, char *out)
{
    int ret = 0;

    if (out == 0) {
        ret = 1;
    } else if (value <= 9) {
        *out = value + '0';
    } else if (value <= 15) {
        *out = value + 'W';
    } else {
        *out = 'X';
        ret = 1;
    }
    return ret;
}
