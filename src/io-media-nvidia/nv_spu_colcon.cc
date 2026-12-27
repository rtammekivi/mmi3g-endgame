/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gk_ent {
    char pad0[20];
    unsigned short x0;
    unsigned short y0;
    unsigned short x1;
    char pad26[108 - 26];
    unsigned char data[1];
};

struct gk_r;

typedef void (*gk_col_fn)(gk_r *r, gk_ent *e, unsigned c0, unsigned c1, unsigned c2, unsigned c3, unsigned a0,
                          unsigned a1, unsigned a2, unsigned a3);
typedef void (*gk_blit_fn)(gk_r *r, gk_ent *e, void *pal, int a, int b, int x, int y, int w, int h);

struct gk_rsub {
    char pad0[44];
    int mode;
};

struct gk_r {
    char pad0[124];
    gk_rsub sub;
    char pad172[0x344c0 - 172];
    unsigned pal[15];
    gk_col_fn col;
    gk_blit_fn blit;
};

int gk_colcon(gk_r *r, gk_ent *e) __asm__("FUN_081f0ca0");
int gk_colcon(gk_r *r, gk_ent *e)
{
    unsigned yend;
    unsigned n;
    unsigned off = 0;
    for (;;) {
        if (e->data[off] == 15 && e->data[off + 1] == 0xff && e->data[off + 2] == 0xff && e->data[off + 3] == 0xff)
            return 0;
        unsigned char *p = &e->data[off];
        unsigned y = ((p[0] & 3) << 8) | p[1];
        n = p[2] >> 4;
        yend = (((char)p[2] & 3) << 8) | p[3];
        off += 4;
        if (y <= 1 || yend > 574)
            return 1;
        int k = 0;
        unsigned prev;
        unsigned x;
        for (unsigned char i = 0; i < n; i++) {
            if (k != 0) {
                x = ((e->data[off] & 3) << 8) | e->data[off + 1];
                if (r->sub.mode & 0x200)
                    r->blit(r, e, r->pal, prev - e->x0, y - e->y0, prev - e->x0, y - e->y0, x - prev + 1, yend - y + 1);
                else
                    r->blit(r, e, r->pal, prev - e->x0, y - e->y0, prev, y, x - prev + 1, yend - y + 1);
                prev = x;
            } else {
                prev = (e->data[off] & 3) << 8;
                prev |= e->data[off + 1];
                k = 1;
            }
            r->col(r, e, e->data[off + 3] & 15, e->data[off + 5] & 15, e->data[off + 3] >> 4, e->data[off + 5] >> 4,
                   e->data[off + 2] & 15, e->data[off + 4] & 15, e->data[off + 2] >> 4, e->data[off + 4] >> 4);
            off += 6;
        }
        if (k) {
            x = (unsigned short)(e->x1 + 1);
            if (r->sub.mode & 0x200)
                r->blit(r, e, r->pal, prev - e->x0, y - e->y0, prev - e->x0, y - e->y0, x - prev + 1, yend - y + 1);
            else
                r->blit(r, e, r->pal, prev - e->x0, y - e->y0, prev, y, x - prev + 1, yend - y + 1);
        }
    }
}
