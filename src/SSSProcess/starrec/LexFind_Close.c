/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lexfind.h"

int LexFind_Close(struct LexFind *find)
{
    int slots[32] = {0};
    int dummy;
    int err;
    int i;

    if (find == 0)
        return 20737;
    for (i = 0; i < 32; i++) {
        slots[i] = find->slots[i];
        find->slots[i] = 0;
    }
    err = LexFind_Open(find, 0, 0, 0, 0, 0, 0, 0, &dummy);
    for (i = 0; i < 32; i++)
        find->slots[i] = slots[i];
    return err;
}
