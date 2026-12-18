/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[40];
    int f40;
};

int SCLList_ReadF40(struct SCLListData *d, int *v) __asm__("FUN_080822c8");

int SCLList_ReadF40(struct SCLListData *d, int *v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 0;
    else
        *v = d->f40;
    return r;
}
