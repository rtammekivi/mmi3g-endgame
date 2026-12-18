/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[12];
    int f12;
};

int SCLList_GetF12(struct SCLListData *d) __asm__("FUN_08083054");

int SCLList_GetF12(struct SCLListData *d)
{
    int r = 0;

    if (d != 0)
        r = d->f12;
    return r;
}
