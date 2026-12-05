/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN6NvHmsfC1Ex=0x08112e20 delay=0x08045a8c pthread_detach=0x0804545c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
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

struct NvHmsf {
    unsigned char h;
    unsigned char m;
    unsigned char s;
    unsigned char f;
    NvHmsf(long long t);
};

struct dp_uop {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual int title_time_play(int title, const NvHmsf &t, nv_sync *s);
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
    int x8;
    int xc;
    void *owner;
    int x14;
    char gr_mutex[8];
    char event_mutex[8];
    char stop_mutex[8];
    char pad[56 - 48];
    int rewind_thread;
    char pad1[0x84 - 60];
    char clock[0xd0 - 0x84];
    int title;
    int chapter;
    long long pos;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_ipod_rewind[] __asm__("s_0829cc44");
extern const char fmt_seek[] __asm__("s_0829cca4");
extern const char fmt_title_time_play[] __asm__("s_0829ccdc");
extern const char msg_ipod_rewind_end[] __asm__("s_0829cd48");

extern "C" {
namespace std {
int printf(const char *fmt, ...);
}
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int pthread_detach(int t);
int delay(unsigned ms);
}
using std::printf;
int nvptr_get(void *p) __asm__("FUN_0807774c");
dp_player *nvptr_deref(void *p) __asm__("FUN_080776ec");
struct dp_nav *dp_nav(void *p) __asm__("FUN_08077c98");
int dp_block_wait(nv_sync *b, int v) __asm__("FUN_08077a20");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int dp_command(struct iom_graph *g, void *cmd, int wait) __asm__("FUN_0806f260");
int dp_play_chapter(struct iom_graph *g, int title, int chapter, int wait, unsigned long long pos) __asm__("FUN_08072288");

void *dp_ipod_rewind(void *arg) __asm__("FUN_080663f4");

void *dp_ipod_rewind(void *arg)
{
    int r;
    struct iom_graph *gr = (struct iom_graph *)arg;
    dp_uop *uop = nvptr_deref(&dp_nav(gr->clock)->player)->uop();
    nv_sync sync;

    TRACE(fmt_line, msg_ipod_rewind);
    dp_mutex_lock(gr->stop_mutex, msg_stop_mutex, src_file, 797);
    if (nvptr_get(gr->clock)) {
        dp_command(gr, (void *)1000, 0);
        if (gr->title && gr->chapter) {
            dp_play_chapter(gr, gr->title, gr->chapter, 0, 0);
            TRACE(fmt_seek, gr->title, gr->chapter);
        } else {
            r = dp_block_wait(&sync, uop->title_time_play(gr->title, NvHmsf(gr->pos), &sync));
            TRACE(fmt_title_time_play, gr->title, gr->pos);
        }
        delay(50);
    }
    gr->rewind_thread = -1;
    dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
    pthread_detach(pthread_self());
    TRACE(fmt_line, msg_ipod_rewind_end);
    return 0;
}
