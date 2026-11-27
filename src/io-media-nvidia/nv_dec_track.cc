/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gj_Trk {
    char pad[2];
    unsigned char a;
    unsigned char b;
    char pad2[8];
};

struct gj_Dec {
    char pad[88];
    unsigned short count;
    char pad2[6];
    gj_Trk e[1];
};

struct gj_Cur {
    int x;
    int a;
};

int gj_track_info(gj_Dec *p, unsigned n, unsigned *a, unsigned *b) __asm__("FUN_08202780");
int gj_track_info(gj_Dec *p, unsigned n, unsigned *a, unsigned *b)
{
    if (n == 0 || n > p->count)
        return 0x8000002f;
    if (a)
        *a = p->e[n - 1].a;
    if (b)
        *b = p->e[n - 1].b;
    return 0;
}

int gj_track_find(gj_Dec *p, unsigned b, unsigned *out) __asm__("FUN_082027e0");
int gj_track_find(gj_Dec *p, unsigned b, unsigned *out)
{
    for (unsigned i = 0; i < p->count; i++) {
        gj_Cur *c = (gj_Cur *)((char *)p + 0x152fc);
        if (p->e[i].a == (unsigned)c->a && p->e[i].b == b) {
            *out = i + 1;
            return 0;
        }
    }
    return 0x8000002f;
}
