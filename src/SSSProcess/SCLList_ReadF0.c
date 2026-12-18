/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    int f0;
};

int SCLList_ReadF0(struct SCLListData *d, int *v) __asm__("FUN_0808187c");

int SCLList_ReadF0(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f0;
        r = 1;
    }
    return r;
}
