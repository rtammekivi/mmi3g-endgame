/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[8];
    int f8;
};

int SCLList_ReadF82(struct SCLListData *d, int *v) __asm__("FUN_08084a64");

int SCLList_ReadF82(struct SCLListData *d, int *v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 0;
    else
        *v = d->f8;
    return r;
}
