/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __sdivsi3_i4=0x08045000 */
struct fy_mb {
    char pad0[44];
    short addr_a;
    short addr_b;
    short addr_c;
    short addr_d;
};

struct fy_mbi {
    char pad0[12];
    int field;
    char pad1[112 - 16];
};

struct fy_sub {
    int x0;
    void *flags;
    void *cur_flags;
    void *mbs;
    fy_mb *cur;
};

struct fy_ctx {
    char pad0[64];
    fy_sub sub;
    char pad54[0x4ef8 - 0x54];
    fy_mbi *mbs;
    char pad4efc[0x6c84 - 0x4efc];
    int mb;
};

struct fy_parser {
    char pad0[68];
    fy_ctx ctx;
};

void fy_aff_nbr(fy_parser *p, int xn, int yn, int maxw, int *mb, int *x, int *y) __asm__("FUN_081d3b40");

void fy_aff_nbr(fy_parser *p, int xn, int yn, int maxw, int *mb, int *x, int *y)
{
    int af, bf;
    int ym = 0;
    fy_ctx *c = &p->ctx;
    int a = c->sub.cur->addr_a;
    int b = c->sub.cur->addr_b;
    int cc = c->sub.cur->addr_c;
    int d = c->sub.cur->addr_d;
    int addr = 0;
    int frame = !c->mbs[c->mb].field;
    int top = (c->mb & 1) ^ 1;
    af = a >= 0 && !c->mbs[a].field;
    bf = b >= 0 && !c->mbs[b].field;
    int cf = cc >= 0 && !c->mbs[cc].field;
    int df = d >= 0 && !c->mbs[d].field;
    int m = maxw - 1;

    if (yn > m)
        addr = -1;
    else if (xn < 0) {
        if (yn < 0) {
            if (frame) {
                if (top) {
                    addr = d + 1;
                    ym = yn;
                } else {
                    addr = a;
                    if (af)
                        ym = yn;
                    else {
                        addr = a + 1;
                        ym = (yn + maxw) >> 1;
                    }
                }
            } else {
                if (top) {
                    if (df) {
                        addr = d + 1;
                        ym = 2 * yn;
                    } else {
                        addr = d;
                        ym = yn;
                    }
                } else {
                    addr = d + 1;
                    ym = yn;
                }
            }
        } else {
            if (frame) {
                if (top) {
                    if (af) {
                        addr = a;
                        ym = yn;
                    } else if ((yn & 1) == 0) {
                        addr = a;
                        ym = yn >> 1;
                    } else {
                        addr = a + 1;
                        ym = yn >> 1;
                    }
                } else {
                    if (af) {
                        addr = a + 1;
                        ym = yn;
                    } else if ((yn & 1) == 0) {
                        addr = a;
                        ym = (yn + maxw) >> 1;
                    } else {
                        addr = a + 1;
                        ym = (yn + maxw) >> 1;
                    }
                }
            } else {
                if (top) {
                    if (af) {
                        if (yn < maxw / 2) {
                            addr = a;
                            ym = 2 * yn;
                        } else {
                            addr = a + 1;
                            ym = 2 * yn - maxw;
                        }
                    } else {
                        addr = a;
                        ym = yn;
                    }
                } else {
                    if (af) {
                        if (yn < maxw / 2) {
                            addr = a;
                            ym = 2 * yn + 1;
                        } else {
                            addr = a + 1;
                            ym = 2 * yn + 1 - maxw;
                        }
                    } else {
                        addr = a + 1;
                        ym = yn;
                    }
                }
            }
        }
    } else if (xn <= m) {
        if (yn < 0) {
            if (frame) {
                if (top) {
                    addr = b + 1;
                    ym = yn;
                } else {
                    addr = c->mb - 1;
                    ym = yn;
                }
            } else {
                if (top) {
                    if (bf) {
                        addr = b + 1;
                        ym = 2 * yn;
                    } else {
                        addr = b;
                        ym = yn;
                    }
                } else {
                    addr = b + 1;
                    ym = yn;
                }
            }
        } else if (yn <= m) {
            addr = c->mb;
            ym = yn;
        }
    } else {
        if (yn < 0) {
            if (frame) {
                if (top) {
                    addr = cc + 1;
                    ym = yn;
                } else
                    addr = -1;
            } else {
                if (top) {
                    if (cf) {
                        addr = cc + 1;
                        ym = 2 * yn;
                    } else {
                        addr = cc;
                        ym = yn;
                    }
                } else {
                    addr = cc + 1;
                    ym = yn;
                }
            }
        } else
            addr = -1;
    }
    *mb = addr < 0 ? -1 : addr;
    *x = (xn + maxw) % maxw;
    *y = (ym + maxw) % maxw;
}
