/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 pthread_cond_broadcast=0x080455dc pthread_detach=0x0804545c */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct dp_event {
    int code;
    int x4;
    int x8;
    int xc;
};

struct dp_block {
    int x0;
    int x4;
    int x8;
    int error;
    int err;
};

struct iom_graph {
    int x0;
    int x4;
    int x8;
    int xc;
    void *owner;
    int x14;
    char gr_mutex[8];
    char event_mutex[8];
    char stop_mutex[8];
    char pad[56 - 48];
    int play_thread;
    char cond[64 - 60];
    char pad2[0x7c - 64];
    unsigned state;
    char pad3[0x23c - 0x80];
    struct dp_block block;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_async_play[] __asm__("s_0829cb2c");
extern const char msg_event_mutex[] __asm__("s_0829cb8c");
extern const char msg_gr_mutex[] __asm__("s_0829cba0");
extern const char msg_play_result[] __asm__("s_0829cbb0");
extern const char msg_play_errno[] __asm__("s_0829cc0c");
extern const char msg_async_play_end[] __asm__("s_0829cc38");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
int pthread_cond_broadcast(void *c);
int pthread_detach(int t);
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
void dp_send_error(struct iom_graph *p, struct dp_event *ev, int fatal) __asm__("FUN_08064470");
unsigned dp_play(struct iom_graph *gr, int x) __asm__("FUN_0806c058");

void *dp_async_play(void *arg) __asm__("FUN_080660e4");

void *dp_async_play(void *arg)
{
    struct iom_graph *gr;
    unsigned ret;
    struct dp_event ev;

    gr = (struct iom_graph *)arg;
    TRACE(fmt_line, msg_async_play);
    dp_mutex_lock(gr->event_mutex, msg_event_mutex, src_file, 767);
    gr->play_thread = pthread_self();
    dp_mutex_unlock(gr->event_mutex, msg_event_mutex);
    pthread_cond_broadcast(gr->cond);
    dp_mutex_lock(gr->stop_mutex, msg_stop_mutex, src_file, 772);
    ret = dp_play(gr, 0);
    dp_mutex_lock(gr->gr_mutex, msg_gr_mutex, src_file, 774);
    TRACE(msg_play_result, ret, gr->block.error, gr->state & 0x80, gr->block.err);
    if (gr->block.error == 0 && (ret != 0 || (gr->state & 0x80)) && !(gr->state & 0x100)) {
        memset(&ev, 0, 16);
        ev.code = ret == 0 ? gr->block.err : ret;
        TRACE(msg_play_errno, ev.code);
        dp_send_error(gr, &ev, 1);
    }
    dp_mutex_unlock(gr->gr_mutex, msg_gr_mutex);
    gr->play_thread = -1;
    pthread_detach(pthread_self());
    dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
    TRACE(fmt_line, msg_async_play_end);
    return 0;
}
