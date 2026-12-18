/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[28];
    int f28;
};

int SCLList_ReadF28(struct SCLListData *d, int *v) __asm__("FUN_08082190");

int SCLList_ReadF28(struct SCLListData *d, int *v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 0;
    else
        *v = d->f28;
    return r;
}
