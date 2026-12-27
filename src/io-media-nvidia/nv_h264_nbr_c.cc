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

void nc_nbr_c(nc_ctx *c, int x, int y, int part, int *omc, int *obc, int *osc) __asm__("FUN_081e4900");
void nc_nbr_c(nc_ctx *c, int x, int y, int part, int *omc, int *obc, int *osc)
{
    int w;
    int b;
    int bc, sc, mc;
    bc = 0;
    sc = 0;
    int ym = 0;
    nc_slice *s = &c->s;
    nc_mb *cur = s->cur;
    unsigned a = cur->tbl->x[x];
    b = cur->tbl->y[x];
    if (cur->type == 35 || cur->type == 36 || cur->type == 86) {
        a += cur->sub[x]->x[y];
        b += cur->sub[x]->y[y];
    }
    if (!(c->s.flags[c->s.idx].flags & 8) && c->s.cur->type != 64) {
        if (cur->type == 86) {
            w = 16;
            if (part != 4)
                w = c->s.mbs[c->s.idx].sub[x]->w;
        } else if (cur->type == 35 || cur->type == 36)
            w = cur->sub[x]->w;
        else
            w = cur->tbl->w;
    } else
        w = 16;

    int xn = a + w;
    int xm;
    int yn = b - 1;
    if (yn > 0) {
        mc = -1;
        if (xn < 16) {
            mc = c->s.idx;
            xm = xn;
            ym = yn;
        }
    } else {
        if (xn < 16) {
            if (c->mbaff) {
                int d = c->s.cur->db;
                if (d == -1)
                    mc = c->s.idx - 1;
                else
                    mc = c->s.cur->top + d;
                xm = xn;
                ym = yn * c->s.cur->mb & 15;
            } else {
                mc = c->s.cur->top;
                xm = xn;
                ym = yn & 15;
            }
        } else if (c->mbaff) {
            int d = c->s.cur->dc;
            if (d == -1)
                mc = -1;
            else
                mc = c->s.cur->topr + d;
            xm = xn & 15;
            ym = yn * c->s.cur->mc & 15;
        } else {
            mc = c->s.cur->topr;
            xm = xn & 15;
            ym = yn & 15;
        }
    }

    if (mc >= 0) {
        bc = c->s.mbs[mc].tbl->blk[(ym >> 2) & 3][(xm >> 2) & 3];
        if (c->s.mbs[mc].type == -2 || c->s.mbs[mc].type == 64 || c->s.mbs[mc].tbl->t == 4) {
            int k = (xm & ~3) != c->s.mbs[mc].tbl->x[bc];
            if ((ym & ~3) != c->s.mbs[mc].tbl->y[bc])
                k |= 2;
            sc = c->s.mbs[mc].sub[bc]->blk[k];
        }
        if (mc == c->s.idx && x < bc)
            mc = -1;
    }
    if (mc < 0) {
        xn = a - 1;
        yn = b - 1;
        if (xn >= 0) {
            if (yn >= 0) {
                mc = c->s.idx;
                xm = xn;
                ym = yn;
            } else if (c->mbaff) {
                int d = c->s.cur->db;
                if (d == -1)
                    mc = c->s.idx - 1;
                else
                    mc = c->s.cur->top + d;
                ym = yn * c->s.cur->mb & 15;
                xm = xn;
            } else {
                mc = c->s.cur->top;
                xm = xn;
                ym = yn & 15;
            }
        } else if (yn >= 0) {
            if (c->mbaff) {
                int l = c->s.cur->left;
                if (l >= 0) {
                    if (c->s.cur->field) {
                        if (c->s.idx & 1) {
                            if (!c->s.mbs[l].field) {
                                if (yn < 8) {
                                    mc = l;
                                    ym = yn * 2 + 1;
                                } else {
                                    mc = l + 1;
                                    ym = yn * 2 - 15;
                                }
                            } else {
                                mc = l + 1;
                                ym = yn;
                            }
                        } else {
                            if (!c->s.mbs[l].field) {
                                if (yn < 8) {
                                    mc = l;
                                    ym = yn * 2;
                                } else {
                                    mc = l + 1;
                                    ym = yn * 2 - 16;
                                }
                            } else {
                                mc = l;
                                ym = yn;
                            }
                        }
                    } else {
                        if (c->s.idx & 1) {
                            mc = l + 1;
                            if (c->s.mbs[l].field)
                                ym = (yn + 16) >> 1;
                            else
                                ym = yn;
                        } else {
                            if (c->s.mbs[l].field) {
                                mc = l + 1;
                                ym = yn >> 1;
                            } else {
                                mc = l;
                                ym = yn;
                            }
                        }
                    }
                }
                xm = xn & 15;
            } else {
                mc = c->s.cur->left;
                xm = xn & 15;
                ym = yn;
            }
        } else if (c->mbaff) {
            if (c->s.cur->field) {
                if (c->s.idx & 1) {
                    mc = c->s.cur->topl + 1;
                    ym = yn & 15;
                } else {
                    int l = c->s.cur->topl;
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
            xm = xn & 15;
        } else {
            mc = c->s.cur->topl;
            xm = xn & 15;
            ym = yn & 15;
        }
        if (mc >= 0) {
            bc = c->s.mbs[mc].tbl->blk[(ym >> 2) & 3][(xm >> 2) & 3];
            sc = 0;
            if (c->s.mbs[mc].type == -2 || c->s.mbs[mc].type == 64 || c->s.mbs[mc].tbl->t == 4) {
                int k = (xm & ~3) != c->s.mbs[mc].tbl->x[bc];
                if ((ym & ~3) != c->s.mbs[mc].tbl->y[bc])
                    k |= 2;
                sc = c->s.mbs[mc].sub[bc]->blk[k];
            }
        }
    }
    *omc = mc;
    *obc = bc;
    *osc = sc;
}
