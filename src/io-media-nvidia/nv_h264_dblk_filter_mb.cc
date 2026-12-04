/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ge_sub {
    int x0;
    char pad4[32 - 4];
    int stride;
    int cstride;
};

struct ge_dblk {
    void *vt;
    char pad4[64 - 4];
    ge_sub sub;
};

union ge_bs {
    unsigned char v;
    struct {
        unsigned char filt : 1;
        unsigned char intra : 1;
        unsigned char : 4;
        unsigned char on : 2;
    } b;
};

struct ge_ledge {
    ge_bs f[4];
    unsigned char tc[4];
};

struct ge_lbs {
    unsigned char a0, b0, a, b;
    ge_ledge e[4];
};

struct ge_cplane {
    unsigned char a0, b0, a, b;
    unsigned char tc[2][4];
};

struct ge_cbs {
    ge_bs f[2][4];
    ge_cplane u;
    ge_cplane v;
};

void ge_luma_h(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta) __asm__("FUN_081eeae0");
void ge_luma_v(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta, int stride) __asm__("FUN_081eec60");
void ge_chroma_h(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta) __asm__("FUN_081eee00");
void ge_chroma_v(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta, int stride) __asm__("FUN_081eeee0");
void ge_luma_intra_h(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta) __asm__("FUN_081eefc0");
void ge_luma_intra_v(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta, int stride) __asm__("FUN_081ef180");
void ge_chroma_intra_h(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta) __asm__("FUN_081ef340");
void ge_chroma_intra_v(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta, int stride) __asm__("FUN_081ef3c0");

void ge_filter_mb(ge_dblk *d, unsigned char *y, unsigned char *u, unsigned char *v, ge_lbs *l, ge_cbs *c) __asm__("FUN_081ecee0");
void ge_filter_mb(ge_dblk *d, unsigned char *y, unsigned char *u, unsigned char *v, ge_lbs *l, ge_cbs *c)
{
    ge_bs *f;
    int i, j, k, off;
    unsigned char alpha, beta;

    alpha = l[0].a0;
    beta = l[0].b0;
    for (i = 0; i < 4; i++) {
        if (l[0].e[i].f[0].b.on) {
            f = l[0].e[i].f;
            off = i * 4 - 4;
            for (j = 0; j < 4; j++) {
                int b = f[j].v;
                if (b & 1) {
                    for (k = 0; k < 4; k++) {
                        ge_luma_h(d, y + off, l[0].e[i].tc[j], alpha, beta);
                        off += d->sub.stride;
                    }
                } else if (b & 2) {
                    for (k = 0; k < 4; k++) {
                        ge_luma_intra_h(d, y + off, alpha, beta);
                        off += d->sub.stride;
                    }
                } else
                    off += d->sub.stride * 4;
            }
        }
        alpha = l[0].a;
        beta = l[0].b;
    }

    alpha = l[1].a0;
    beta = l[1].b0;
    for (i = 0; i < 4; i++) {
        if (l[1].e[i].f[0].b.on) {
            f = l[1].e[i].f;
            off = d->sub.stride * (i * 4 - 4);
            for (j = 0; j < 4; j++) {
                int b = f[j].v;
                if (b & 1) {
                    for (k = 0; k < 4; k++) {
                        ge_luma_v(d, y + off, l[1].e[i].tc[j], alpha, beta, d->sub.stride);
                        off++;
                    }
                } else if (b & 2) {
                    for (k = 0; k < 4; k++) {
                        ge_luma_intra_v(d, y + off, alpha, beta, d->sub.stride);
                        off++;
                    }
                } else
                    off += 4;
            }
        }
        alpha = l[1].a;
        beta = l[1].b;
    }

    alpha = c[0].u.a0;
    beta = c[0].u.b0;
    for (i = 0; i < 2; i++) {
        if (c[0].f[i][0].b.on) {
            f = c[0].f[i];
            off = i * 4 - 2;
            for (j = 0; j < 4; j++) {
                int b = f[j].v;
                if (b & 1) {
                    for (k = 0; k < 2; k++) {
                        ge_chroma_h(d, u + off, c[0].u.tc[i][j], alpha, beta);
                        off += d->sub.cstride;
                    }
                } else if (b & 2) {
                    for (k = 0; k < 2; k++) {
                        ge_chroma_intra_h(d, u + off, alpha, beta);
                        off += d->sub.cstride;
                    }
                } else
                    off += d->sub.cstride * 2;
            }
        }
        alpha = c[0].u.a;
        beta = c[0].u.b;
    }

    alpha = c[1].u.a0;
    beta = c[1].u.b0;
    for (i = 0; i < 2; i++) {
        if (c[1].f[i][0].b.on) {
            f = c[1].f[i];
            off = d->sub.cstride * (i * 4 - 2);
            for (j = 0; j < 4; j++) {
                int b = f[j].v;
                if (b & 1) {
                    for (k = 0; k < 2; k++) {
                        ge_chroma_v(d, u + off, c[1].u.tc[i][j], alpha, beta, d->sub.cstride);
                        off++;
                    }
                } else if (b & 2) {
                    for (k = 0; k < 2; k++) {
                        ge_chroma_intra_v(d, u + off, alpha, beta, d->sub.cstride);
                        off++;
                    }
                } else
                    off += 2;
            }
        }
        alpha = c[1].u.a;
        beta = c[1].u.b;
    }

    alpha = c[0].v.a0;
    beta = c[0].v.b0;
    for (i = 0; i < 2; i++) {
        if (c[0].f[i][0].b.on) {
            f = c[0].f[i];
            off = i * 4 - 2;
            for (j = 0; j < 4; j++) {
                int b = f[j].v;
                if (b & 1) {
                    for (k = 0; k < 2; k++) {
                        ge_chroma_h(d, v + off, c[0].v.tc[i][j], alpha, beta);
                        off += d->sub.cstride;
                    }
                } else if (b & 2) {
                    for (k = 0; k < 2; k++) {
                        ge_chroma_intra_h(d, v + off, alpha, beta);
                        off += d->sub.cstride;
                    }
                } else
                    off += d->sub.cstride * 2;
            }
        }
        alpha = c[0].v.a;
        beta = c[0].v.b;
    }

    alpha = c[1].v.a0;
    beta = c[1].v.b0;
    for (i = 0; i < 2; i++) {
        if (c[1].f[i][0].b.on) {
            f = c[1].f[i];
            off = d->sub.cstride * (i * 4 - 2);
            for (j = 0; j < 4; j++) {
                int b = f[j].v;
                if (b & 1) {
                    for (k = 0; k < 2; k++) {
                        ge_chroma_v(d, v + off, c[1].v.tc[i][j], alpha, beta, d->sub.cstride);
                        off++;
                    }
                } else if (b & 2) {
                    for (k = 0; k < 2; k++) {
                        ge_chroma_intra_v(d, v + off, alpha, beta, d->sub.cstride);
                        off++;
                    }
                } else
                    off += 2;
            }
        }
        alpha = c[1].v.a;
        beta = c[1].v.b;
    }
}
