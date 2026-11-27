/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_point {
    short x;
    short y;
};

struct nv_rect {
    struct nv_point p0;
    struct nv_point p1;
};

struct nv_rect_state {
    int mode;
    struct nv_rect a;
    struct nv_rect b;
    unsigned int count;
    int active;
};

struct nv_rect *nv_rect_state_a(struct nv_rect_state *s) __asm__("FUN_080a0c20");
struct nv_rect *nv_rect_state_b(struct nv_rect_state *s) __asm__("FUN_080a0c40");
void nv_rect_state_set_active(struct nv_rect_state *s, int active) __asm__("FUN_080a0c60");
int nv_rect_state_tick(struct nv_rect_state *s) __asm__("FUN_080a0c80");

struct nv_rect *nv_rect_state_a(struct nv_rect_state *s)
{
    return &s->a;
}

struct nv_rect *nv_rect_state_b(struct nv_rect_state *s)
{
    return &s->b;
}

void nv_rect_state_set_active(struct nv_rect_state *s, int active)
{
    s->active = active;
    s->count = 0;
}

int nv_rect_state_tick(struct nv_rect_state *s)
{
    int active = s->active;
    if (active) {
        if (++s->count > 4) {
            s->active = 0;
            return 0;
        }
    }
    return active;
}
