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

void nv_rect_state_dtor(struct nv_rect_state *s) __asm__("FUN_080a0b00");
void nv_rect_state_set_mode(struct nv_rect_state *s, int mode) __asm__("FUN_080a0b20");
int nv_rect_state_mode(const struct nv_rect_state *s) __asm__("FUN_080a0b40");
void nv_rect_state_set_a(struct nv_rect_state *s, const struct nv_rect *r) __asm__("FUN_080a0b60");
void nv_rect_state_set_b(struct nv_rect_state *s, const struct nv_rect *r) __asm__("FUN_080a0b80");

void nv_rect_state_dtor(struct nv_rect_state *s)
{
}

void nv_rect_state_set_mode(struct nv_rect_state *s, int mode)
{
    s->mode = mode;
    s->count = 0;
}

int nv_rect_state_mode(const struct nv_rect_state *s)
{
    return s->mode;
}

void nv_rect_state_set_a(struct nv_rect_state *s, const struct nv_rect *r)
{
    s->active = 1;
    s->count = 0;
    s->a = *r;
}

void nv_rect_state_set_b(struct nv_rect_state *s, const struct nv_rect *r)
{
    s->active = 1;
    s->count = 0;
    s->b = *r;
}
