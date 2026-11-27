/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 AoLog=0x080453f0 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c MmStatus=0x08086a00 MmGetResourceValue=0x08086d00 */
struct mm_filter {
    int type;
    int pad[4];
    void *aoi;
};

struct mm_clock_ops {
    int pad[4];
    long long (*time)(void *clk, int x);
};

struct mm_graph {
    int type;
    char *name;
    int count;
    struct mm_filter **filters;
    void *clock;
    struct mm_clock_ops *clock_ops;
    int pad;
    unsigned state;
    unsigned prev;
    int pad1;
    long long pos;
    int pad2[6];
    char mutex[8];
};

struct mm_ctl_ops {
    int (*start)(void *o, long long a);
    int (*stop)(void *o);
    int (*pause)(void *o);
    int (*resume)(void *o, long long pos, long long time);
};

struct mm_seek_ops {
    int (*check)(void *o);
    int (*seek)(void *o, long long a, long long pos);
};

struct mm_conv_ops {
    int (*convert)(void *o, long long a, long long *pos);
};

extern const char str_control[] __asm__("s_082a2248");
extern const char str_pause_failed[] __asm__("s_082a2264");
extern const char str_position[] __asm__("s_082a2290");
extern const char str_seeker[] __asm__("s_082a229c");
extern const char str_converter[] __asm__("s_082a22a8");
extern const char str_conv_failed[] __asm__("s_082a22bc");
extern const char str_seek_failed[] __asm__("s_082a22f0");
extern const char str_resume_failed[] __asm__("s_082a231c");
extern const char str_start_failed[] __asm__("s_082a234c");
extern struct mm_clock_ops default_clock_ops __asm__("d_082c479c");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
void AoLog(int level, const char *fmt, ...);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int MmStatus(struct mm_graph *g);
long long *MmGetResourceValue(void *mm, const char *name);
void graph_wait(struct mm_graph *g) __asm__("FUN_080839a0");
int graph_trickplay(struct mm_graph *g) __asm__("FUN_08085ae0");
int graph_b80(struct mm_graph *g) __asm__("FUN_08085b80");
int graph_start(struct mm_graph *g, long long a) __asm__("FUN_08085d60");
int graph_pause(struct mm_graph *g) __asm__("FUN_08085ee0");
int graph_resume(struct mm_graph *g) __asm__("FUN_08086060");
int graph_check(struct mm_graph *g) __asm__("FUN_08086180");

int MmStop(struct mm_graph *g)
{
    struct mm_ctl_ops *ops;
    int err;

    if (g == 0)
        return 22;
    if (g->type == 1) {
        err = graph_b80(g);
        if (err == 0) {
            if (g->state > 0x100)
                err = graph_trickplay(g);
            g->state = 16;
            g->prev = 16;
        }
        return err;
    }
    if (g->type == 2) {
        ops = AoGetInterface(((struct mm_filter *)g)->aoi, str_control, 101, 0);
        if (ops)
            return ops->stop(g);
    }
    return 0xfb3;
}

int graph_start(struct mm_graph *g, long long a)
{
    int i;
    struct mm_ctl_ops *ops;

    if (g == 0)
        return 22;
    for (i = 0; i < g->count; i++) {
        ops = AoGetInterface(g->filters[i]->aoi, str_control, 101, 0);
        if (ops)
            ops->start(g->filters[i], a);
    }
    return 0;
}

int MmStart(struct mm_graph *g, long long a)
{
    struct mm_ctl_ops *ops;
    int err = 0;

    if (g == 0)
        return 22;
    if (g->type == 1) {
        if (g->prev > 0x100) {
            err = graph_b80(g);
            if (err == 0) {
                g->prev = 16;
                err = graph_trickplay(g);
            }
        }
        if (err == 0) {
            err = graph_start(g, a);
            if (err == 0)
                g->state = 64;
        }
        return err;
    }
    if (g->type == 2) {
        ops = AoGetInterface(((struct mm_filter *)g)->aoi, str_control, 101, 0);
        if (ops)
            return ops->start(g, a);
    }
    return 0xfb3;
}

int graph_pause(struct mm_graph *g)
{
    int err = 0;
    int i;
    struct mm_ctl_ops *ops;
    int e;
    long long *v;

    if (g->state != 64) {
        for (i = 0; i < g->count; i++) {
            ops = AoGetInterface(g->filters[i]->aoi, str_control, 101, 0);
            if (ops) {
                e = ops->pause(g->filters[i]);
                if (e) {
                    AoLog(3, str_pause_failed, e);
                    if (err == 0)
                        err = e;
                }
            }
        }
        pthread_mutex_lock(g->mutex);
        while ((MmStatus(g) & 69) == 0)
            graph_wait(g);
        pthread_mutex_unlock(g->mutex);
        if (g->clock) {
            v = MmGetResourceValue(g->clock, str_position);
            g->pos = v ? *v : 0;
        } else {
            v = MmGetResourceValue(g, str_position);
            g->pos = v ? *v : 0;
        }
    }
    return err;
}

int MmPause(struct mm_graph *g)
{
    int err = 0;

    if (g == 0)
        return 22;
    if (g->state != 64) {
        err = graph_pause(g);
        if (err == 0) {
            g->prev = g->state;
            g->state = 64;
        }
    }
    return err;
}

int graph_resume(struct mm_graph *g)
{
    int err = 0;
    int e = 0;
    long long time;
    int i;
    struct mm_ctl_ops *ops;

    if (g->clock_ops)
        time = g->clock_ops->time(g->clock, 0);
    else
        time = default_clock_ops.time(g->clock, 0);
    for (i = 0; i < g->count; i++) {
        ops = AoGetInterface(g->filters[i]->aoi, str_control, 101, 0);
        if (ops)
            e = ops->resume(g->filters[i], g->pos, time);
        if (err == 0)
            err = e;
    }
    return err;
}

int MmResume(struct mm_graph *g)
{
    int err;

    if (g == 0)
        return 22;
    err = graph_resume(g);
    if (err == 0) {
        if (g->prev > 0x100)
            g->state = g->prev;
        else
            g->state = 0x100;
    }
    return err;
}

int graph_check(struct mm_graph *g)
{
    int n = 0;
    int i;
    struct mm_seek_ops *ops;
    int r;

    if (g == 0)
        return 22;
    for (i = 0; i < g->count; i++) {
        ops = AoGetInterface(g->filters[i]->aoi, str_seeker, 102, 0);
        if (ops) {
            r = ops->check(g->filters[i]);
            if (r == 1)
                goto none;
            if (r & 12)
                n++;
        }
    }
    if (n != 1) {
        if (n == 0) {
none:
            return 0xfa2;
        }
        return 0xfca;
    }
    return 0;
}

int MmSeek(struct mm_graph *g, long long a)
{
    long long pos;
    int e;
    int err;
    int i;
    struct mm_conv_ops *conv;
    struct mm_seek_ops *ops;

    err = graph_check(g);
    if (err)
        return err;
    for (i = 0; i < g->count; i++) {
        conv = AoGetInterface(g->filters[i]->aoi, str_converter, 100, 0);
        if (conv) {
            err = conv->convert(g->filters[i], a, &pos);
            if (err)
                AoLog(3, str_conv_failed, err);
            break;
        }
    }
    if (err == 0) {
        e = 0;
        if (g->state > 16) {
            err = graph_b80(g);
            if (err == 0 && g->prev > 0x100)
                err = graph_trickplay(g);
        }
        if (err == 0) {
            for (i = 0; i < g->count; i++) {
                ops = AoGetInterface(g->filters[i]->aoi, str_seeker, 102, 0);
                if (ops) {
                    e = ops->seek(g->filters[i], a, pos);
                    if (e)
                        AoLog(3, str_seek_failed, err);
                }
                if (err == 0)
                    err = e;
            }
        }
        if (err == 0) {
            g->pos = pos;
            if (g->state > 16) {
                err = graph_start(g, a);
                if (err == 0) {
                    g->prev = g->state;
                    if (g->state > 0x80) {
                        err = graph_resume(g);
                        if (err == 0)
                            g->state = 0x100;
                        else
                            AoLog(3, str_resume_failed, err);
                    } else
                        g->state = 64;
                } else
                    AoLog(3, str_start_failed, err);
            }
        }
    }
    return err;
}
