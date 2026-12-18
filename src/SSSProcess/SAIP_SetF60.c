/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPData {
    char pad0[60];
    int f60;
};

int SAIP_SetF60(struct SAIPData *d, int v) __asm__("FUN_0809429c");

int SAIP_SetF60(struct SAIPData *d, int v)
{
    int r = 1;

    if (d == 0)
        r = 5;
    else
        d->f60 = v;
    return r;
}
