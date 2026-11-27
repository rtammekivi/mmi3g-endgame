/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxLink {
    char pad0[0x5c];
    unsigned int txlen;
    unsigned char txbuf[32];
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
unsigned char Sermux_CalcFCS(const unsigned char *p, int len) __asm__("FUN_0815d17c");

int Sermux_FlushCtrl(struct SermuxLink *l, void *dst, unsigned int *plen) __asm__("FUN_0815ddd8");

int Sermux_FlushCtrl(struct SermuxLink *l, void *dst, unsigned int *plen)
{
    int ret = 0;
    unsigned char *buf = l->txbuf;
    unsigned int n;
    unsigned char *p;

    n = l->txlen + 2;
    if (l->txlen != 0) {
        if (*plen >= n) {
            buf[3] = (l->txlen - 4) << 1 | 1;
            p = buf + l->txlen;
            *p++ = Sermux_CalcFCS(buf + 1, 3);
            *p = 0xf9;
            StarRec_PAL_memcpy(dst, buf, n);
            *plen = n;
            l->txlen = 0;
        } else
            ret = 5;
    } else
        ret = 1;
    if (ret != 0)
        *plen = 0;
    return ret;
}
