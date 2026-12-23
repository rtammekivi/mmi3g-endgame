typedef struct SrcState {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
    void *queue;
    void *conv;
    int bypass;
} SrcState;

typedef struct Src {
    int w0;
    int mode;
    int w8[4];
    unsigned int size;
    unsigned int block;
    int w32[3];
    unsigned int limit;
    int w48[3];
    unsigned int f60;
    SrcState s;
} Src;

extern int queue_level(void *q, unsigned int *level) __asm__("FUN_00024d9c");
extern int conv_info(void *c, int what, unsigned int *v) __asm__("FUN_000252e4");

int StarRec_SRC_getInfo(Src *h, int what, unsigned int *out)
{
    unsigned int size = 0;
    unsigned int level = 0;
    unsigned int need;
    unsigned int v = 0;
    int rc = 0x10003;

    if (out != 0) {
        rc = 0x18002;
        if (h != 0) {
            rc = 0;
            if (what == 1)
                v = h->f60;
            else if (what == 2)
                v = h->s.w0;
            else if (what == 3)
                v = h->s.w4;
            else if (what == 4)
                v = h->s.w8;
            else if (what == 5) {
                unsigned int left = 0x7fffffff;

                if (h->s.conv == 0 && h->s.bypass == 0) {
                    size = h->block;
                    rc = queue_level(h->s.queue, &level);
                } else if (h->s.bypass != 0) {
                    if (h->mode == 1)
                        size = h->limit;
                    else
                        size = h->size;
                    rc = queue_level(h->s.queue, &level);
                } else {
                    rc = conv_info(h->s.conv, 1, &need);
                    if (rc == 0) {
                        if (h->mode == 1) {
                            size = need;
                            rc = queue_level(h->s.queue, &level);
                        } else {
                            size = h->size;
                            level = need;
                        }
                    }
                }
                if (rc == 0) {
                    if (size > level)
                        left = size - level;
                    else
                        left = 0;
                }
                v = left;
            } else
                rc = 0x18003;
        }
        *out = v;
    }
    return rc;
}
