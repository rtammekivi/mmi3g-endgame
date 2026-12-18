/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SCLListData {
    char pad0[20];
    int f20;
    int f24;
    char pad28[8];
    int f36;
    int f40;
    int f44;
    char pad48[4];
    int f52;
    int f56;
};

int SCLList_ReadF44_2(struct SCLListData *d, int *v) __asm__("FUN_080848de");

int SCLList_ReadF44_2(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f44;
        r = 1;
    }
    return r;
}

int SCLList_ReadF24(struct SCLListData *d, int *v) __asm__("FUN_08084902");

int SCLList_ReadF24(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f24;
        r = 1;
    }
    return r;
}

int SCLList_ReadF20(struct SCLListData *d, int *v) __asm__("FUN_08084926");

int SCLList_ReadF20(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f20;
        r = 1;
    }
    return r;
}

int SCLList_ReadF36(struct SCLListData *d, int *v) __asm__("FUN_0808494a");

int SCLList_ReadF36(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f36;
        r = 1;
    }
    return r;
}

int SCLList_ReadF40_2(struct SCLListData *d, int *v) __asm__("FUN_0808496e");

int SCLList_ReadF40_2(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f40;
        r = 1;
    }
    return r;
}

int SCLList_ReadF52(struct SCLListData *d, int *v) __asm__("FUN_08084992");

int SCLList_ReadF52(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f52;
        r = 1;
    }
    return r;
}

int SCLList_ReadF56(struct SCLListData *d, int *v) __asm__("FUN_080849b6");

int SCLList_ReadF56(struct SCLListData *d, int *v)
{
    int r;

    if (d == 0 || v == 0) {
        r = 0;
    } else {
        *v = d->f56;
        r = 1;
    }
    return r;
}
