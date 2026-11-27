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
    nv_rect_state();
};

nv_rect_state::nv_rect_state() : mode(1), count(0), active(0)
{
    a.clear();
    b.clear();
}
extern "C" void FUN_080a0aa0(void)
    __attribute__((alias("_ZN13nv_rect_stateC1Ev")));

void nv_rect_state_dtor2(nv_rect_state *s) __asm__("FUN_080a0ae0");
void nv_rect_state_dtor2(nv_rect_state *s)
{
}
