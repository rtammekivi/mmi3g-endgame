/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nc_mbf {
    unsigned short flags;
    char pad[8];
};

struct nc_pi {
    unsigned char t;
    unsigned char w;
    unsigned char p2[2];
    unsigned char blk[4][4];
    unsigned char x[4];
    unsigned char y[4];
};

struct nc_si {
    unsigned char t;
    unsigned char w;
    unsigned char p2[2];
    unsigned char blk[4];
    unsigned char x[4];
    unsigned char y[4];
};

struct nc_mb {
    char pad0[4];
    short type;
    char field;
    char pad7[12 - 7];
    signed char db;
    signed char mb;
    signed char dc;
    signed char mc;
    char pad10[20 - 16];
    nc_pi *tbl;
    nc_si *sub[4];
    char pad40[4];
    short left;
    short top;
    short topr;
    short topl;
    char pad52[0x1c4 - 52];
};

struct nc_slice {
    int pad0;
    int idx;
    nc_mbf *flags;
    int pad12;
    nc_mb *mbs;
    nc_mb *cur;
};

struct nc_ctx {
    char pad0[0x234];
    int mbaff;
    int pad238;
    nc_slice s;
};

void nc_nbr_abc(nc_ctx *c, int x, int y, int part, int *oma, int *oba, int *osa, int *omb, int *obb, int *osb,
                int *omc, int *obc, int *osc) __asm__("FUN_081e3be0");
void nc_nbr_abc(nc_ctx *c, int x, int y, int part, int *oma, int *oba, int *osa, int *omb, int *obb, int *osb,
                int *omc, int *obc, int *osc)
{
    int w;
    int ba, sa, bb, sb, bc, sc;
    int ma, mb, mc;
    bc = 0;
    bb = 0;
    ba = 0;
    sc = 0;
    sb = 0;
    sa = 0;
    int ym = 0;
    int ci = c->s.idx;
#define m (&c->s.mbs[ci])
    unsigned a = m->tbl->x[x];
    int b = m->tbl->y[x];
    short type = c->s.cur->type;
    if (type == 35 || type == 36 || type == 86) {
        a += m->sub[x]->x[y];
        b += m->sub[x]->y[y];
    }
    if (!(c->s.flags[ci].flags & 8) && c->s.cur->type != 64) {
        if (type == 86) {
            w = 16;
            if (part != 4)
                w = m->sub[x]->w;
        } else if (c->s.cur->type == 35 || c->s.cur->type == 36)
            w = m->sub[x]->w;
        else
            w = m->tbl->w;
    } else
        w = 16;

    if (a == 0) {
        ma = c->s.mbs[c->s.idx].left;
        ym = b;
        if (c->mbaff && ma >= 0) {
            int i = c->s.idx;
            char fa = c->s.mbs[i].field;
            char fb = c->s.mbs[ma].field;
            if (fa == fb)
                ma += i & 1;
            else if (fa) {
                ym = b * 2 + (i & 1);
                if (b > 7) {
                    ym -= 16;
                    ma++;
                }
            } else
                ym = (b >> 1) + ((i & 1) << 3);
        }
        if (ma >= 0) {
#define n (&c->s.mbs[ma])
            ba = n->tbl->blk[(ym >> 2) & 3][3];
            if (n->tbl->t == 4 || n->type == -2 || n->type == 64)
                sa = c->s.mbs[ma].sub[ba]->blk[((ym & 4) >> 1) | 1];
        }
#undef n
    } else {
        ma = c->s.idx;
        ba = c->s.mbs[ma].tbl->blk[b >> 2][(a - 4) >> 2];
        if (c->s.cur->tbl->t == 4 || c->s.cur->type == 64 || c->s.cur->type == -2)
            sa = c->s.mbs[ma].sub[ba]->blk[(((a - 4) >> 2) & 1) | ((b & 4) >> 1)];
    }

    if (b == 0) {
        int i = c->s.idx;
        nc_mb *q = &c->s.mbs[i];
        mb = q->top;
        ym = 12;
        if (c->mbaff) {
            if (q->field) {
                if (i & 1)
                    mb++;
                else if (mb >= 0 && !c->s.mbs[mb].field)
                    mb++;
            } else if (i & 1)
                mb = i - 1;
            else
                mb++;
        }
        if (mb >= 0) {
            nc_mb *n = &c->s.mbs[mb];
            bb = n->tbl->blk[3][a >> 2];
            if (n->type == -2 || n->type == 64 || n->tbl->t == 4)
                sb = n->sub[bb]->blk[((a >> 2) & 1) | 2];
        }
    } else {
        mb = c->s.idx;
        nc_mb *n = &c->s.mbs[mb];
        bb = n->tbl->blk[(b - 4) >> 2][a >> 2];
        if (c->s.cur->type == -2 || c->s.cur->type == 64 || c->s.cur->tbl->t == 4)
            sb = n->sub[bb]->blk[((a >> 2) & 1) | (((b - 4) & 4) >> 1)];
    }

    int xn = a + w;
    __asm__ ("" : "+r" (xn));
    __asm__ ("" : "+r" (xn));
    int yn = b - 1;
    if (yn <= 0) {
        if (xn < 16) {
            if (c->mbaff) {
                int d = c->s.cur->db;
                if (d == -1)
                    mc = c->s.idx - 1;
                else
                    mc = c->s.cur->top + d;
                ym = yn * c->s.cur->mb & 15;
            } else {
                mc = c->s.cur->top;
                ym = yn & 15;
            }
        } else if (c->mbaff) {
            int d = c->s.cur->dc;
            if (d == -1)
                mc = -1;
            else
                mc = c->s.cur->topr + d;
            xn &= 15;
            ym = yn * c->s.cur->mc & 15;
        } else {
            xn &= 15;
            mc = c->s.cur->topr;
            ym = yn & 15;
        }
    } else {
        mc = -1;
        if (xn < 16) {
            mc = c->s.idx;
            ym = yn;
        }
    }
    if (mc >= 0) {
#define n (&c->s.mbs[mc])
        bc = n->tbl->blk[(ym >> 2) & 3][(xn >> 2) & 3];
        if (n->type == -2 || n->type == 64 || n->tbl->t == 4) {
            int k = (xn & ~3) != n->tbl->x[bc];
            if ((ym & ~3) != n->tbl->y[bc])
                k |= 2;
            sc = n->sub[bc]->blk[k];
        }
        if (mc == c->s.idx && x < bc)
            mc = -1;
        if (mc >= 0)
            goto out;
    }
#undef n

    xn = a - 1;
    yn = b - 1;
    if (xn < 0) {
        if (yn < 0) {
            if (c->mbaff) {
                if (c->s.cur->field) {
                    if (c->s.idx & 1) {
                        mc = c->s.cur->topl + 1;
                        ym = yn & 15;
                    } else {
                        int l = c->s.cur->topl;
                        __asm__ ("" : "+r" (l));
                        __asm__ ("" : "+r" (l));
                        if (l >= 0 && c->s.mbs[l].field) {
                            mc = l;
                            ym = yn & 15;
                        } else {
                            mc = c->s.cur->topl + 1;
                            ym = (yn & 7) * 2;
                        }
                    }
                } else if (c->s.idx & 1) {
                    int l = c->s.cur->left;
                    if (l >= 0 && c->s.mbs[l].field) {
                        mc = l + 1;
                        ym = (yn + 16) >> 1;
                    } else {
                        mc = c->s.cur->left;
                        ym = yn & 15;
                    }
                } else {
                    mc = c->s.cur->topl + 1;
                    ym = yn & 15;
                }
                xn &= 15;
            } else {
                xn &= 15;
                mc = c->s.cur->topl;
                __asm__ ("" : "+r" (mc));
                ym = yn & 15;
            }
        } else if (c->mbaff) {
            int l = c->s.cur->left;
            __asm__ ("" : "+r" (l));
            if (l >= 0) {
                mc = l;
                if (c->s.cur->field) {
                    if (c->s.idx & 1) {
                        mc = l + 1;
                        ym = yn;
                        if (!c->s.mbs[l].field) {
                            if (yn < 8) {
                                mc = l;
                                ym = yn * 2 + 1;
                            } else {
                                mc = l + 1;
                                ym = yn * 2 - 15;
                            }
                        }
                    } else {
                        ym = yn;
                        if (!c->s.mbs[l].field) {
                            ym = yn * 2;
                            if (yn > 7) {
                                mc = l + 1;
                                ym = yn * 2 - 16;
                            }
                        }
                    }
                } else if (c->s.idx & 1) {
                    mc = l + 1;
                    ym = yn;
                    if (c->s.mbs[l].field)
                        ym = (yn + 16) >> 1;
                } else {
                    ym = yn;
                    if (c->s.mbs[l].field) {
                        mc = l + 1;
                        ym = yn >> 1;
                    }
                }
            }
            xn &= 15;
        } else {
            mc = c->s.cur->left;
            xn &= 15;
            ym = yn;
        }
    } else if (yn < 0) {
        if (c->mbaff) {
            int d = c->s.cur->db;
            if (d == -1)
                mc = c->s.idx - 1;
            else
                mc = c->s.cur->top + d;
            ym = yn * c->s.cur->mb & 15;
        } else {
            mc = c->s.cur->top;
            ym = yn & 15;
        }
    } else {
        mc = c->s.idx;
        ym = yn;
    }
    if (mc >= 0) {
#define n (&c->s.mbs[mc])
        bc = n->tbl->blk[(ym >> 2) & 3][(xn >> 2) & 3];
        sc = 0;
        if (__builtin_expect(n->type == -2 || n->type == 64 || n->tbl->t == 4, 0)) {
            int k = (xn & ~3) != n->tbl->x[bc];
            if ((ym & ~3) != n->tbl->y[bc])
                k |= 2;
            sc = n->sub[bc]->blk[k];
        }
    }
#undef n
out:
    *oma = ma;
    *oba = ba;
    *osa = sa;
    *omb = mb;
    *obb = bb;
    *osb = sb;
    *omc = mc;
    *obc = bc;
    *osc = sc;
}
