/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[20];
    int f20;
    int f24;
    char pad28[4];
    int f32;
};

int SCLList_SetF32(struct SCLListData *d, int v) __asm__("FUN_08084788");

int SCLList_SetF32(struct SCLListData *d, int v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 0;
    else
        d->f32 = v;
    return r;
}

int SCLList_SetF20(struct SCLListData *d, int v) __asm__("FUN_080847ac");

int SCLList_SetF20(struct SCLListData *d, int v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 0;
    else
        d->f20 = v;
    return r;
}

int SCLList_SetF24(struct SCLListData *d, int v) __asm__("FUN_080847d0");

int SCLList_SetF24(struct SCLListData *d, int v)
{
    int r = 1;

    if (d == 0 || v == 0)
        r = 0;
    else
        d->f24 = v;
    return r;
}
