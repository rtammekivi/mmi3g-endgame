/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 AoLog=0x080453f0 */
struct mm_filter {
    int pad[5];
    void *aoi;
};

struct mm_graph {
    int type;
    char *name;
    int count;
    struct mm_filter **filters;
    int pad[3];
    int mode;
    int state;
};

struct ao_trick {
    unsigned (*caps)(struct mm_filter *f);
    int (*forward)(struct mm_filter *f, int speed, int x);
    int (*backward)(struct mm_filter *f, int speed, int x);
};

extern const char str_trick[] __asm__("s_082a2238");
extern const char msg_fwd_stop[] __asm__("s_082a2440");
extern const char msg_fwd_cmd[] __asm__("s_082a2474");
extern const char msg_fwd_start[] __asm__("s_082a24b8");
extern const char msg_bwd_stop[] __asm__("s_082a24f4");
extern const char msg_bwd_start[] __asm__("s_082a252c");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
void AoLog(int level, const char *fmt, ...);
int graph_check(struct mm_graph *g) __asm__("FUN_08086180");
int graph_stop(struct mm_graph *g) __asm__("FUN_08085b80");
int graph_start(struct mm_graph *g, int a, int b) __asm__("FUN_08085d60");
int mm_trick_mode(struct mm_graph *g, unsigned *mode) __asm__("FUN_08086620");

int MmScanForward(struct mm_graph *g, int speed, int x)
{
    unsigned mode;
    int r, i;
    struct ao_trick *tp;
    unsigned c;

    r = mm_trick_mode(g, &mode);
    if (r)
        return r;
    mode |= 2;
    if (mode & 8) {
        r = graph_check(g);
        if (r)
            return r;
    }
    if (g->mode != 16) {
        r = graph_stop(g);
        if (r) {
            AoLog(3, msg_fwd_stop, r);
            return r;
        }
    }
    r = 0xfb8;
    for (i = 0; i < g->count; i++) {
        tp = AoGetInterface(g->filters[i]->aoi, str_trick, 100, 0);
        if (tp && (mode & (c = tp->caps(g->filters[i]))) == c) {
            r = tp->forward(g->filters[i], speed, x);
            if (r) {
                AoLog(3, msg_fwd_cmd, r);
                break;
            }
        }
    }
    if (r == 0) {
        r = graph_start(g, 0, 0);
        if (r == 0)
            g->mode = 64;
        else
            AoLog(3, msg_fwd_start, r);
    }
    if (r == 0)
        g->state = 0x200;
    return r;
}

int MmScanBackward(struct mm_graph *g, int speed, int x)
{
    unsigned mode;
    int r, i;
    struct ao_trick *tp;
    unsigned c;

    r = mm_trick_mode(g, &mode);
    if (r)
        return r;
    mode |= 2;
    if (mode & 8) {
        r = graph_check(g);
        if (r)
            return r;
    }
    if (g->mode != 16) {
        r = graph_stop(g);
        if (r) {
            AoLog(3, msg_bwd_stop, r);
            return r;
        }
    }
    r = 0xfb8;
    for (i = 0; i < g->count; i++) {
        tp = AoGetInterface(g->filters[i]->aoi, str_trick, 100, 0);
        if (tp && (mode & (c = tp->caps(g->filters[i]))) == c) {
            r = tp->backward(g->filters[i], speed, x);
            if (r) {
                AoLog(3, msg_fwd_cmd, r);
                break;
            }
        }
    }
    if (r == 0) {
        r = graph_start(g, 0, 0);
        if (r == 0)
            g->mode = 64;
        else
            AoLog(3, msg_bwd_start, r);
    }
    if (r == 0)
        g->state = 0x400;
    return r;
}
