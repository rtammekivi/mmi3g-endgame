/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int StarRecCodes_Match(const short *codes, const short *pattern, int count, int pos)
{
    int i;

    for (i = 0; i < count; i++) {
        if (codes[pos + i] != pattern[i]) {
            if ((unsigned short)(pattern[i] - 2) > 29)
                return 0;
            if (StarRecPhone_IsClass(codes[pos + i], pattern[i]) <= 0)
                return 0;
        }
    }
    return 1;
}
