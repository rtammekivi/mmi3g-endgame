typedef struct SrcCount {
    int w0;
    int pads;
    int padded;
    void *queue;
} SrcCount;

typedef struct SrcTail {
    int mode;
    int w4[7];
    int fill;
    short first;
    short last;
    int w40[6];
    SrcCount c;
} SrcTail;

extern int q_get(void *q, short *dst, unsigned int n, unsigned int *pdone);

static inline void fill_samples(short *out, int n, int v)
{
    unsigned int i = 0;

    if (n > i) {
        i = n;
        do {
            *out++ = v;
        } while (--i != 0);
    }
}

int src_pull_padded(SrcTail *s, short *in, int n, int *out) __asm__("FUN_00024598");
int src_pull_padded(SrcTail *s, short *in, int n, int *out)
{
    unsigned int count;
    int rc = q_get(s->c.queue, in, n, &count);

    if (count != 0)
        s->last = in[count - 1];
    if (rc == 0x28004) {
        SrcTail *t = s;
        short *p = in + count;
        unsigned int left = n - count;
        short v;

        if (t->mode == 1) {
            rc = 0x18001;
            v = 0;
        } else {
            v = t->fill == 1 ? t->first : t->last;
            t->c.pads++;
            t->c.padded += left;
        }
        fill_samples(p, left, v);
    }
    *out = count;
    return rc;
}
