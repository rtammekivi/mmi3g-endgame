/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct xmodem {
    unsigned char block;
    char pad01[3];
    void *h;
    int (*put)(void *h, char *buf, int n);
    int (*read)(void *h, unsigned char *buf, int n, int timeout);
    int (*get)(void *h, char *buf, int n);
    int size;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int xmodem_waitStart(struct xmodem *x) __asm__("FUN_08101c42");
int xmodem_sendBlock(struct xmodem *x, char *buf, int n) __asm__("FUN_08101cc4");

int xmodem_send(struct xmodem *x, int len) __asm__("FUN_08101d64");

int xmodem_send(struct xmodem *x, int len)
{
    char buf[0x408];
    int off;
    int n;
    int retries = 0;

    if (x->read == 0 || x->put == 0)
        return 6;
    x->block = 1;
    switch (xmodem_waitStart(x)) {
    case 2:
        x->size = 0x80;
        break;
    case 3:
        x->size = 0x400;
        break;
    default:
        return 5;
    }
    off = 0;
    while (off < len && retries < 10) {
        n = len - off;
        if (n > x->size)
            x->get(x->h, buf + 3, x->size);
        else {
            StarRec_PAL_memset(buf + 3, 26, x->size);
            x->get(x->h, buf + 3, n);
        }
        switch ((unsigned int)xmodem_sendBlock(x, buf, x->size)) {
        case 2:
            retries++;
            x->block--;
            break;
        case 0:
            off += x->size;
            break;
        case 4:
            return 4;
        default:
            return 5;
        }
    }
    if (retries >= 10) {
        buf[0] = 0x18;
        buf[1] = 0x18;
        buf[2] = 0x18;
        xmodem_sendBlock(x, buf, 3);
        return 5;
    }
    buf[0] = 4;
    x->put(x->h, buf, 1);
    return 0;
}
