/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct SAIPData {
    char pad0[28];
    int f28;
};

int SAIP_SetF28(struct SAIPData *d, int v) __asm__("FUN_0809425a");

int SAIP_SetF28(struct SAIPData *d, int v)
{
    int r = 1;

    if (d == 0)
        r = 5;
    else
        d->f28 = v;
    return r;
}
