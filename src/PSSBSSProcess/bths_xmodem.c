/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */

struct xmodem {
    unsigned char state;
    char pad01[3];
    void *h;
    int (*put)(void);
    int (*read)(void *h, unsigned char *buf, int n, int timeout);
    int (*get)(void);
    int size;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int xmodem_init(struct xmodem *x, void *h) __asm__("FUN_08101b98");
int xmodem_init(struct xmodem *x, void *h)
{
    if (x == 0 || h == 0)
        return 6;
    StarRec_PAL_memset(x, 0, sizeof(x));
    x->state = 1;
    x->h = h;
    x->size = 0x400;
    return 0;
}

int xmodem_setPut(struct xmodem *x, int (*fn)(void)) __asm__("FUN_08101bdc");
int xmodem_setPut(struct xmodem *x, int (*fn)(void))
{
    if (x == 0 || fn == 0)
        return 6;
    x->put = fn;
    return 0;
}

int xmodem_setRead(struct xmodem *x, int (*fn)(void *, unsigned char *, int, int)) __asm__("FUN_08101bfe");
int xmodem_setRead(struct xmodem *x, int (*fn)(void *, unsigned char *, int, int))
{
    if (x == 0 || fn == 0)
        return 6;
    x->read = fn;
    return 0;
}

int xmodem_setGet(struct xmodem *x, int (*fn)(void)) __asm__("FUN_08101c20");
int xmodem_setGet(struct xmodem *x, int (*fn)(void))
{
    if (x == 0 || fn == 0)
        return 6;
    x->get = fn;
    return 0;
}

int xmodem_waitStart(struct xmodem *x) __asm__("FUN_08101c42");
int xmodem_waitStart(struct xmodem *x)
{
    int tries = 0;
    int cans = 0;
    char c;

    for (;;) {
        if (x->read(x->h, (unsigned char *)&c, 1, 6000) <= 0) {
            if (++tries > 9)
                return 1;
            continue;
        }
        tries = 0;
        switch (c) {
        case 21:
            return 2;
        case 6:
            return 0;
        case 67:
            return 3;
        case 24:
            if (++cans > 2)
                return 4;
            break;
        }
    }
}
