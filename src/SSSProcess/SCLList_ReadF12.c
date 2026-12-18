/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[12];
    int f12;
    int f16;
};

int SCLList_ReadF12(struct SCLListData *d, int *v) __asm__("FUN_08083fd4");

int SCLList_ReadF12(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f12;
        r = 1;
    }
    return r;
}

int SCLList_ReadF16(struct SCLListData *d, int *v) __asm__("FUN_08083ff8");

int SCLList_ReadF16(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f16;
        r = 1;
    }
    return r;
}
