/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: pthread_cond_broadcast=0x080455dc */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACEL(level, fmt, ...) \
    if (DBG->verbose > level) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose
#define TRACE(fmt, ...) TRACEL(0, fmt, __VA_ARGS__)

struct discplayer {
    int x0;
    int x4;
    unsigned flags;
    int xc;
    char mutex[8];
};

struct dp_time {
    unsigned long long track;
    unsigned long long pos;
};

struct dp_status {
    unsigned long long pos;
    unsigned mode;
    int code;
    unsigned long long x10;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    char pad[0x44 - 0x10];
    struct discplayer *cl;
    char pad1[0x5c - 0x48];
    unsigned stop_flags;
    char pad2[0x90 - 0x60];
    unsigned long long start;
    unsigned long long pos;
    char pad3[0x1a0 - 0xa0];
    struct dp_status status;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char msg_dsp_mutex[] __asm__("s_0829c42c");
extern const char msg_cl_mutex[] __asm__("s_0829dc2c");
extern const char msg_get_time[] __asm__("s_0829e728");
extern const char msg_get_status[] __asm__("s_0829e770");
extern char dsp_mutex[] __asm__("d_08380778");
extern char dsp_cond[] __asm__("d_08380780");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_cond_broadcast(void *c);
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

void dp_request_pause(struct iom_graph *g) __asm__("FUN_0806efac");
void dp_stop(struct iom_graph *g) __asm__("FUN_0806f014");
int discplayer_get_time(struct iom_graph *g, struct dp_time *t) __asm__("FUN_0806f07c");
int discplayer_get_status(struct iom_graph *g, struct dp_status *st) __asm__("FUN_0806f164");

void dp_request_pause(struct iom_graph *g)
{
    dp_mutex_lock(dsp_mutex, msg_dsp_mutex, src_file, 2001);
    g->stop_flags |= 16;
    pthread_cond_broadcast(dsp_cond);
    dp_mutex_unlock(dsp_mutex, msg_dsp_mutex);
}

void dp_stop(struct iom_graph *g)
{
    dp_mutex_lock(dsp_mutex, msg_dsp_mutex, src_file, 2008);
    g->stop_flags |= 8;
    pthread_cond_broadcast(dsp_cond);
    dp_mutex_unlock(dsp_mutex, msg_dsp_mutex);
}

int discplayer_get_time(struct iom_graph *g, struct dp_time *t)
{
    struct discplayer *cl;

    cl = g->cl;
    dp_mutex_lock(cl->mutex, msg_cl_mutex, src_file, 2016);
    t->track = g->track;
    t->pos = g->pos;
    TRACEL(5, msg_get_time, t->pos);
    dp_mutex_unlock(cl->mutex, msg_cl_mutex);
    return 0;
}

int discplayer_get_status(struct iom_graph *g, struct dp_status *st)
{
    struct discplayer *cl;

    cl = g->cl;
    dp_mutex_lock(cl->mutex, msg_cl_mutex, src_file, 2026);
    g->status.pos = g->start;
    *st = g->status;
    TRACEL(5, msg_get_status, st->mode);
    dp_mutex_unlock(cl->mutex, msg_cl_mutex);
    return 0;
}
