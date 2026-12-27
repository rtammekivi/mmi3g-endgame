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

struct ge_render {
    char pad0[8];
    unsigned char *data;
    char pad12[36 - 12];
    int stop;
    int x40;
    char pad44[124 - 44];
    ge_rsub sub;
    char padc0[0x3448c - 0xbc];
    int pts;
};

void ge_descramble(int k, unsigned char *b, int key) __asm__("FUN_0824bac0");

static inline unsigned char ge_byte(ge_render *r)
{
    return r->data[r->sub.pos++];
}

int ge_pes_header(ge_render *r, unsigned pts) __asm__("FUN_081f00e0");
int ge_pes_header(ge_render *r, unsigned pts)
{
    unsigned code;

    code = ge_byte(r) << 16;
    code |= ge_byte(r) << 8;
    code |= ge_byte(r);
    if (code != 1)
        return 1;
    ge_byte(r);
    ge_byte(r);
    ge_byte(r);
    switch ((ge_byte(r) >> 4) & 3) {
    case 0:
        break;
    case 1:
        ge_descramble(3, r->data, (unsigned char)r->x40);
        r->x40 = 0;
        break;
    case 2:
        break;
    case 3:
        break;
    case 17:
        break;
    }
    unsigned char f = ge_byte(r) & 0xc0;
    unsigned char len = ge_byte(r);
    if (f == 0x80) {
        if ((ge_byte(r) & 0xf1) != 0x21)
            return 1;
        r->sub.pos++;
        if ((ge_byte(r) & 1) == 0)
            return 1;
        r->sub.pos++;
        if ((ge_byte(r) & 1) == 0)
            return 1;
        len -= 5;
        ge_rsub *s = &r->sub;
        s->pts = pts / 90;
        r->pts = pts / 90;
        if (s->state == 4)
            s->state = 0;
    } else if (f == 0xc0)
        return 1;
    r->sub.pos += len + 1;
    return 0;
}
