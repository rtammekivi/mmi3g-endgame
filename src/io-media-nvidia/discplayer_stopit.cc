/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 pthread_create=0x08045090 pthread_cond_broadcast=0x080455dc pthread_detach=0x0804545c pthread_mutex_lock=0x08045c48 */
struct dbg {
    char pad[0x38];
    int verbose;
    int dsp_users;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define NV ((struct dbg *)0x08380734)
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

struct dp_err {
    char pad[44];
    int set;
};

struct dp_block {
    int x0;
    int x4;
    int x8;
    int error;
    int err;
    int pending;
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
    int stop_thread;
    int stopit_thread;
    char pad[64 - 56];
    char pad1[28];
    unsigned flags;
    char pad2[0x84 - 0x60];
    char nav[0x17c - 0x84];
    struct dp_err err;
    char pad3[0x23c - 0x1ac];
    struct dp_block block;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_dsp_mutex[] __asm__("s_0829c42c");
extern const char msg_dsp_cond[] __asm__("s_0829e5a8");
extern const char msg_added[] __asm__("s_0829e548");
extern const char msg_sleeping[] __asm__("s_0829e57c");
extern const char msg_wokeup[] __asm__("s_0829e5bc");
extern const char msg_dspabort[] __asm__("s_0829e5ec");
extern const char msg_kicking[] __asm__("s_0829e60c");
extern const char msg_detaching[] __asm__("s_0829e64c");
extern const char msg_stopit[] __asm__("s_0829e684");
extern const char msg_async_stop[] __asm__("s_0829e68c");
extern const char msg_really[] __asm__("s_0829e6b0");
extern const char msg_pre_lock[] __asm__("s_0829e6c4");
extern const char msg_stopping[] __asm__("s_0829e6f8");
extern const char msg_post_stop[] __asm__("s_0829e704");
extern const char msg_in_abort[] __asm__("s_0829e718");
extern char dsp_mutex[] __asm__("d_08380778");
extern char dsp_cond[] __asm__("d_08380780");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
int pthread_create(int *t, void *attr, void *(*fn)(void *), void *arg);
int pthread_cond_broadcast(void *c);
int pthread_detach(int t);
int pthread_mutex_lock(void *m);
}
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int dp_cond_wait(void *c, const char *cname, void *m, const char *mname) __asm__("FUN_0807743c");
int dp_shutdown(struct iom_graph *g, int x) __asm__("FUN_0806d8f8");
void *dp_stop_thread(void *arg) __asm__("FUN_08065d48");
void dp_send_error(struct iom_graph *p, struct dp_event *ev, int fatal) __asm__("FUN_08064470");
int dp_nav_busy(void *nav) __asm__("FUN_0807774c");

void *dp_stopit(void *arg) __asm__("FUN_0806e60c");

void *dp_stopit(void *arg)
{
    struct iom_graph *gr;
    unsigned f;
    struct dp_event ev;

    gr = (struct iom_graph *)arg;
    TRACE(msg_added, arg);
    dp_mutex_lock(dsp_mutex, msg_dsp_mutex, src_file, 1910);
    while ((gr->flags & 26) == 0) {
        TRACE(msg_sleeping, arg);
        dp_cond_wait(dsp_cond, msg_dsp_cond, dsp_mutex, msg_dsp_mutex);
        TRACE(msg_wokeup, arg);
    }
    f = gr->flags;
    if ((f & 2) && gr->block.pending > 0 && (f & 24) == 0) {
        gr->block.pending--;
        dp_mutex_lock(gr->stop_mutex, msg_stop_mutex, src_file, 1921);
        dp_shutdown(gr, 0);
        pthread_create(&gr->stop_thread, 0, dp_stop_thread, gr);
        gr->flags &= ~2;
        TRACE(msg_dspabort, gr->flags & 26);
        if (--NV->dsp_users == 0)
            pthread_cond_broadcast(dsp_cond);
        dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
        gr->stopit_thread = -1;
        pthread_detach(pthread_self());
        dp_mutex_unlock(dsp_mutex, msg_dsp_mutex);
        return 0;
    }
    dp_mutex_unlock(dsp_mutex, msg_dsp_mutex);
    if (gr->flags & 16) {
        gr->flags &= ~16;
        dp_mutex_lock(gr->stop_mutex, msg_stop_mutex, src_file, 1939);
        dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
        dp_mutex_lock(dsp_mutex, msg_dsp_mutex, src_file, 1941);
        if (gr->flags & 2) {
            gr->flags &= ~2;
            memset(&ev, 0, 16);
            ev.code = 0x40001;
            gr->err.set = 1;
            dp_send_error(gr, &ev, 0);
            if (NV->dsp_users > 0 && --NV->dsp_users == 0) {
                TRACE(msg_kicking, DBG->dsp_users, DBG);
                pthread_cond_broadcast(dsp_cond);
            }
        }
        dp_mutex_unlock(dsp_mutex, msg_dsp_mutex);
        TRACE(msg_detaching, arg);
        gr->stopit_thread = -1;
        pthread_detach(pthread_self());
        TRACE(fmt_line, msg_stopit);
        return 0;
    }
    if (gr->flags & 2) {
        memset(&ev, 0, 16);
        ev.code = 0x40002;
        gr->err.set = 1;
        dp_send_error(gr, &ev, 0);
    }
    TRACE(msg_async_stop, gr->flags & 26);
    TRACE(fmt_line, msg_really);
    dp_mutex_unlock(dsp_mutex, msg_dsp_mutex);
    TRACE(msg_pre_lock, arg);
    if (pthread_mutex_lock(gr->stop_mutex) == 0) {
        if (dp_nav_busy(gr->nav)) {
            TRACE(fmt_line, msg_stopping);
            dp_shutdown(gr, 0);
        }
        dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
        TRACE(fmt_line, msg_post_stop);
        gr->flags &= ~8;
        if (gr->flags & 2) {
            TRACE(fmt_line, msg_in_abort);
            dp_mutex_lock(dsp_mutex, msg_dsp_mutex, src_file, 1983);
            if (NV->dsp_users > 0 && --NV->dsp_users == 0) {
                TRACE(msg_kicking, DBG->dsp_users, DBG);
                pthread_cond_broadcast(dsp_cond);
            }
            gr->flags &= ~2;
            dp_mutex_unlock(dsp_mutex, msg_dsp_mutex);
        }
    }
    TRACE(msg_detaching, arg);
    gr->stopit_thread = -1;
    pthread_detach(pthread_self());
    TRACE(fmt_line, msg_stopit);
    return 0;
}
