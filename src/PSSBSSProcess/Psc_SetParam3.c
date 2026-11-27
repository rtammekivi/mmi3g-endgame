/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x1b8];
    int p3;
};

void Psc_SendParam(struct Psc *d, unsigned int type) __asm__("FUN_08180b98");

void Psc_SetParam3(struct Psc *d, int v) __asm__("FUN_08180bd0");

void Psc_SetParam3(struct Psc *d, int v)
{
    int old = d->p3;

    d->p3 = v;
    if (v != 0) {
        if (old == v)
            return;
    }
    Psc_SendParam(d, 3);
}
