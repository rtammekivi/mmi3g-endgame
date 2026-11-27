/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdlPv=0x08045420 */
extern void *gg_vt_iface[] __asm__("d_082b2d90");

struct gg_hmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    gg_hmsf(const gg_hmsf &o);
};

struct gg_blk132 {
    int w[33];
    gg_blk132(const gg_blk132 &o);
};

__asm__(".set _ZN7gg_hmsfC1ERKS_, FUN_08112e60");
__asm__(".set _ZN9gg_blk132C1ERKS_, FUN_081135a0");

struct gg_s24 {
    int w[6];
};

union gg_args {
    int i[33];
    unsigned short s[66];
    gg_s24 st;
};

struct gg_call {
    unsigned id;
    gg_args u;
    char *buf;
    int *out;
};

struct gg_iface {
    virtual int f0(gg_blk132, char *, int **);
    virtual int f1(int **);
    virtual int f2(int, int **);
    virtual int f3(int, int **);
    virtual int f4(int, int **);
    virtual int f5(int, int **);
    virtual void v6();
    virtual int f7(int **);
    virtual int f8(int **);
    virtual int f9(int **);
    virtual int f10(int **);
    virtual int f11(int **);
    virtual int f12(int, int **);
    virtual int f13(int **);
    virtual int f14(int **);
    virtual int f15(int **);
    virtual int f16(int **);
    virtual int f17(int **);
    virtual int f18(int **);
    virtual int f19(int **);
    virtual int f20(int **);
    virtual int f21(int, int **);
    virtual int f22(int **);
    virtual int f23(int **);
    virtual int f24(int **);
    virtual int f25(unsigned short, int **);
    virtual int f26(int, int **);
    virtual int f27(int, int, int **);
    virtual int f28(int, int **);
    virtual int f29(int, int **);
    virtual int f30(int, int **);
    virtual int f31(int, int, int, int, int **);
    virtual int f32(int, int, int, int, int **);
    virtual int f33(int, int **);
    virtual int f34(int, int **);
    virtual int f35(unsigned short, int, int **);
    virtual int f36(unsigned short, int, int **);
    virtual int f37(int, int **);
    virtual int f38(int, int **);
    virtual int f39(int, int, int **);
    virtual int f40(int, gg_hmsf, int **);
    virtual int f41(gg_hmsf, int **);
    virtual int f42(int, int **);
    virtual int f43(int, int **);
    virtual int f44(int, int **);
    virtual int f45(unsigned short, int **);
    virtual int f46(const gg_s24 &, int **);
    virtual int f47(int, int, int, int **);
    virtual int f48(int, gg_hmsf, gg_hmsf, int **);
    virtual int f49(int **);
    virtual int f50(int, int **);
    virtual int f51(int, int, int **);
    virtual int f52(int, gg_hmsf, int **);
    virtual int f53(gg_hmsf, int **);
    virtual int f54(int, int **);
    virtual int f55(int **);
    virtual int f56(int **);
    virtual int f57(int **);
    virtual int f58(int **);
    virtual int f59(int **);
    virtual int f60(int **);
    virtual int f61(int **);
    virtual int f62(unsigned short, int **);
    virtual int f63(int, int **);
    virtual int f64(int, int, int **);
    virtual int f65(int, gg_hmsf, int **);
    virtual void v66();
    virtual void v67();
    virtual int call(gg_call *m) __asm__("FUN_081f75e0");
};

int gg_iface::call(gg_call *m)
{
    switch (m->id) {
    case 0:
        return f0(*(gg_blk132 *)&m->u, m->buf, &m->out);
    case 1:
        return f1(&m->out);
    case 2:
        return f2(m->u.i[0], &m->out);
    case 3:
        return f3(m->u.i[0], &m->out);
    case 4:
        return f4(m->u.i[0], &m->out);
    case 5:
        return f5(m->u.i[0], &m->out);
    case 7:
        return f7(&m->out);
    case 8:
        return f8(&m->out);
    case 9:
        return f9(&m->out);
    case 10:
        return f10(&m->out);
    case 11:
        return f11(&m->out);
    case 12:
        return f12(m->u.i[0], &m->out);
    case 13:
        return f13(&m->out);
    case 14:
        return f14(&m->out);
    case 15:
        return f15(&m->out);
    case 16:
        return f16(&m->out);
    case 17:
        return f17(&m->out);
    case 18:
        return f18(&m->out);
    case 19:
        return f19(&m->out);
    case 20:
        return f20(&m->out);
    case 21:
        return f21(m->u.i[0], &m->out);
    case 22:
        return f22(&m->out);
    case 23:
        return f23(&m->out);
    case 24:
        return f24(&m->out);
    case 25:
        return f25(m->u.s[0], &m->out);
    case 26:
        return f26(m->u.i[0], &m->out);
    case 27:
        return f27(m->u.i[0], m->u.i[1], &m->out);
    case 28:
        return f28(m->u.i[0], &m->out);
    case 29:
        return f29(m->u.i[0], &m->out);
    case 30:
        return f30(m->u.i[0], &m->out);
    case 31:
        return f31(m->u.i[0], m->u.i[1], m->u.i[2], m->u.i[3], &m->out);
    case 32:
        return f32(m->u.i[0], m->u.i[1], m->u.i[2], m->u.i[3], &m->out);
    case 33:
        return f33(m->u.i[0], &m->out);
    case 34:
        return f34(m->u.i[0], &m->out);
    case 35:
        return f35(m->u.s[0], m->u.i[1], &m->out);
    case 36:
        return f36(m->u.s[0], m->u.i[1], &m->out);
    case 37:
        return f37(m->u.i[0], &m->out);
    case 38:
        return f38(m->u.i[0], &m->out);
    case 39:
        return f39(m->u.i[0], m->u.i[1], &m->out);
    case 40:
        return f40(m->u.i[0], *(gg_hmsf *)&m->u.i[1], &m->out);
    case 41:
        return f41(*(gg_hmsf *)&m->u.i[0], &m->out);
    case 42:
        return f42(m->u.i[0], &m->out);
    case 43:
        return f43(m->u.i[0], &m->out);
    case 44:
        return f44(m->u.i[0], &m->out);
    case 45:
        return f45(m->u.s[0], &m->out);
    case 46:
        return f46(m->u.st, &m->out);
    case 47:
        return f47(m->u.i[0], m->u.i[1], m->u.i[2], &m->out);
    case 48:
        return f48(m->u.i[0], *(gg_hmsf *)&m->u.i[1], *(gg_hmsf *)&m->u.i[2], &m->out);
    case 49:
        return f49(&m->out);
    case 50:
        return f50(m->u.i[0], &m->out);
    case 51:
        return f51(m->u.i[0], m->u.i[1], &m->out);
    case 52:
        return f52(m->u.i[0], *(gg_hmsf *)&m->u.i[1], &m->out);
    case 53:
        return f53(*(gg_hmsf *)&m->u.i[0], &m->out);
    case 54:
        return f54(m->u.i[0], &m->out);
    case 55:
        return f55(&m->out);
    case 56:
        return f56(&m->out);
    case 57:
        return f57(&m->out);
    case 58:
        return f58(&m->out);
    case 59:
        return f59(&m->out);
    case 60:
        return f60(&m->out);
    case 61:
        return f61(&m->out);
    case 62:
        return f62(m->u.s[0], &m->out);
    case 63:
        return f63(m->u.i[0], &m->out);
    case 64:
        return f64(m->u.i[0], m->u.i[1], &m->out);
    case 65:
        return f65(m->u.i[0], *(gg_hmsf *)&m->u.i[1], &m->out);
    }
    return (int)0x8000000c;
}

void gg_proxy_dtor(void **p) { *p = gg_vt_iface; }
void gg_proxy_ddtor(void **p) { *p = gg_vt_iface; ::operator delete(p); }
void gg_stub_dtor(void **p) { *p = gg_vt_iface; }
void gg_stub_ddtor(void **p) { *p = gg_vt_iface; ::operator delete(p); }
