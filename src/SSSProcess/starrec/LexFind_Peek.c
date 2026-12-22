/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexFind_Peek(struct LexFind *find, void *a, void **out, void *b, void *c)
{
    int err;

    if (find == 0 || a == 0 || b == 0 || c == 0)
        return 20737;
    LexFind_ReadBits(find, (const unsigned char **)&find->pos, find->span.layer, 1);
    err = LexFind_Read(find, a, out, b, c);
    if (err == 0 && find->f360 != 0 && out != 0)
        *out = find->f232;
    return err;
}
