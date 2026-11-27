/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
void *mp4_calloc(unsigned n) __asm__("FUN_0816fee0");
void mp4_free(void *p) __asm__("FUN_0816ff20");

struct he_frame {
    unsigned char y[0x220];
    unsigned char c[0xcf0 - 0x220];
    unsigned mask;
    char pad_cf4[4];
    unsigned char *py;
    unsigned char *pu;
    unsigned char *pv;
    char pad_d04[0xec4 - 0xd04];
    int ystride;
    int cstride;
    int type;
};

struct he_job {
    int x;
    void *a;
    void *b;
    he_frame *c;
};

struct he_entry {
    char pad[0x2fc];
    he_job j;
};

struct he_queue {
    int n;
    he_entry *buf;
    void *a;
    void *b;
    he_frame *c;
};

struct he_gdc {
    void *vt;
    unsigned f4;
    unsigned f8;
    char pad0c[0x33c - 12];
    he_queue q;
};

int he_gdc_queue_alloc(he_gdc *g, int w, int h) __asm__("FUN_08252ca0");

int he_gdc_queue_alloc(he_gdc *g, int w, int h)
{
    he_queue *q = &g->q;
    if (q->buf)
        mp4_free(q->buf);
    q->buf = (he_entry *)mp4_calloc(w * h * sizeof(he_entry));
    if (!q->buf)
        return 0x80000010;
    return 0;
}
