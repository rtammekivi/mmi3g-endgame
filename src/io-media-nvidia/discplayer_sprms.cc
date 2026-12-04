/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN7nv_syncC1Ev=0x080634b0 _ZN7nv_syncD1Ev=0x08063508 memset=0x08045954 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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
    long long b;
};

struct dp_uop {
    virtual void v0();
    virtual void v1();
    virtual int get_bookmark(void *buf, nv_sync *s);
    virtual void v3();
    virtual int get_sprms(void *buf, nv_sync *s);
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
    char pad[0x84 - 0x30];
    char clock[0x1f0 - 0x84];
    int pml_wait;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_pml_wait[] __asm__("s_0829e894");
extern const char msg_get_sprms_in[] __asm__("s_0829f750");
extern const char fmt_sprms_error[] __asm__("s_0829f768");
extern const char msg_sprms_not_playing[] __asm__("s_0829f77c");
extern const char msg_get_sprms_out[] __asm__("s_0829f7a0");
extern const char msg_save_state_in[] __asm__("s_0829f7b8");
extern const char msg_no_restore_data[] __asm__("s_0829f7d0");
extern const char msg_get_bookmark[] __asm__("s_0829f7f4");
extern const char msg_save_state_out[] __asm__("s_0829f818");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n) throw();
}
void graph_error(void *h, struct graph_err *e, const char *msg, ...) __asm__("FUN_0807c5e0");
int nvptr_get(void *p) __asm__("FUN_0807774c");
dp_player *nvptr_deref(void *p) __asm__("FUN_080776ec");
struct dp_nav *dp_nav(void *p) __asm__("FUN_08077c98");
int dp_block_wait(nv_sync *b, int v) __asm__("FUN_08077a20");
int dp_map_error(int hr) __asm__("FUN_08063e20");
int nv_failed(int hr) __asm__("FUN_0804f7ec");
const char *nv_error_string(int hr) __asm__("FUN_080bbbc0");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

int discplayer_get_sprms(struct iom_graph *g, void *buf) __asm__("FUN_08074a6c");
int discplayer_save_state(struct iom_graph *g, void *buf, unsigned size) __asm__("FUN_08074e70");

int discplayer_get_sprms(struct iom_graph *g, void *buf)
{
    int hr;
    struct graph_err err;

    TRACEL(0, fmt_line, msg_get_sprms_in);
    memset(&err, 0, 16);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2909);
    if (nvptr_get(g->clock)) {
        nv_sync s;
        dp_uop *uop = nvptr_deref(&dp_nav(g->clock)->player)->uop();
        if (g->pml_wait) {
            err.code = 0x30003;
            graph_error(g->err_handle, &err, msg_pml_wait);
            dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
            return -1;
        }
        hr = dp_block_wait(&s, uop->get_sprms(buf, &s));
        if ((err.code = dp_map_error(hr)) != 0) {
            err.a = 0;
            err.b = 0;
            graph_error(g->err_handle, &err, fmt_sprms_error, nv_error_string(hr));
        }
    } else {
        err.code = 0x20002;
        graph_error(g->err_handle, &err, msg_sprms_not_playing);
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    TRACEL(0, fmt_line, msg_get_sprms_out);
    return err.code;
}

int discplayer_save_state(struct iom_graph *g, void *buf, unsigned size)
{
    struct graph_err err;

    TRACEL(0, fmt_line, msg_save_state_in);
    memset(&err, 0, 16);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2939);
    if (!nvptr_get(g->clock)) {
        err.code = 0x20002;
        graph_error(g->err_handle, &err, msg_no_restore_data);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return -1;
    }
    if (g->pml_wait) {
        err.code = 0x30003;
        graph_error(g->err_handle, &err, msg_pml_wait);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return -1;
    }
    dp_uop *uop = nvptr_deref(&dp_nav(g->clock)->player)->uop();
    nv_sync s;
    int hr;
    TRACEL(0, fmt_line, msg_get_bookmark);
    if (size >= 96) {
        hr = dp_block_wait(&s, uop->get_bookmark(buf, &s));
        if (nv_failed(hr)) {
            err.code = dp_map_error(hr);
            graph_error(g->err_handle, &err, msg_no_restore_data);
            TRACEL(0, fmt_line, msg_save_state_out);
            dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
            return -1;
        }
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    TRACEL(0, fmt_line, msg_save_state_out);
    return 96;
}

__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508");
