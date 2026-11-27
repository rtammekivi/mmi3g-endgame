/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrvIo {
    void *h;
    char pad4[0x30 - 0x4];
    int (*read)(void *h, char *buf, int len, int ch);
};

struct GPhoneSrv {
    void *phone;
    char pad4[0xc - 0x4];
    struct GPhoneSrvIo *io;
    char pad10[0x1c10 - 0x10];
    char rxBuf[4][0x401];
    int rxA[4];
    int rxB[4];
    unsigned int rxLen[4];
};

int GPhoneSrv_FlushChannel(struct GPhoneSrv *d, unsigned int ch) __asm__("FUN_0815b948");

int GPhoneSrv_FlushChannel(struct GPhoneSrv *d, unsigned int ch)
{
    char buf[100];
    int ret = 0;
    int cnt = 1024;
    unsigned int n;
    int r;

    if (d == 0)
        return -9999;
    if (ch <= 3) {
        d->rxB[ch] = 0;
        d->rxA[ch] = 0;
        if (d->rxLen[ch] != 0) {
            n = d->rxLen[ch];
            if (n > 0x80)
                n = 0x80;
            d->rxBuf[ch][n] = 0;
            d->rxLen[ch] = 0;
        }
        while ((r = d->io->read(d->io->h, buf, 99, ch)) > 0) {
            buf[r] = 0;
            if (--cnt == 0)
                break;
        }
    } else
        ret = -1;
    return ret;
}
