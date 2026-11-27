/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: malloc=0x08045300 free=0x08045e64 qsort=0x0804521c MmIterateChannels=0x08084d20 */
struct mm_filter;

struct mm_channel {
    int pad[3];
    unsigned flags;
    char pad1[0x470 - 16];
    struct mm_filter *filter;
    int pad2[2];
    struct mm_channel *link;
};

struct flt_level {
    struct mm_filter *f;
    int level;
};

void *malloc(unsigned n);
void free(void *p);
void qsort(void *base, unsigned n, unsigned size, int (*cmp)(const void *, const void *));
struct mm_channel *MmIterateChannels(struct mm_filter *f, int type, int *iter);

int flt_level_cmp(const struct flt_level *a, const struct flt_level *b) __asm__("FUN_080851c0");
int graph_sort_filters(struct mm_filter **filters, unsigned n) __asm__("FUN_080851e0");

int flt_level_cmp(const struct flt_level *a, const struct flt_level *b)
{
    return a->level - b->level;
}

int graph_sort_filters(struct mm_filter **filters, unsigned n)
{
    struct flt_level *e, *p;
    unsigned i, j;
    int done;
    int iter;
    int lvl;
    struct mm_filter *f, *peer;
    struct mm_channel *ch;

    if (n <= 1)
        return 0;
    e = malloc(n * sizeof *e);
    if (e == 0)
        return 12;
    if (0) {
    cycle:
        free(e);
        return 22;
    }
    for (i = 0; i < n; i++) {
        e[i].f = filters[i];
        e[i].level = 0;
    }
    do {
        done = 1;
        for (i = 0; i < n; i++) {
            p = &e[i];
            f = p->f;
            lvl = p->level;
            iter = 0;
            while ((ch = MmIterateChannels(f, 1, &iter))) {
                if (!(ch->flags & 1))
                    continue;
                peer = ch->link->filter;
                for (j = 0; e[j].f != peer; j++)
                    ;
                if (e[j].level >= lvl) {
                    lvl = p->level = e[j].level + 1;
                    if (lvl == n)
                        goto cycle;
                    done = 0;
                }
            }
        }
    } while (!done);
    qsort(e, n, sizeof *e, (int (*)(const void *, const void *))flt_level_cmp);
    for (i = 0; i < n; i++)
        filters[i] = e[i].f;
    free(e);
    return 0;
}
