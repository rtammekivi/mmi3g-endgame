/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: pthread_cond_signal=0x08045024 delay=0x08045a8c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508\n.set _ZN7nv_sync4waitEi, FUN_08077a20");

struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE0(fmt) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self()); \
    else \
        DBG->verbose = DBG->verbose

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct nv_sync {
    nv_sync();
    ~nv_sync();
    int wait(int hr);
    int x0;
    char mutex[8];
    char cond[8];
};

struct discplayer {
    int x0;
    int x4;
    unsigned flags;
};

struct dp_nav {
    virtual void v0();
    virtual int stop(nv_sync *s);
    virtual void v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12(), v13(), v14(), v15(), v16(), v17(), v18(), v19(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27(), v28(), v29(), v30(), v31(), v32(), v33(), v34(), v35(), v36(), v37(), v38();
    virtual int ptt_play(int title, int chapter, nv_sync *s);
};

struct dp_nav_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual dp_nav *get();
};

struct DAudioEncoder {
    virtual ~DAudioEncoder();
};

struct DPlayer {
    char pad[12];
    void *m_nav;
    char pad1[28 - 16];
    DAudioEncoder *m_ripper;
};

struct render_mgr {
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12(), v13();
    virtual int set_zoom_rect(int autoscale, int sx, int sy, int sw, int sh, int dx, int dy, int dw, int dh);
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
    char cond[8];
    struct discplayer *cl;
    char *name;
    int x4c;
    char io[0x68 - 0x50];
    int volume;
    int x6c;
    int x70;
    int x74;
    int x78;
    unsigned state;
    int x80;
    void *player;
    char pad0[0xd0 - 0x88];
    int title;
    int chapter;
    char pad01[0xe8 - 0xd8];
    int ptt_title;
    int ptt_chapter;
    char pad1[0x1a0 - 0xf0];
    char status[8];
    unsigned play_state;
    char pad2[0x224 - 0x1ac];
    int autoscale;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_stop_mutex[] __asm__("s_0829cae4");
extern const char msg_event_mutex[] __asm__("s_0829cb8c");
extern const char msg_pml_mutex[] __asm__("s_0829c8dc");
extern const char msg_stop_in[] __asm__("s_0829e364");
extern const char msg_api_stop[] __asm__("s_0829e378");
extern const char msg_callback_stop[] __asm__("s_0829e3b0");
extern const char msg_api_thread[] __asm__("s_0829e3e8");
extern const char msg_cond[] __asm__("s_0829e404");
extern const char msg_encoder_stopped[] __asm__("s_0829e410");
extern const char msg_shutting_ripper[] __asm__("s_0829e428");
extern const char msg_ripper_stopped[] __asm__("s_0829e440");
extern const char msg_auto_ptt[] __asm__("s_0829e450");
extern const char msg_auto_stop_out[] __asm__("s_0829e488");
extern const char msg_release_api[] __asm__("s_0829e4a4");
extern const char msg_uop_close[] __asm__("s_0829e4c0");
extern const char msg_iom_event[] __asm__("s_0829e4dc");
extern const char msg_autoscale[] __asm__("s_0829e50c");
extern const char msg_stop_out[] __asm__("s_0829e530");
extern char pml_mutex[] __asm__("d_08380788");
extern char pml_cond[] __asm__("d_08380790");
extern struct render_mgr *render_mgr __asm__("d_083806f4");

extern "C" {
namespace std {
int printf(const char *fmt, ...);
}
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int pthread_cond_signal(void *c);
int delay(unsigned ms);
}
using std::printf;
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int dp_cond_wait(void *c, const char *cname, void *m, const char *mname) __asm__("FUN_0807743c");
int nvptr_null(void **p) __asm__("FUN_08077788");
DPlayer *dp_player(void **p) __asm__("FUN_08077c98");
dp_nav_src *nvptr_deref(void **p) __asm__("FUN_080776ec");
void nvptr_reset(void **pp) __asm__("FUN_080777f8");
void *nvptr_assign(void **pp, void *q) __asm__("FUN_0807782a");
void nv_io_disable(void *io, int update) __asm__("FUN_0804c878");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
void nv_tracks_update(void) __asm__("FUN_08056448");
void dp_request_pause(struct iom_graph *g) __asm__("FUN_0806efac");
void dp_encode_stop(DAudioEncoder *e) __asm__("FUN_08064c1c");

int dp_shutdown(struct iom_graph *gr, int x) __asm__("FUN_0806d8f8");

int dp_shutdown(struct iom_graph *gr, int x)
{
    int hr;
    dp_nav *n;

    TRACE(fmt_line, msg_stop_in);
    if (nvptr_null(&gr->player)) {
        if (!(gr->state & 0x200)) {
            gr->play_state = 1;
            gr->state |= 0x200;
            nv_emit(gr->owner, 4, gr->status, 24);
        }
        return 0;
    }
    if (x) {
        TRACE(fmt_line, msg_api_stop);
        dp_request_pause(gr);
    } else {
        TRACE(fmt_line, msg_callback_stop);
    }
    dp_mutex_lock(pml_mutex, msg_pml_mutex, src_file, 1830);
    pthread_cond_signal(pml_cond);
    dp_mutex_unlock(pml_mutex, msg_pml_mutex);
    nv_tracks_update();
    n = nvptr_deref(&dp_player(&gr->player)->m_nav)->get();
    nv_sync sync;
    if (dp_player(&gr->player)->m_ripper && (gr->state & 0xc0000000)) {
        nv_io_disable(gr->io, 1);
        if (x) {
            TRACE(fmt_line, msg_api_thread);
            dp_mutex_unlock(gr->stop_mutex, msg_stop_mutex);
            dp_mutex_lock(gr->event_mutex, msg_event_mutex, src_file, 1842);
            gr->state |= 16;
            while (!(gr->state & 8))
                dp_cond_wait(gr->cond, msg_cond, gr->event_mutex, msg_event_mutex);
            gr->state &= ~8;
            dp_mutex_unlock(gr->event_mutex, msg_event_mutex);
            dp_mutex_lock(gr->stop_mutex, msg_stop_mutex, src_file, 1848);
            TRACE(fmt_line, msg_encoder_stopped);
            return 0;
        } else {
            TRACE(fmt_line, msg_shutting_ripper);
            dp_encode_stop(dp_player(&gr->player)->m_ripper);
            TRACE(fmt_line, msg_ripper_stopped);
            delete dp_player(&gr->player)->m_ripper;
            dp_player(&gr->player)->m_ripper = 0;
        }
    } else if ((gr->state & 4) && !x && gr->title && gr->chapter) {
        if (gr->ptt_title != gr->title || gr->ptt_chapter != gr->chapter) {
            TRACE(msg_auto_ptt, gr->title, gr->chapter);
            sync.wait(n->ptt_play(gr->title, gr->chapter, &sync));
            dp_mutex_lock(gr->event_mutex, msg_event_mutex, src_file, 1862);
            nv_emit(gr->owner, 3, &gr->track, 8);
            dp_mutex_unlock(gr->event_mutex, msg_event_mutex);
            TRACE(fmt_line, msg_auto_stop_out);
            return 0;
        } else {
            dp_mutex_lock(gr->event_mutex, msg_event_mutex, src_file, 1869);
            nv_emit(gr->owner, 5, 0, 0);
            dp_mutex_unlock(gr->event_mutex, msg_event_mutex);
        }
    }
    if ((gr->state & 0xc0000000) && !x) {
        TRACE(fmt_line, msg_release_api);
        gr->state |= 8;
        pthread_cond_signal(gr->cond);
    }
    gr->state &= ~6;
    TRACE(fmt_line, msg_uop_close);
    while (1) {
        hr = sync.wait(n->stop(&sync));
        if (hr != (int)0x80000012)
            break;
        delay(250);
    }
    nv_io_disable(gr->io, 1);
    nvptr_reset(&gr->player);
    nvptr_assign(&gr->player, 0);
    gr->play_state = 1;
    gr->state &= ~0x100;
    TRACE(fmt_line, msg_iom_event);
    gr->state |= 0x200;
    nv_emit(gr->owner, 4, 0, 0);
    if (!(gr->autoscale & 1)) {
        TRACE0(msg_autoscale);
        render_mgr->set_zoom_rect(1, 0, 0, 0, 0, 0, 0, 0, 0);
        gr->autoscale |= 1;
    }
    TRACE(fmt_line, msg_stop_out);
    return 0;
}
