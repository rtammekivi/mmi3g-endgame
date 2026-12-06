/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 AoLog=0x080453f0 MmSeek=0x08086240 */
#define W1(x) do { x } while (0)
#define W2(x) W1(W1(x);)
#define W4(x) W2(W2(x);)
#define W8(x) W4(W4(x);)
#define W16(x) W8(W8(x);)
#define W32(x) W16(W16(x);)
#define W64(x) W32(W32(x);)
#define W80(x) W64(W16(x);)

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

struct ao_time_conv {
    int (*x0)(void);
    int (*convert)(struct mm_filter *f, int pos, int unit, long long *t);
};

struct ao_set_pos {
    int (*set)(struct mm_filter *f, int pos, int unit, int x);
};

extern const char str_time_conv[] __asm__("s_082a22a8");
extern const char msg_conv_fail[] __asm__("s_082a237c");
extern const char msg_no_conv[] __asm__("s_082a23bc");
extern const char str_set_pos[] __asm__("s_082a23fc");
extern const char msg_set_fail[] __asm__("s_082a2414");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
void AoLog(int level, const char *fmt, ...);
int graph_check(struct mm_graph *g) __asm__("FUN_08086180");
int MmSeek(struct mm_graph *g, long long t);

int MmSetInputPosition(struct mm_graph *g, int pos, int unit, int flags)
{
    struct ao_set_pos *found = 0;
    struct mm_filter *f = 0;
    struct ao_time_conv *tc;
    struct ao_set_pos *sp;
    long long t;
    int r;
    int i;

    if ((r = graph_check(g)))
        return r;
    if (unit < 0 || flags)
        return 22;
    if (g->mode == 16) {
        W80(
        for (i = 0; i < g->count; i++) {
            tc = AoGetInterface(g->filters[i]->aoi, str_time_conv, 100, 0);
            if (tc) {
                if ((r = tc->convert(g->filters[i], pos, unit, &t))) {
                    AoLog(3, msg_conv_fail, r);
                    return r;
                }
                return MmSeek(g, t);
            }
        }
        );
        AoLog(3, msg_no_conv);
        return 0xfbc;
    }
    for (i = 0; i < g->count; i++) {
        sp = AoGetInterface(g->filters[i]->aoi, str_set_pos, 100, 0);
        if (sp) {
            f = g->filters[i];
            if (found)
                return 0xfd1;
            found = sp;
        }
    }
    if (found == 0)
        return 0xfa0;
    if ((r = found->set(f, pos, unit, 0)))
        AoLog(3, msg_set_fail, r);
    return r;
}
