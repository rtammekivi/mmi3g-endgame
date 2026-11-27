/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct he_frame {
    unsigned char y[0x220];
    unsigned char c[0xcf8 - 0x220];
    unsigned char *py;
    unsigned char *pu;
    unsigned char *pv;
    char pad_d04[0xec4 - 0xd04];
    int ystride;
    int cstride;
};

struct he_queue {
    int n;
    void *buf;
    void *a;
    void *b;
    he_frame *c;
};

struct he_gdc {
    char pad[0x33c];
    he_queue q;
};

void he_gdc_frame_i(he_gdc *g) __asm__("FUN_08252e60");

void he_gdc_frame_i(he_gdc *g)
{
    unsigned char *s = g->q.c->y;
    unsigned char *t = g->q.c->c;
    int i, j;
    for (i = 0; i < 16; i++)
        for (j = 0; j < 16; j++)
            g->q.c->py[g->q.c->ystride * i + j] = *s++;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            g->q.c->pu[g->q.c->cstride * i + j] = *t++;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            g->q.c->pv[g->q.c->cstride * i + j] = *t++;
}
