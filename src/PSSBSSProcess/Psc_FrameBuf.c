/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x7c8];
    unsigned char frame[0x210];
};

unsigned char *Psc_FrameBuf(struct Psc *d) __asm__("FUN_08185d8c");

unsigned char *Psc_FrameBuf(struct Psc *d)
{
    return d->frame;
}
