/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: printf=0x0804503c AoGetInterface=0x08045c84 MmIterateChannels=0x08084d20 */
struct mm_filter {
    int pad;
    char *name;
    int pad1[3];
    void *aoi;
};

struct mm_channel {
    int pad;
    char *name;
    int pad1;
    unsigned flags;
    char pad2[0x470 - 16];
    struct mm_filter *filter;
    int pad3[2];
    struct mm_channel *link;
};

struct mm_clock_ops {
    void *x0;
    void (*release)(void *clk);
    void (*detach)(void *clk);
};

struct mm_graph {
    int pad[4];
    struct mm_filter *clock;
    struct mm_clock_ops *clock_ops;
};

extern const char msg_graph[] __asm__("s_082a25e0");
extern const char str_tab[] __asm__("s_082a25f4");
extern const char str_unknown[] __asm__("s_082a2608");
extern const char fmt_link[] __asm__("s_082a25f8");
extern const char str_clock[] __asm__("s_082a222c");
extern const struct mm_clock_ops default_clock __asm__("d_082c4794");

int printf(const char *fmt, ...);
void *AoGetInterface(void *aoi, const char *name, int ver, int x);
struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter);

void MmPrintGraph(struct mm_filter *f, int depth)
{
    int iter;
    struct mm_channel *ch, *peer;
    int i;

    if (f == 0)
        return;
    if (depth == 0) {
        printf(msg_graph);
        MmPrintGraph(f, 1);
        return;
    }
    iter = 0;
    while ((ch = MmIterateChannels(f, 2, &iter))) {
        if (!(ch->flags & 1))
            continue;
        peer = ch->link;
        for (i = 0; i < depth; i++)
            printf(str_tab);
        printf(fmt_link, f->name ? f->name : str_unknown, ch->name ? ch->name : str_unknown,
               peer->filter->name ? peer->filter->name : str_unknown, peer->name ? peer->name : str_unknown);
        MmPrintGraph(peer->filter, depth + 1);
    }
}

int MmSetClock(struct mm_graph *g, struct mm_filter *f)
{
    struct mm_clock_ops *ops;

    if (g && f) {
        ops = AoGetInterface(f->aoi, str_clock, 101, 0);
        if (ops) {
            if (g->clock_ops)
                g->clock_ops->detach(g->clock);
            else
                default_clock.release(g->clock);
            g->clock = f;
            g->clock_ops = ops;
            ops->release(f);
            return 0;
        }
    }
    return 22;
}
