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
void ge_render_area(void *r, int a, int *rect) __asm__("FUN_0825a2e0");

int ge_free_slots(ge_render *r, int *n) __asm__("FUN_081efe60");
int ge_free_slots(ge_render *r, int *n)
{
    if (!r)
        return 1;
    for (int i = 0; i < r->slots.n; i++)
        if (!r->slots.used[i])
            (*n)++;
    if (r->hide)
        *n = 0;
    return 0;
}

int ge_render_close(ge_render *r) __asm__("FUN_081efec0");
int ge_render_close(ge_render *r)
{
    if (!r)
        return 0x10000;
    ge_free(r->buf);
    for (int i = 0; i < 8; i++)
        ge_free(r->bufs[i]);
    ge_render_fini(r);
    ge_free(r);
    return 0;
}

int ge_render_enable(ge_render *r, int e) __asm__("FUN_081eff20");
int ge_render_enable(ge_render *r, int e)
{
    if (!r)
        return 0x10000;
    ge_rsub *s = &r->sub;
    s->enable = e;
    return 0;
}

int ge_render_get44(ge_render *r) __asm__("FUN_081eff40");
int ge_render_get44(ge_render *r)
{
    ge_rsub *s = &r->sub;
    return s->x44;
}
