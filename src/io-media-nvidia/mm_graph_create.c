/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: __get_errno_ptr=0x08045684 calloc=0x08045510 strdup=0x080458d0 pthread_mutex_init=0x08045d14 pthread_mutex_destroy=0x08045c3c pthread_cond_init=0x0804581c pthread_cond_destroy=0x08045cb4 free=0x08045e64 MmStop=0x08085ca0 MmDetachChannel=0x08085a80 MmIterateChannels=0x08084d20 MmDestroyFilter=0x08084c60 */
struct mm_channel {
    char pad[12];
    unsigned flags;
    char pad1[0x47c - 16];
    void *link;
};

struct mm_clock_ops {
    void *x0;
    void (*release)(void *clk);
};

struct mm_graph {
    int type;
    char *name;
    int count;
    void **filters;
    void *clock;
    int own_clock;
    int pad;
    int x28;
    int pad1[8];
    int pad2[2];
    char mutex[8];
    char cond[8];
    int pad3[2];
    char **strs;
    int pad4;
};

extern const struct mm_clock_ops default_clock __asm__("d_082c4794");

int *__get_errno_ptr(void);
void *calloc(unsigned n, unsigned size);
char *strdup(const char *s);
void free(void *p);
int pthread_mutex_init(void *m, const void *attr);
int pthread_mutex_destroy(void *m);
int pthread_cond_init(void *c, const void *attr);
int pthread_cond_destroy(void *c);
int MmStop(struct mm_graph *g);
int MmDetachChannel(struct mm_channel *ch);
struct mm_channel *MmIterateChannels(void *f, int type, int *iter);
int MmDestroyFilter(void *f);
void ev_graph_free(struct mm_graph *g) __asm__("FUN_08084220");

struct mm_graph *MmCreateGraph(const char *name)
{
    struct mm_graph *g;

    if (name == 0) {
        *__get_errno_ptr() = 22;
        return 0;
    }
    g = calloc(1, sizeof *g);
    if (g == 0)
        return 0;
    g->name = strdup(name);
    if (g->name) {
        if (pthread_mutex_init(g->mutex, 0) == 0) {
            if (pthread_cond_init(g->cond, 0) == 0) {
                g->type = 1;
                g->x28 = 16;
                return g;
            }
            pthread_mutex_destroy(g->mutex);
        }
        free(g->name);
    }
    free(g);
    return 0;
}

int MmDestroyGraph(struct mm_graph *g)
{
    int i;
    void *f;
    int iter;
    struct mm_channel *ch;
    char **p;
    char *str;

    if (g->count) {
        MmStop(g);
        for (i = 0; i < g->count; i++) {
            f = g->filters[i];
            iter = 0;
            while ((ch = MmIterateChannels(f, 2, &iter)))
                if ((ch->flags & 1) && ch->link)
                    MmDetachChannel(ch);
        }
        for (i = g->count - 1; i >= 0; i--)
            MmDestroyFilter(g->filters[i]);
        free(g->filters);
    }
    if (g->own_clock == 0)
        default_clock.release(g->clock);
    if (g->name)
        free(g->name);
    ev_graph_free(g);
    pthread_mutex_destroy(g->mutex);
    pthread_cond_destroy(g->cond);
    if (g->strs) {
        p = g->strs;
        while ((str = *p++))
            free(str);
        free(g->strs);
    }
    free(g);
    return 0;
}
