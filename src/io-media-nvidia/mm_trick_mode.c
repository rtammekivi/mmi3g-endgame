/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 */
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

struct ao_trick {
    unsigned (*caps)(struct mm_filter *f);
};

extern const char str_trick[] __asm__("s_082a2238");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);

int mm_trick_mode(struct mm_graph *g, unsigned *mode) __asm__("FUN_08086620");

int mm_trick_mode(struct mm_graph *g, unsigned *mode)
{
    int n8 = 0, n16 = 0;
    int i;
    struct ao_trick *tp;
    unsigned c;

    if (g == 0)
        return 22;
    for (i = 0; i < g->count; i++) {
        tp = AoGetInterface(g->filters[i]->aoi, str_trick, 100, 0);
        if (tp) {
            c = tp->caps(g->filters[i]);
            if (c == 1)
                return 0xfb8;
            if ((c & 16) == c)
                n16++;
            if ((c & 8) == c)
                n8++;
        }
    }
    if (n16 > 1 || n8 > 1)
        return 0xfcb;
    if (n16) {
        if (mode)
            *mode = 16;
        return 0;
    }
    if (n8 == 0)
        return 0xfb8;
    if (mode)
        *mode = 8;
    return 0;
}
