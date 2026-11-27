/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_point {
    short x;
    short y;
};

struct nv_rect {
    nv_point p0;
    nv_point p1;
    void clear() { int z = 0; p0.x = z; p0.y = z; p1.x = z; p1.y = z; }
};

struct nv_rect_state {
    int mode;
    nv_rect a;
    nv_rect b;
    unsigned int count;
    int active;
    int reset();
};

struct nv_ctx {
    char pad0[0x540];
    int x540;
};

int nv_ctx_set_540(nv_ctx *c, int v) __asm__("FUN_080a0ce0");
int nv_ctx_clear_540(nv_ctx *c) __asm__("FUN_080a0d00");

int nv_rect_state::reset()
{
    mode = 1;
    count = 0;
    active = 0;
    a.clear();
    b.clear();
    return 0;
}

extern "C" int FUN_080a0ca0(void)
    __attribute__((alias("_ZN13nv_rect_state5resetEv")));

int nv_ctx_set_540(nv_ctx *c, int v)
{
    c->x540 = v;
    return 0;
}

int nv_ctx_clear_540(nv_ctx *c)
{
    c->x540 = 0;
    return 0;
}
