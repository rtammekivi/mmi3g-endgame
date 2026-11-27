/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0x258];
    unsigned int p22;
};

void AC75_SendParam(struct AC75 *d, unsigned int type) __asm__("FUN_081681f0");

void AC75_SetParam22(struct AC75 *d, int v) __asm__("FUN_08168228");

void AC75_SetParam22(struct AC75 *d, int v)
{
    unsigned int old = d->p22;

    switch (v) {
    case -2:
        d->p22 = 4;
        break;
    case -1:
        d->p22 = 2;
        break;
    case 0:
        d->p22 = 1;
        break;
    case 1:
        d->p22 = 3;
        break;
    case 2:
        d->p22 = 5;
        break;
    default:
        d->p22 = 0;
        break;
    }
    if (d->p22 != old)
        AC75_SendParam(d, 22);
}
