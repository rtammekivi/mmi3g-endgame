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

int ge_render_palette(ge_render *r, unsigned char *p) __asm__("FUN_081eff60");
int ge_render_palette(ge_render *r, unsigned char *p)
{
    unsigned char *p0 = p, *p1 = p + 1, *p2 = p + 2;
    int k = 0;
    for (int i = 0; i < 16; i++) {
        r->pal[k] = p0[k];
        r->pal[k + 1] = p1[k];
        r->pal[k + 2] = p2[k];
        k += 3;
    }
    ge_rsub *s = &r->sub;
    s->pal_dirty = 1;
    return 0;
}
