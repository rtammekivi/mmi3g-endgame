/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x1bc];
    int p9;
    int p9sent;
};

void Psc_SendParam(struct Psc *d, unsigned int type) __asm__("FUN_08180b98");

void Psc_SetParam9(struct Psc *d, int v) __asm__("FUN_08180c00");

void Psc_SetParam9(struct Psc *d, int v)
{
    int old = d->p9;

    d->p9 = v;
    if (old != v || d->p9sent == 0) {
        Psc_SendParam(d, 9);
        d->p9sent = 1;
    }
}
