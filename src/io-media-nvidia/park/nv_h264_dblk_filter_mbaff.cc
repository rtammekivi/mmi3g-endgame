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

union ge_mf {
    unsigned short w;
    struct {
        unsigned short filt : 1;
        unsigned short intra : 1;
        unsigned short mask : 2;
        unsigned short top : 1;
        unsigned short field : 1;
        unsigned short on : 2;
    } b;
};

union ge_mrow {
    unsigned char f[4];
    ge_mf m;
};

struct ge_medge {
    ge_mrow r;
    unsigned char tc[4];
};

struct ge_mlbs {
    unsigned char a0, b0, a, b;
    ge_medge e[5];
    unsigned char a1, b1, pad[2];
};

struct ge_mcplane {
    unsigned char a0, b0, a, b;
    unsigned char tc[3][4];
    unsigned char a1, b1, pad[2];
};

struct ge_mcbs {
    ge_mrow r[3];
    ge_mcplane u;
    ge_mcplane v;
};

void ge_luma_h(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha,
               unsigned char beta) __asm__("FUN_081eeae0");
void ge_luma_v(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta,
               int stride) __asm__("FUN_081eec60");
void ge_chroma_h(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha,
                 unsigned char beta) __asm__("FUN_081eee00");
void ge_chroma_v(ge_dblk *d, unsigned char *pix, unsigned char tc0, unsigned char alpha, unsigned char beta,
                 int stride) __asm__("FUN_081eeee0");
void ge_luma_intra_h(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta) __asm__("FUN_081eefc0");
void ge_luma_intra_v(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta,
                     int stride) __asm__("FUN_081ef180");
void ge_chroma_intra_h(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta) __asm__("FUN_081ef340");
void ge_chroma_intra_v(ge_dblk *d, unsigned char *pix, unsigned char alpha, unsigned char beta,
                       int stride) __asm__("FUN_081ef3c0");

void ge_filter_mbaff(ge_dblk *d, unsigned char *y, unsigned char *u, unsigned char *v, ge_mlbs *l,
                     ge_mcbs *c) __asm__("FUN_081ed680");
void ge_filter_mbaff(ge_dblk *d, unsigned char *y, unsigned char *u, unsigned char *v, ge_mlbs *l, ge_mcbs *c)
{
    unsigned char *f;
    int n, j;
    unsigned int stride, half;
    int k, off, m;
    unsigned char alpha, beta;
    int e = 1;

    stride = d->sub.stride;
    if (l[0].e[0].r.m.b.field) {
        stride *= 2;
    }
    half = stride >> 1;

    {
        int i;
        if (l[0].e[0].r.m.b.mask) {
            unsigned int a[4], b[4];
            if (l[0].e[0].r.m.b.field) {
                a[0] = l[0].a0;
                a[1] = l[0].a0;
                a[2] = l[0].a1;
                a[3] = l[0].a1;
                b[0] = l[0].b0;
                b[1] = l[0].b0;
                b[2] = l[0].b1;
                b[3] = l[0].b1;
            } else {
                a[0] = l[0].a1;
                a[1] = l[0].a0;
                a[2] = l[0].a1;
                a[3] = l[0].a0;
                b[0] = l[0].b1;
                b[1] = l[0].b0;
                b[2] = l[0].b1;
                b[1] = l[0].b0;
            }
            m = l[0].e[0].r.m.b.mask;
            off = -4;
            for (j = 0; j < 2; j++)
                for (k = 0; k < 4; k++) {
                    int t = (k & m) == 0;
                    int fl = l[0].e[t].r.f[j];
                    if (fl & 1) {
                        ge_luma_h(d, y + off, l[0].e[t].tc[j], a[t], b[t]);
                    } else if (fl & 2) {
                        ge_luma_intra_h(d, y + off, a[t], b[t]);
                    }
                    off += stride;
                }
            for (j = 2; j < 4; j++)
                for (k = 0; k < 4; k++) {
                    int t = (k & m) == 0;
                    int fl = l[0].e[t].r.f[j];
                    if (fl & 1) {
                        ge_luma_h(d, y + off, l[0].e[t].tc[j], a[t + 2], b[t + 2]);
                    } else if (fl & 2) {
                        ge_luma_intra_h(d, y + off, a[t + 2], b[t + 2]);
                    }
                    off += stride;
                }
            e = 2;
            alpha = l[0].a;
            beta = l[0].b;
        } else {
            alpha = l[0].a0;
            beta = l[0].b0;
        }
        for (i = e; i < 5; i++) {
            if (l[0].e[i].r.m.b.on) {
                f = l[0].e[i].r.f;
                off = i * 4 - 8;
                for (j = 0; j < 4; j++) {
                    int fl = f[j];
                    if (fl & 1) {
                        for (k = 0; k < 4; k++) {
                            ge_luma_h(d, y + off, l[0].e[i].tc[j], alpha, beta);
                            off += stride;
                        }
                    } else if (fl & 2) {
                        for (k = 0; k < 4; k++) {
                            ge_luma_intra_h(d, y + off, alpha, beta);
                            off += stride;
                        }
                    } else {
                        off += stride * 4;
                    }
                }
            }
            alpha = l[0].a;
            beta = l[0].b;
        }
    }
    {
        int i;
        if (l[1].e[0].r.m.b.top) {
            alpha = l[1].a0;
            beta = l[1].b0;
            for (n = 0; n < 2; n++) {
                if (l[1].e[1 - n].r.m.b.on) {
                    f = l[1].e[1 - n].r.f;
                    off = (n - 8) * stride;
                    for (j = 0; j < 4; j++) {
                        int fl = f[j];
                        if (fl & 1) {
                            for (k = 0; k < 4; k++) {
                                ge_luma_v(d, y + off, l[1].e[1 - n].tc[j], alpha, beta, stride * 2);
                                off++;
                            }
                        } else if (fl & 2) {
                            for (k = 0; k < 4; k++) {
                                ge_luma_intra_v(d, y + off, alpha, beta, stride * 2);
                                off++;
                            }
                        } else {
                            off += 4;
                        }
                    }
                }
                alpha = l[1].a1;
                beta = l[1].b1;
            }
            e = 2;
            alpha = l[1].a;
            beta = l[1].b;
        } else {
            e = 1;
            alpha = l[1].a0;
            beta = l[1].b0;
        }
        for (i = e; i < 5; i++) {
            if (l[1].e[i].r.m.b.on) {
                f = l[1].e[i].r.f;
                off = stride * (i * 4 - 8);
                for (j = 0; j < 4; j++) {
                    int fl = f[j];
                    if (fl & 1) {
                        for (k = 0; k < 4; k++) {
                            ge_luma_v(d, y + off, l[1].e[i].tc[j], alpha, beta, stride);
                            off++;
                        }
                    } else if (fl & 2) {
                        for (k = 0; k < 4; k++) {
                            ge_luma_intra_v(d, y + off, alpha, beta, stride);
                            off++;
                        }
                    } else {
                        off += 4;
                    }
                }
            }
            alpha = l[1].a;
            beta = l[1].b;
        }
    }
    {
        int i;
        if (c[0].r[0].m.b.mask) {
            unsigned int a[4], b[4];
            if (c[0].r[0].m.b.field) {
                a[0] = c[0].u.a0;
                a[1] = c[0].u.a0;
                a[2] = c[0].u.a1;
                a[3] = c[0].u.a1;
                b[0] = c[0].u.b0;
                b[1] = c[0].u.b0;
                b[2] = c[0].u.b1;
                b[3] = c[0].u.b1;
            } else {
                a[0] = c[0].u.a1;
                a[1] = c[0].u.a0;
                a[2] = c[0].u.a1;
                a[3] = c[0].u.a0;
                b[0] = c[0].u.b1;
                b[1] = c[0].u.b0;
                b[2] = c[0].u.b1;
                b[1] = c[0].u.b0;
            }
            off = -2;
            for (j = 0; j < 2; j++)
                for (k = 0; k < 2; k++) {
                    int t = (k & 1) == 0;
                    int fl = c[0].r[t].f[j];
                    if (fl & 1) {
                        ge_chroma_h(d, u + off, c[0].u.tc[t][j], a[t], b[t]);
                    } else if (fl & 2) {
                        ge_chroma_intra_h(d, u + off, a[t], b[t]);
                    }
                    off += half;
                }
            for (j = 2; j < 4; j++)
                for (k = 0; k < 2; k++) {
                    int t = (k & 1) == 0;
                    int fl = c[0].r[t].f[j];
                    if (fl & 1) {
                        ge_chroma_h(d, u + off, c[0].u.tc[t][j], a[t + 2], b[t + 2]);
                    } else if (fl & 2) {
                        ge_chroma_intra_h(d, u + off, a[t + 2], b[t + 2]);
                    }
                    off += half;
                }
            e = 2;
            alpha = c[0].u.a;
            beta = c[0].u.b;
        } else {
            e = 1;
            alpha = c[0].u.a0;
            beta = c[0].u.b0;
        }
        for (i = e; i < 3; i++) {
            if (c[0].r[i].m.b.on) {
                f = c[0].r[i].f;
                off = i * 4 - 6;
                for (j = 0; j < 4; j++) {
                    int fl = f[j];
                    if (fl & 1) {
                        for (k = 0; k < 2; k++) {
                            ge_chroma_h(d, u + off, c[0].u.tc[i][j], alpha, beta);
                            off += half;
                        }
                    } else if (fl & 2) {
                        for (k = 0; k < 2; k++) {
                            ge_chroma_intra_h(d, u + off, alpha, beta);
                            off += half;
                        }
                    } else {
                        off += half * 2;
                    }
                }
            }
            alpha = c[0].u.a;
            beta = c[0].u.b;
        }
    }
    {
        int i;
        if (c[1].r[0].m.b.top) {
            alpha = c[1].u.a0;
            beta = c[1].u.b0;
            for (n = 0; n < 2; n++) {
                if (c[1].r[1 - n].m.b.on) {
                    f = c[1].r[1 - n].f;
                    off = (n - 4) * half;
                    for (j = 0; j < 4; j++) {
                        int fl = f[j];
                        if (fl & 1) {
                            for (k = 0; k < 2; k++) {
                                ge_chroma_v(d, u + off, c[1].u.tc[1 - n][j], alpha, beta, half * 2);
                                off++;
                            }
                        } else if (fl & 2) {
                            for (k = 0; k < 2; k++) {
                                ge_chroma_intra_v(d, u + off, alpha, beta, half * 2);
                                off++;
                            }
                        } else {
                            off += 2;
                        }
                    }
                }
                alpha = c[1].u.a1;
                beta = c[1].u.b1;
            }
            e = 2;
            alpha = c[1].u.a;
            beta = c[1].u.b;
        } else {
            e = 1;
            alpha = c[1].u.a0;
            beta = c[1].u.b0;
        }
        for (i = e; i < 3; i++) {
            if (c[1].r[i].m.b.on) {
                f = c[1].r[i].f;
                off = half * (i * 4 - 6);
                for (j = 0; j < 4; j++) {
                    int fl = f[j];
                    if (fl & 1) {
                        for (k = 0; k < 2; k++) {
                            ge_chroma_v(d, u + off, c[1].u.tc[i][j], alpha, beta, half);
                            off++;
                        }
                    } else if (fl & 2) {
                        for (k = 0; k < 2; k++) {
                            ge_chroma_intra_v(d, u + off, alpha, beta, half);
                            off++;
                        }
                    } else {
                        off += 2;
                    }
                }
            }
            alpha = c[1].u.a;
            beta = c[1].u.b;
        }
    }
    {
        int i;
        if (c[0].r[0].m.b.mask) {
            unsigned int a[4], b[4];
            if (c[0].r[0].m.b.field) {
                a[0] = c[0].v.a0;
                a[1] = c[0].v.a0;
                a[2] = c[0].v.a1;
                a[3] = c[0].v.a1;
                b[0] = c[0].v.b0;
                b[1] = c[0].v.b0;
                b[2] = c[0].v.b1;
                b[3] = c[0].v.b1;
            } else {
                a[0] = c[0].v.a1;
                a[1] = c[0].v.a0;
                a[2] = c[0].v.a1;
                a[3] = c[0].v.a0;
                b[0] = c[0].v.b1;
                b[1] = c[0].v.b0;
                b[2] = c[0].v.b1;
                b[1] = c[0].v.b0;
            }
            off = -2;
            for (j = 0; j < 2; j++)
                for (k = 0; k < 2; k++) {
                    int t = (k & 1) == 0;
                    int fl = c[0].r[t].f[j];
                    if (fl & 1) {
                        ge_chroma_h(d, v + off, c[0].v.tc[t][j], a[t], b[t]);
                    } else if (fl & 2) {
                        ge_chroma_intra_h(d, v + off, a[t], b[t]);
                    }
                    off += half;
                }
            for (j = 2; j < 4; j++)
                for (k = 0; k < 2; k++) {
                    int t = (k & 1) == 0;
                    int fl = c[0].r[t].f[j];
                    if (fl & 1) {
                        ge_chroma_h(d, v + off, c[0].v.tc[t][j], a[t + 2], b[t + 2]);
                    } else if (fl & 2) {
                        ge_chroma_intra_h(d, v + off, a[t + 2], b[t + 2]);
                    }
                    off += half;
                }
            e = 2;
            alpha = c[0].v.a;
            beta = c[0].v.b;
        } else {
            e = 1;
            alpha = c[0].v.a0;
            beta = c[0].v.b0;
        }
        for (i = e; i < 3; i++) {
            if (c[0].r[i].m.b.on) {
                f = c[0].r[i].f;
                off = i * 4 - 6;
                for (j = 0; j < 4; j++) {
                    int fl = f[j];
                    if (fl & 1) {
                        for (k = 0; k < 2; k++) {
                            ge_chroma_h(d, v + off, c[0].v.tc[i][j], alpha, beta);
                            off += half;
                        }
                    } else if (fl & 2) {
                        for (k = 0; k < 2; k++) {
                            ge_chroma_intra_h(d, v + off, alpha, beta);
                            off += half;
                        }
                    } else {
                        off += half * 2;
                    }
                }
            }
            alpha = c[0].v.a;
            beta = c[0].v.b;
        }
    }
    {
        int i;
        if (c[1].r[0].m.b.top) {
            alpha = c[1].v.a0;
            beta = c[1].v.b0;
            for (n = 0; n < 2; n++) {
                if (c[1].r[1 - n].m.b.on) {
                    f = c[1].r[1 - n].f;
                    off = (n - 4) * half;
                    for (j = 0; j < 4; j++) {
                        int fl = f[j];
                        if (fl & 1) {
                            for (k = 0; k < 2; k++) {
                                ge_chroma_v(d, v + off, c[1].v.tc[1 - n][j], alpha, beta, half * 2);
                                off++;
                            }
                        } else if (fl & 2) {
                            for (k = 0; k < 2; k++) {
                                ge_chroma_intra_v(d, v + off, alpha, beta, half * 2);
                                off++;
                            }
                        } else {
                            off += 2;
                        }
                    }
                }
                alpha = c[1].v.a1;
                beta = c[1].v.b1;
            }
            e = 2;
            alpha = c[1].v.a;
            beta = c[1].v.b;
        } else {
            e = 1;
            alpha = c[1].v.a0;
            beta = c[1].v.b0;
        }
        for (i = e; i < 3; i++) {
            if (c[1].r[i].m.b.on) {
                f = c[1].r[i].f;
                off = half * (i * 4 - 6);
                for (j = 0; j < 4; j++) {
                    int fl = f[j];
                    if (fl & 1) {
                        for (k = 0; k < 2; k++) {
                            ge_chroma_v(d, v + off, c[1].v.tc[i][j], alpha, beta, half);
                            off++;
                        }
                    } else if (fl & 2) {
                        for (k = 0; k < 2; k++) {
                            ge_chroma_intra_v(d, v + off, alpha, beta, half);
                            off++;
                        }
                    } else {
                        off += 2;
                    }
                }
            }
            alpha = c[1].v.a;
            beta = c[1].v.b;
        }
    }
}
