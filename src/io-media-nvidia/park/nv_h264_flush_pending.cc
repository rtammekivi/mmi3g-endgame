/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_sink;

struct gd_sink_vt {
    void *f[4];
    int (*post)(gd_sink *s, int ev);
};

struct gd_sink {
    gd_sink_vt *vt;
};

struct gd_sub {
    int s0;
    int s4;
    int s8;
    int sc;
    int s10;
    int s14;
    int pend;
    int x1c;
    int pa[16][2];
    int pb[16][2];
};

struct gd_slice {
    int x0;
    gd_sink *sink;
    char pad8[0x23c - 8];
    gd_sub sub;
};

void gd_flush_pending(gd_slice *s) __asm__("FUN_081e5b40");

void gd_flush_pending(gd_slice *s)
{
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 2; j++) {
            int *a = &s->sub.pa[i][j];
            int *b = &s->sub.pb[i][j];
            if (__builtin_expect(*a, 0)) {
                s->sink->vt->post(s->sink, 0);
                *a = 0;
            }
            if (*b) {
                s->sink->vt->post(s->sink, 1);
                *b = 0;
            }
        }
    }
    gd_sub *c = &s->sub;
    if (c->pend) {
        s->sink->vt->post(s->sink, 2);
        c->pend = 0;
    }
}
