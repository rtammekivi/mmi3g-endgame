/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 */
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

int ge_pts_ms(ge_render_tail *r, unsigned v) __asm__("FUN_081f0fc0");
int ge_pts_ms(ge_render_tail *r, unsigned v)
{
    long long t;
    if (r->mode == 480) {
        ge_rsub *s = &((ge_render *)r)->sub;
        t = (unsigned)s->pts + (long long)v * 1024000 / 90090;
    } else {
        ge_rsub *s = &((ge_render *)r)->sub;
        t = (unsigned)s->pts + (long long)v * 64000 / 5625;
    }
    return t;
}
