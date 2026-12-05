/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: malloc=0x08045300 free=0x08045e64 memcpy=0x0804524c memset=0x08045954 delay=0x08045a8c pthread_detach=0x0804545c pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508\n.set _ZN7DPlayerC1EP9iom_graph, FUN_080692a8");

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

struct nv_sync {
    nv_sync();
    ~nv_sync();
    int x0;
    char mutex[8];
    char cond[8];
};

struct graph_err {
    int code;
    int a;
    int b;
    int c;
};

struct dp_uop {
    virtual void v0();
    virtual int stop(nv_sync *s);
    virtual void v2();
    virtual int restore(void *buf, nv_sync *s);
};

struct dp_player {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual dp_uop *uop();
};

struct dp_nav {
    char pad[12];
    void *player;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    void *owner;
    void *err_handle;
    char gr_mutex[8];
    char event_mutex[8];
    char stop_mutex[8];
    int x30;
    int x34;
    int play_thread;
    char pad[0x7c - 0x3c];
    unsigned state;
    char pad1[0x84 - 0x80];
    char clock[0xf0 - 0x84];
    void *resume_data;
    char pad2[0x1f0 - 0xf4];
    int pml_wait;
    char pad3[0x248 - 0x1f4];
    int busy;
};

struct DPlayer {
    DPlayer(struct iom_graph *g);
    char d[0xb0b0];
};

struct dp_restore {
    struct iom_graph *g;
    void *data;
    int len;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_resume_in[] __asm__("s_0829f830");
extern const char msg_uop_restore[] __asm__("s_0829f844");
extern const char msg_resume_ok[] __asm__("s_0829f864");
extern const char msg_resume_retry[] __asm__("s_0829f87c");
extern const char msg_resume_restart[] __asm__("s_0829f89c");
extern const char msg_resume_release[] __asm__("s_0829f8c8");
extern const char msg_restart_nav[] __asm__("s_0829f8fc");
extern const char msg_resume_failed[] __asm__("s_0829f910");

extern "C" {
namespace std {
void *malloc(unsigned n);
void free(void *p);
void *memcpy(void *d, const void *s, unsigned n);
void *memset(void *d, int c, unsigned n);
}
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int delay(unsigned ms);
int pthread_detach(int t);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
}
using std::malloc;
using std::free;
using std::memcpy;
using std::memset;
int nvptr_get(void *p) __asm__("FUN_0807774c");
dp_player *nvptr_deref(void *p) __asm__("FUN_080776ec");
void nvptr_release(void *p) __asm__("FUN_080777f8");
int nvptr_assign(void *p, DPlayer *o) __asm__("FUN_0807782a");
struct dp_nav *dp_nav(void *p) __asm__("FUN_08077c98");
int dp_block_wait(nv_sync *b, int v) __asm__("FUN_08077a20");
int nv_succeeded(int r) __asm__("FUN_0804f7d4");
int dp_map_error(int hr) __asm__("FUN_08063e20");
int dp_nav_check(struct iom_graph *g) __asm__("FUN_0806a068");
void dp_send_error(struct iom_graph *g, struct graph_err *e, int fatal) __asm__("FUN_08064470");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

void *dp_restore_thread(void *arg) __asm__("FUN_08075330");

void *dp_restore_thread(void *arg)
{
    struct dp_restore *req = (struct dp_restore *)arg;
    struct iom_graph *g = req->g;
    void *data = req->data;
    int len = req->len;
    struct graph_err err;

    memset(&err, 0, 16);
    TRACEL(0, fmt_line, msg_resume_in);
    if (len == 96) {
        free(g->resume_data);
        if ((g->resume_data = malloc(len)) != 0) {
            memcpy(g->resume_data, data, len);
            if (!g->pml_wait) {
                dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2991);
                if (nvptr_get(g->clock)) {
                    void *buf = data;
                    dp_uop *uop = nvptr_deref(&dp_nav(g->clock)->player)->uop();
                    nv_sync sync;
                    int hr;
                    int r[1];

                    TRACEL(0, fmt_line, msg_uop_restore);
                    g->busy++;
                    hr = dp_block_wait(&sync, uop->restore(buf, &sync));
                    pthread_mutex_lock(g->gr_mutex);
                    g->busy--;
                    pthread_mutex_unlock(g->gr_mutex);
                    if (hr != (int)0x8000002d) {
                        if (nv_succeeded(hr)) {
                            TRACEL(0, fmt_line, msg_resume_ok);
                            g->play_thread = -1;
                            pthread_detach(pthread_self());
                            dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
                            return 0;
                        } else {
                            TRACEL(0, fmt_line, msg_resume_retry);
                            TRACEL(0, fmt_line, msg_resume_restart);
                            g->state &= ~0x80;
                            while ((hr = dp_block_wait(&sync, uop->stop(&sync))) == (int)0x80000012)
                                delay(250);
                            TRACEL(1, fmt_line, msg_resume_release);
                            nvptr_release(g->clock);
                            if (nvptr_assign(g->clock, new DPlayer(g))) {
                                TRACEL(1, fmt_line, msg_restart_nav);
                                if ((r[0] = dp_nav_check(g)) == 0) {
                                    TRACEL(0, fmt_line, msg_uop_restore);
                                    uop = nvptr_deref(&dp_nav(g->clock)->player)->uop();
                                    hr = dp_block_wait(&sync, uop->restore(buf, &sync));
                                    if (nv_succeeded(hr)) {
                                        TRACEL(0, fmt_line, msg_resume_ok);
                                        g->play_thread = -1;
                                        pthread_detach(pthread_self());
                                        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
                                        return 0;
                                    } else
                                        err.code = dp_map_error(hr);
                                } else
                                    err.code = r[0];
                            } else
                                err.code = 0x80002;
                        }
                    } else
                        err.code = dp_map_error(hr);
                } else {
                    TRACEL(0, fmt_line, msg_resume_ok);
                    g->play_thread = -1;
                    pthread_detach(pthread_self());
                    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
                    return 0;
                }
            } else
                err.code = 0x30002;
        } else
            err.code = 0x80002;
    } else
        err.code = 0x20001;
    dp_send_error(g, &err, 1);
    TRACEL(0, fmt_line, msg_resume_failed);
    g->play_thread = -1;
    pthread_detach(pthread_self());
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return 0;
}
