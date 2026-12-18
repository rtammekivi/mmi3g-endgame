/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[4];
    int f4;
    int f8;
};

int SCLList_SetF4(struct SCLListData *d, int v) __asm__("FUN_080826ac");

int SCLList_SetF4(struct SCLListData *d, int v)
{
    int r = 1;

    if (d == 0)
        r = 0;
    else
        d->f4 = v;
    return r;
}

int SCLList_SetF8(struct SCLListData *d, int v) __asm__("FUN_080826c6");

int SCLList_SetF8(struct SCLListData *d, int v)
{
    int r = 1;

    if (d == 0)
        r = 0;
    else
        d->f8 = v;
    return r;
}
