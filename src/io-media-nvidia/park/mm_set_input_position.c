/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 AoLog=0x080453f0 MmSeek=0x08086240 */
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
};

struct mm_pos {
    int a;
    int b;
};

struct ao_time_conv {
    void *x0;
    int (*to_time)(struct mm_filter *f, void *a, int pos, struct mm_pos *out);
};

struct ao_set_pos {
    int (*set)(struct mm_filter *f, void *a, int pos, int x);
};

struct ao_trick {
    unsigned (*caps)(struct mm_filter *f);
};

extern const char str_time_conv[] __asm__("s_082a22a8");
extern const char msg_no_time_conv[] __asm__("s_082a23bc");
extern const char str_set_pos[] __asm__("s_082a23fc");
extern const char msg_conv_failed[] __asm__("s_082a237c");
extern const char msg_call_failed[] __asm__("s_082a2414");
extern const char str_trick[] __asm__("s_082a2238");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
void AoLog(int level, const char *fmt, ...);
int MmSeek(struct mm_graph *g, int a, int b);
int graph_check(struct mm_graph *g) __asm__("FUN_08086180");


int MmSetInputPosition(struct mm_graph *g, void *a, int pos, int x)
{
    struct ao_set_pos *sp = 0;
    struct mm_filter *flt = 0;
    struct ao_time_conv *tc;
    struct ao_set_pos *p;
    struct mm_pos t;
    int i, r;

    r = graph_check(g);
    if (r)
        return r;
    if (pos < 0 || x)
        return 22;
    if (g->mode == 16) {
        for (i = 0; i < g->count; i++) {
            tc = AoGetInterface(g->filters[i]->aoi, str_time_conv, 100, 0);
            if (tc) {
                r = tc->to_time(g->filters[i], a, pos, &t);
                if (r) {
                    AoLog(3, msg_conv_failed, r);
                    return r;
                }
                return MmSeek(g, t.a, t.b);
            }
        }
        AoLog(3, msg_no_time_conv);
        return 0xfbc;
    }
    for (i = 0; i < g->count; i++) {
        p = AoGetInterface(g->filters[i]->aoi, str_set_pos, 100, 0);
        if (p) {
            flt = g->filters[i];
            if (sp)
                return 0xfd1;
            sp = p;
        }
    }
    if (sp == 0)
        return 0xfa0;
    r = sp->set(flt, a, pos, 0);
    if (r)
        AoLog(3, msg_call_failed, r);
    return r;
}
