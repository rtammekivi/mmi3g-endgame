/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxLink {
    char pad0[0x5c];
    unsigned int txlen;
    unsigned char txbuf[32];
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");

int Sermux_QueueCtrl(struct SermuxLink *l, unsigned char *data, unsigned int n) __asm__("FUN_0815de68");

int Sermux_QueueCtrl(struct SermuxLink *l, unsigned char *data, unsigned int n)
{
    unsigned char *buf = l->txbuf;
    unsigned int len = l->txlen;
    int ret = 0;

    if (n + len + 2 <= 30) {
        if (len == 0) {
            buf[0] = 0xf9;
            buf[1] = 3;
            buf[2] = 0xef;
            buf[3] = 0;
            len = 4;
        }
        *data &= ~2;
        StarRec_PAL_memcpy(buf + len, data, n);
        len += n;
        l->txlen = len;
    } else
        ret = 1;
    return ret;
}
