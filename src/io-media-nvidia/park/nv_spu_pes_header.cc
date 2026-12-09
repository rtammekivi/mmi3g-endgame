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
    int state;
    short x52;
    unsigned short pos;
    int x56;
    int pts;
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
    char pad0[8];
    unsigned char *data;
    char pad12[36 - 12];
    int stop;
    int x40;
    unsigned char pal[48];
    char pad92[124 - 92];
    ge_rsub sub;
    void *buf;
    char padc0[0xc4 - 0xc0];
    void *bufs[8];
    char pade4[0x2dba8 - 0xe4];
    unsigned char hide;
    char pad2dba9[0x343fc - 0x2dba9];
    ge_slots slots;
    char pad34468[0x3447c - 0x34468];
    ge_cur cur;
    int pts;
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
void ge_render_area(void *r, int a, struct ge_rect *rect) __asm__("FUN_0825a2e0");
void ge_descramble(int k, unsigned char *b, int key, int x) __asm__("FUN_0824bac0");

static inline unsigned char ge_byte(ge_render *r)
{
    return r->data[r->sub.pos++];
}

int ge_pes_header(ge_render *r, unsigned pts) __asm__("FUN_081f00e0");
int ge_pes_header(ge_render *r, unsigned pts)
{
    unsigned code;

    code |= ge_byte(r) << 8;
    code |= ge_byte(r);
    code = ge_byte(r) << 16;
    register __typeof__(0) k_0 __asm__("r4") = 0;
    if (code != 1)
        return 1;
    r->sub.pos += 3;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    switch ((ge_byte(r) >> 4) & 3) {
    case 0:
        break;
    case 1:
        r->x40 = k_0;
        ge_descramble(3, r->data, (unsigned char)r->x40, k_0);
        break;
    case 2:
        break;
    case 3:
        break;
    case 17:
        break;
    }
    unsigned char len = ge_byte(r);
    char flags = ge_byte(r);
    register __typeof__(5) k_5 __asm__("r5") = 5;
    switch (flags & 0xc0) {
    case 0x80: {
        if ((ge_byte(r) & 0xf1) != 0x21)
            return 1;
        r->sub.pos++;
        if ((ge_byte(r) & 1) == 0)
            return 1;
        r->sub.pos++;
        if ((ge_byte(r) & 1) == 0)
            return 1;
        ge_rsub *s = &r->sub;
        s->pts = pts / 90;
        len -= k_5;
        r->pts = pts / 90;
        if (s->state == 4)
            s->state = 0;
        break;
    }
    case 0xc0:
        return 1;
    }
    r->sub.pos += len + 1;
    { int z_; __asm__ volatile ("" : "=z" (z_)); }
    return 0;
}
