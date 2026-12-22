/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexFind_StartAll(struct LexFind *find)
{
    int err;

    if ((err = LexFind_Start(find, 0x7fffffffU >> (31 - find->len), find->defaultRight)) != 0)
        return err;
    return 0;
}
