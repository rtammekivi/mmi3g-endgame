/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Psc {
    char pad0[0x1008];
    unsigned char seq;
};

unsigned char Psc_NextSeq(struct Psc *d) __asm__("FUN_08186782");

unsigned char Psc_NextSeq(struct Psc *d)
{
    if (d->seq <= 126)
        d->seq++;
    else
        d->seq = 0;
    return d->seq;
}
