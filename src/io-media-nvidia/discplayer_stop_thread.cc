/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: sleep=0x08045330 pthread_detach=0x0804545c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508");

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

struct nv_sync {
    nv_sync();
    ~nv_sync();
    int x0;
    char mutex[8];
    char cond[8];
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
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_gating[] __asm__("s_0829caa0");
extern const char msg_post_gate[] __asm__("s_0829cab4");
extern const char msg_locking[] __asm__("s_0829cacc");
extern const char msg_acquired[] __asm__("s_0829caf4");
extern const char msg_post_play[] __asm__("s_0829cb14");

extern "C" {
namespace std {
int printf(const char *fmt, ...);
}
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
unsigned sleep(unsigned s);
int pthread_detach(int t);
}
using std::printf;
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
void nv_dsp_wait_idle(void) __asm__("FUN_0804fce8");
int dp_play(struct iom_graph *gr, int x) __asm__("FUN_0806c058");

void *dp_stop_thread(void *arg) __asm__("FUN_08065d48");

void *dp_stop_thread(void *arg)
{
    nv_sync sync;
    struct iom_graph *gr = (struct iom_graph *)arg;

    TRACE(fmt_line, msg_gating);
    nv_dsp_wait_idle();
    TRACE(fmt_line, msg_post_gate);
    sleep(2);
    TRACE(fmt_line, msg_locking);
    dp_mutex_lock(gr->stop_mutex, msg_stop_mutex, src_file, 751);
    TRACE(fmt_line, msg_acquired);
    dp_mutex_lock(gr->stop_mutex, msg_stop_mutex, src_file, 753);
    dp_play(gr, 0);
    dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
    TRACE(fmt_line, msg_post_play);
    dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
    gr->stop_thread = -1;
    pthread_detach(pthread_self());
    return 0;
}
