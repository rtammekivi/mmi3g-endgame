/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct gp_hdr {
    int v[12];
};

struct gp_r {
    char pad0[8];
    const unsigned char *data;
    unsigned short len;
    char pad14[0x2c - 14];
    gp_hdr hdr;
    gp_hdr cur;
    int hdr_new;
    int hdr_set;
    char pad94[0xa8 - 0x94];
    int enabled;
    int state;
    char padb0[2];
    unsigned short pos;
    unsigned short have;
    char padb6[0xbc - 0xb6];
    unsigned char *buf;
    char padc0[0x34408 - 0xc0];
    unsigned short need;
    char pad3440a[0x34480 - 0x3440a];
    int wait;
};

int gp_skip(gp_r *r) __asm__("FUN_081f1040");
int gp_pes_header(gp_r *r, int pts) __asm__("FUN_081f00e0");
int gp_size(gp_r *r) __asm__("FUN_081f1060");
int gp_decode(gp_r *r) __asm__("FUN_081f05c0");

int gp_feed(gp_r *r, const unsigned char *data, unsigned short len, int pts) __asm__("FUN_081efaa0");
int gp_feed(gp_r *r, const unsigned char *data, unsigned short len, int pts)
{
    if (!r)
        return 0x10000;
    if (r->state == 3) {
        if (!data) {
            if (gp_decode(r) == 2)
                return 2;
            r->wait = 0;
            return 0;
        }
        r->state = 0;
    }
    r->data = data;
    r->len = len;
    if (len) {
        if (data) {
            if (!r->enabled)
                return 0;
            r->pos = 0;
            gp_skip(r);
            gp_pes_header(r, pts);
            if (r->state == 0) {
                r->wait = 1;
                if (r->hdr_new) {
                    r->cur = r->hdr;
                    r->hdr_new = 0;
                    r->hdr_set = 1;
                }
                gp_size(r);
            }
            if (r->state == 1) {
                unsigned short n = r->len - r->pos;
                if (r->have + n > r->need)
                    n = r->need - r->have;
                memcpy(r->buf + r->have, r->data + r->pos, n);
                r->have += n;
                if (r->have >= r->need)
                    r->state = 2;
            }
            if (r->state == 2) {
                if (gp_decode(r) == 2)
                    return 2;
                r->wait = 0;
            }
            if ((unsigned)(r->state - 4) <= 1)
                r->wait = 0;
        }
    }
    return 0;
}
