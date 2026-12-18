/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    int f0;
};

int SCLList_GetF0(struct SCLListData *d) __asm__("FUN_080817a4");

int SCLList_GetF0(struct SCLListData *d)
{
    int r = 1;

    if (d != 0)
        r = d->f0;
    return r;
}
