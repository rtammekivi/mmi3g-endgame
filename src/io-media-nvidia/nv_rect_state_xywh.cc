/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_point {
    short x;
    short y;
};

struct nv_rect {
    nv_point p0;
    nv_point p1;
    void set(int x0, int y0, int x1, int y1) { p0.x = x0; p0.y = y0; p1.x = x1; p1.y = y1; }
};

struct nv_rect_state {
    int mode;
    nv_rect a;
    nv_rect b;
    unsigned int count;
    int active;
    void set_a(int x, int y, int w, int h);
    void set_b(int x, int y, int w, int h);
};

void nv_rect_state::set_a(int x, int y, int w, int h)
{
    active = 1;
    count = 0;
    a.set(x, y, x + w, y + h);
}

extern "C" void FUN_080a0ba0(void)
    __attribute__((alias("_ZN13nv_rect_state5set_aEiiii")));

void nv_rect_state::set_b(int x, int y, int w, int h)
{
    active = 1;
    count = 0;
    b.set(x, y, x + w, y + h);
}

extern "C" void FUN_080a0be0(void)
    __attribute__((alias("_ZN13nv_rect_state5set_bEiiii")));
