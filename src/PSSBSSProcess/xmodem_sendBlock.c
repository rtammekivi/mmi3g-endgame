/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct xmodem {
    unsigned char block;
    char pad01[3];
    void *h;
    int (*put)(void *h, char *buf, int n);
};

int xmodem_waitStart(struct xmodem *x) __asm__("FUN_08101c42");

static __inline__ unsigned short xmodem_crc16(const char *p, int n)
{
    unsigned int crc = 0;
    int i;

    while (--n >= 0) {
        crc ^= *p++ << 8;
        for (i = 0; i < 8; i++) {
            if ((crc >> 15) & 1)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
        }
    }
    return crc;
}

int xmodem_sendBlock(struct xmodem *x, char *buf, int n) __asm__("FUN_08101cc4");

int xmodem_sendBlock(struct xmodem *x, char *buf, int n)
{
    unsigned short crc;

    if (n == 0x400)
        buf[0] = 2;
    else
        buf[0] = 1;
    buf[1] = x->block;
    buf[2] = ~x->block;
    x->block++;
    crc = xmodem_crc16(buf + 3, n);
    buf[n + 3] = crc >> 8;
    buf[n + 4] = crc;
    x->put(x->h, buf, n + 5);
    return xmodem_waitStart(x);
}
