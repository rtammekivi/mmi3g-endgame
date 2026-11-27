/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static inline bool NV_SUCCEEDED(int r)
{
    return r >= 0;
}

struct nv_aout {
    char pad0[32];
    int x20;
    char pad24[8];
    int x2c;
    char pad30[8];
    int x38;
    char pad3c[4];
};

struct nv_amix {
    char pad0[4];
    int x4;
    char pad8[8];
    int x10;
    char pad14[8];
    int x1c;
    char pad20[8];
    int x28;
};

struct nv_apcm2 {
    char eos;
    char pad1[39];
    int x28;
    int rate;
    int chans;
    int bps;
    int bits;
    int x3c;
};

struct nv_abuf {
    int x0;
    nv_abuf *x4;
    int x8;
};

struct nv_adec {
    char pad0[0x1fc];
    nv_aout out;
    nv_amix mix;
    char pad268[0x2c];
    char x294;
    char pad295[0x467];
    nv_apcm2 pcm2;
    char lock[0x54];
    char sync[8];
    nv_abuf *buf;
};

struct nv_ainfo_out {
    nv_abuf *x0;
    char pad4[16];
    int x14;
    int rate;
    char pad1c[4];
    int is24;
    char pad24[4];
    int x28;
    int x2c;
    int x30;
    int x34;
    int x38;
    int x3c;
    int x40;
    char x44;
    char pad45[3];
    int x48;
};

int nv_buf_get(void *lock, nv_abuf **b) __asm__("FUN_08106bc0");
void nv_sync_wait(void *s, int t) __asm__("FUN_08165a00");

void nv_adec_get_info(nv_adec *a, nv_ainfo_out *o) __asm__("FUN_080dfc20");
void nv_adec_get_info(nv_adec *a, nv_ainfo_out *o)
{
    nv_apcm2 *p = &a->pcm2;
    nv_aout *t = &a->out;
    nv_amix *m = &a->mix;
    o->rate = p->rate;
    o->x2c = t->x20;
    o->x30 = t->x2c;
    o->x34 = t->x38;
    o->x38 = m->x10;
    o->x3c = m->x4;
    o->x40 = m->x1c;
    o->x28 = m->x28;
    o->x44 = a->x294;
    o->x48 = p->bits;
    if (p->chans == 24)
        o->is24 = 1;
    else
        o->is24 = 0;
    int r = nv_buf_get(a->lock, &a->buf);
    while (r == (int)0x80000012) {
        nv_sync_wait(a->sync, -1);
        r = nv_buf_get(a->lock, &a->buf);
    }
    if (NV_SUCCEEDED(r)) {
        o->x0 = a->buf->x4;
        o->x14 = a->buf->x8;
    } else
        o->x0 = 0;
}
