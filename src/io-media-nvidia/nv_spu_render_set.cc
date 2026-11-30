/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct ge_rsub {
    int x0;
    int x4;
    int x8;
    int x12;
    int pal_dirty;
    int x20;
    int x24;
    int x28;
    int lock;
    int x36;
    int enable;
    int x44;
};

struct ge_slots {
    char pad0[56];
    int n;
    char pad60[104 - 60];
    unsigned char used[1];
};

struct ge_cur {
    char pad0[12];
    int x12;
};

struct ge_render {
    char pad0[36];
    int stop;
    char pad40[44 - 40];
    unsigned char pal[48];
    char pad92[124 - 92];
    ge_rsub sub;
    char pad172[0xbc - 172];
    void *buf;
    char padc0[0xc4 - 0xc0];
    void *bufs[8];
    char pade4[0x2dba8 - 0xe4];
    unsigned char hide;
    char pad2dba9[0x343fc - 0x2dba9];
    ge_slots slots;
    char pad34468[0x3447c - 0x34468];
    ge_cur cur;
    char pad3448c[0x34484 - 0x3448c + 16];
};

struct ge_render_tail {
    char pad0[0x34484];
    int x34484;
    char pad34488[0x344d8 - 0x34488];
    int mode;
};

void ge_free(void *p) __asm__("FUN_0816ff20");
void ge_render_fini(ge_render *r) __asm__("FUN_0825a860");
void ge_mutex_unlock(int m) __asm__("FUN_0824bba0");
int ge_render_area(void *r, int a, struct ge_rect *rect) __asm__("FUN_0825a2e0");

int ge_render_stop(ge_render *r) __asm__("FUN_081f0000");
int ge_render_stop(ge_render *r)
{
    r->stop = 1;
    return 0;
}

int ge_render_unlock(ge_render *r) __asm__("FUN_081f0020");
int ge_render_unlock(ge_render *r)
{
    if (!r)
        return 1;
    ge_rsub *s = &r->sub;
    ge_mutex_unlock(s->lock);
    return 0;
}

int ge_render_get34484(ge_render_tail *r) __asm__("FUN_081f0040");
int ge_render_get34484(ge_render_tail *r)
{
    return r->x34484;
}

struct ge_rect {
    int x, y, w, h;
};

struct ge_area {
    char pad0[16];
    ge_rect rect;
};

int ge_render_set_area(ge_area *r, int a, ge_rect *rect) __asm__("FUN_081f0060");
int ge_render_set_area(ge_area *r, int a, ge_rect *rect)
{
    r->rect = *rect;
    ge_render_area(r, a, rect);
    return 0;
}
