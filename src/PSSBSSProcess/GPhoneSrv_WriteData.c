/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrvIo {
    void *h;
    char pad4[0x2c - 0x4];
    int (*write)(void *h, const char *buf, unsigned int len, int ch);
};

struct GPhoneSrv {
    void *phone;
    char pad4[0xc - 0x4];
    struct GPhoneSrvIo *io;
};

unsigned int GPhoneSrv_WriteData(struct GPhoneSrv *d, const char *buf, unsigned int len, int ch) __asm__("FUN_0815ca70");

unsigned int GPhoneSrv_WriteData(struct GPhoneSrv *d, const char *buf, unsigned int len, int ch)
{
    unsigned int i;
    int bad = (buf == 0) | (len == 0);

    if (!bad) {
        for (i = bad; ++i <= len; )
            ;
        d->io->write(d->io->h, buf, len, ch);
    }
    return len;
}
