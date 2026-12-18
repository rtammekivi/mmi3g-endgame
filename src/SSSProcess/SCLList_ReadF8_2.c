/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[8];
    int f8;
};

int SCLList_ReadF8_2(struct SCLListData *d, int *v) __asm__("FUN_08083030");

int SCLList_ReadF8_2(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f8;
        r = 1;
    }
    return r;
}
