/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_ref {
    int a;
    int b;
};

struct gd_reflists {
    int x0;
    int x4;
    gd_ref ref[2][33];
};

struct gd_mbinfo {
    unsigned short flags;
    char pad[8];
};

struct gd_cur {
    int x0;
    short type;
};

struct gd_sub {
    int s0;
    int idx;
    gd_mbinfo *info;
    int sc;
    int s10;
    gd_cur *cur;
};

struct gd_slice {
    char pad0[0x23c];
    gd_sub sub;
};

int *gd_reflist(gd_reflists *l, int list) __asm__("FUN_081e5c20");
int gd_mb_avail(gd_slice *s) __asm__("FUN_081e5c40");

int gd_avail_a(gd_slice *s, int blk) __asm__("FUN_081e1ae0") __attribute__((pure));
int gd_avail_b(gd_slice *s, int blk) __asm__("FUN_081e1ba0") __attribute__((pure));
int gd_avail_c(gd_slice *s, int blk) __asm__("FUN_081e1e20") __attribute__((pure));
int gd_avail_d(gd_slice *s, int blk) __asm__("FUN_081e1c40") __attribute__((pure));
int gd_avail_fa(gd_slice *s, int blk) __asm__("FUN_081e14a0") __attribute__((pure));
int gd_avail_fb(gd_slice *s, int blk) __asm__("FUN_081e1580") __attribute__((pure));
int gd_avail_fc(gd_slice *s, int blk) __asm__("FUN_081e1620") __attribute__((pure));
int gd_avail_ia(gd_slice *s) __asm__("FUN_081e1f80") __attribute__((pure));
int gd_avail_ib(gd_slice *s) __asm__("FUN_081e2080") __attribute__((pure));

int *gd_reflist(gd_reflists *l, int list)
{
    int *r = (int *)l->ref[0];
    if (list)
        r = (int *)l->ref[1];
    return r;
}

int gd_mb_avail(gd_slice *s)
{
    gd_sub *c = &s->sub;
    int r = 0;
    if (c->cur->type == 0) {
        if (c->info[c->idx].flags & 16) {
            if (gd_avail_a(s, 0))
                r = 16;
            if (gd_avail_a(s, 4))
                r |= 8;
            if (gd_avail_b(s, 0) && gd_avail_b(s, 1))
                r |= 4;
            if (gd_avail_c(s, 1))
                r |= 2;
            if (gd_avail_d(s, 0))
                r |= 1;
        } else {
            if (gd_avail_fa(s, 0) && gd_avail_fa(s, 2))
                r = 16;
            if (gd_avail_fa(s, 8) && gd_avail_fa(s, 10))
                r |= 8;
            if (gd_avail_fb(s, 0) && gd_avail_fb(s, 1) && gd_avail_fb(s, 4) && gd_avail_fb(s, 5))
                r |= 4;
            if (gd_avail_fc(s, 5))
                r |= 2;
        }
    } else if ((unsigned short)(c->cur->type - 1) <= 23) {
        if (gd_avail_ia(s))
            r = 24;
        if (gd_avail_ib(s))
            r |= 4;
    }
    return r;
}
