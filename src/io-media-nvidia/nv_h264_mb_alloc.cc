/* asmtree-cflags: -gcc=q3.3 -O2 -frename-registers -fno-gcse -fomit-frame-pointer */
struct fz_amb {
    char x[112];
};

struct fz_anb {
    char x[1];
};

struct fz_amv {
    int a;
    int b;
};

struct fz_abuf {
    int x0;
    int x4;
    int x8;
    int field;
    int x16;
    fz_amb *mb;
    fz_anb *nb;
    fz_amv *mv;
};

struct fz_actx {
    char pad0[0x4efc];
    fz_abuf buf;
    char pad4f1c[0x6c68 - 0x4f1c];
    int width;
};

struct fz_aparser {
    char pad0[68];
    fz_actx ctx;

    void fz_alloc(int n, int field) __asm__("FUN_081d7500");
    void fz_alloc_frame(int n) __asm__("FUN_081d7540");
    void fz_alloc_field(int n) __asm__("FUN_081d7660");
};

void fz_aparser::fz_alloc(int n, int field)
{
    if (field)
        fz_alloc_field(n);
    else
        fz_alloc_frame(n);
}

void fz_aparser::fz_alloc_frame(int n)
{
    fz_actx *c = &ctx;
    if (c->buf.field == 0 && c->width == n)
        return;
    if (c->buf.mb) {
        c->buf.mb -= 2;
        delete[] c->buf.mb;
        c->buf.mb = 0;
    }
    if (c->buf.nb) {
        delete[] c->buf.nb;
        c->buf.nb = 0;
    }
    if (c->buf.mv) {
        c->buf.mv -= 1;
        delete[] c->buf.mv;
        c->buf.mv = 0;
    }
    c->width = n;
    c->buf.field = 0;
    c->buf.mb = new fz_amb[n + 4] + 2;
    int sz = (n + 2) * 16;
    c->buf.nb = new fz_anb[sz];
    c->buf.mv = new fz_amv[sz + 1] + 1;
    c->buf.mv[-1].b = 0xfc000000;
    c->buf.mv[-1].a = 0xfc000000;
}

void fz_aparser::fz_alloc_field(int n)
{
    fz_actx *c = &ctx;
    if (c->buf.field != 0 && c->width == n)
        return;
    if (c->buf.mb) {
        c->buf.mb -= 2;
        delete[] c->buf.mb;
        c->buf.mb = 0;
    }
    if (c->buf.nb) {
        delete[] c->buf.nb;
        c->buf.nb = 0;
    }
    if (c->buf.mv) {
        c->buf.mv -= 1;
        delete[] c->buf.mv;
        c->buf.mv = 0;
    }
    c->width = n;
    c->buf.field = 1;
    c->buf.mb = new fz_amb[n * 2 + 6] + 2;
    int sz = (n * 2 + 4) * 16;
    c->buf.nb = new fz_anb[sz];
    c->buf.mv = new fz_amv[sz + 1] + 1;
    c->buf.mv[-1].b = 0xfc000000;
    c->buf.mv[-1].a = 0xfc000000;
}
