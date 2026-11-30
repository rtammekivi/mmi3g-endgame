/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x7c8];
    char buf[0x210];
    char pad9d8[0x1018 - 0x9d8];
    int f1018;
    int f101c;
    int f1020;
    char f1024;
    char pad1025[3];
    int f1028;
    int f102c;
    int f1030;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void Psc_ClearFrame(struct Psc *d) __asm__("FUN_08185c48");

void Psc_ClearFrame(struct Psc *d)
{
    d->f1018 = 0;
    d->f1024 = 0;
    d->f101c = 0;
    d->f1020 = 0;
    d->f102c = 0;
    d->f1028 = 0;
    d->f1030 = 0;
    StarRec_PAL_memset(d->buf, 0, sizeof(d->buf));
}
