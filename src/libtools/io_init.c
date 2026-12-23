typedef struct IoBuf {
    int w0;
    int w4;
    int size;
    int w12;
    int w16;
    int w20;
} IoBuf;

typedef struct IoState {
    int w0[15];
    int header;
} IoState;

typedef struct Io {
    void *write;
    void *read;
    void *seek;
    void *tell;
    void *ptr;
    unsigned int mode;
    int w24;
    IoBuf *buf;
    int w32;
    int w36;
    int w40;
    int w44;
    int w48;
    int w52;
    int w56[17];
    IoState state;
} Io;

extern int StarRec_PAL_GetEndianess(void);
extern void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);

int io_init(Io *h, unsigned int mode, int arg) __asm__("FUN_0001adcc");

int io_init(Io *h, unsigned int mode, int arg)
{
    int rc = 0;

    if (h == 0) {
        rc = 1;
    } else if (h->write == 0 || h->read == 0 || h->seek == 0 || h->tell == 0 || h->ptr == 0) {
        rc = 10;
    } else {
        h->mode = mode;
        h->w24 = arg;
        h->state.header = 0;
        h->w48 = 0;
        h->w52 = 0;
        h->w44 = 0;
        h->w36 = 0;
        h->w40 = 1;
        h->w32 = 0;
        if (StarRec_PAL_GetEndianess() == 0) {
            h->w36 = 1;
            h->w40 = 0;
        }
        switch (mode) {
        case 0:
        case 1:
        case 4: {
            int err = 0;
            IoBuf *b = internStarRec_PAL_calloc(24, 1);

            if (b == 0) {
                err = 10;
            } else {
                b->w0 = 0;
                b->w4 = 0;
                b->size = 1024;
                b->w12 = 0;
                b->w16 = 1;
                b->w20 = 0;
            }
            h->buf = b;
            rc = err;
            break;
        }
        case 2:
        case 3:
        case 5:
        case 6:
            break;
        default:
            rc = 2;
        }
    }
    return rc;
}
