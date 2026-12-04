/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: memset=0x08045954 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c delay=0x08045a8c _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508\n.set _ZN7nv_sync4waitEi, FUN_08077a20");
__asm__(".set _ZN7DPlayerC1EP9iom_graph, FUN_080692a8");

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

struct nv_pair {
    int a;
    int b;
};

struct dp_event {
    int code;
    int x4;
    int x8;
    int xc;
};

struct discplayer {
    int x0;
    int x4;
    unsigned flags;
};

struct dp_nav {
    virtual void v0();
    virtual int stop(nv_sync *s);
    virtual void v2();
    virtual int resume(int pos, nv_sync *s);
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual int set_speed(int speed, nv_sync *s);
    virtual void v13(), v14(), v15(), v16(), v17(), v18(), v19(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27(), v28(), v29(), v30(), v31(), v32(), v33(), v34(), v35(), v36(), v37(), v38();
    virtual int ptt_play(int title, int chapter, nv_sync *s);
    virtual void v40(), v41(), v42(), v43(), v44(), v45(), v46(), v47(), v48();
    virtual int first_play(nv_sync *s);
};

struct dp_nav_src {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual dp_nav *get();
    virtual int set_video_conf(nv_pair &c);
};

struct iom_graph;
struct graph_ref;

struct DAudioEncoder {
    DAudioEncoder(graph_ref *g);
    virtual ~DAudioEncoder();
    int x4;
    int ok;
    int xc;
};

struct DPlayer {
    DPlayer(iom_graph *g);
    char pad[12];
    void *m_nav;
    char pad1[28 - 16];
    DAudioEncoder *m_ripper;
    char pad2[0xb0b0 - 32];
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
    int resume;
    char pad1[0x1a0 - 0xf4];
    char status[8];
    unsigned play_state;
    int speed;
    char pad2[0x230 - 0x1b0];
    char *rip_path;
    char pad3[0x248 - 0x234];
    int busy;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_event_mutex[] __asm__("s_0829cb8c");
extern const char msg_play_in[] __asm__("s_0829e06c");
extern const char str_api_called[] __asm__("s_0829e090");
extern const char str_internally_called[] __asm__("s_0829e0a4");
extern const char msg_already_playing[] __asm__("s_0829e0b8");
extern const char msg_new_player[] __asm__("s_0829e0dc");
extern const char msg_give_up_navcheck[] __asm__("s_0829e0fc");
extern const char msg_give_up_firstplay[] __asm__("s_0829e114");
extern const char msg_set_video_conf[] __asm__("s_0829e12c");
extern const char msg_video_conf_failed[] __asm__("s_0829e150");
extern const char msg_video_conf_abort[] __asm__("s_0829e170");
extern const char msg_aborting[] __asm__("s_0829e1b0");
extern const char msg_get_uop[] __asm__("s_0829e1dc");
extern const char msg_set_speed[] __asm__("s_0829e1f0");
extern const char msg_pre_ptt[] __asm__("s_0829e21c");
extern const char msg_post_ptt[] __asm__("s_0829e244");
extern const char msg_disable_routes[] __asm__("s_0829e254");
extern const char msg_new_ripper[] __asm__("s_0829e268");
extern const char msg_encode[] __asm__("s_0829e2a0");
extern const char msg_no_encoder[] __asm__("s_0829e2dc");
extern const char msg_leaving[] __asm__("s_0829e2f8");
extern const char msg_play_out[] __asm__("s_0829e314");
extern const char msg_play_result[] __asm__("s_0829e32c");
extern const char str_failed[] __asm__("s_0829e354");
extern const char str_success[] __asm__("s_0829e35c");

extern "C" {
namespace std {
int printf(const char *fmt, ...);
}
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
void *memset(void *d, int c, unsigned n) throw();
int pthread_create(int *t, void *attr, void *(*fn)(void *), void *arg);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int delay(unsigned ms);
}
using std::printf;
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int nv_add_drive(void) __asm__("FUN_08056144");
void *dp_stopit(void *arg) __asm__("FUN_0806e60c");
void *nvptr_get(void **p) __asm__("FUN_0807774c");
DPlayer *dp_player(void **p) __asm__("FUN_08077c98");
dp_nav_src *nvptr_deref(void **p) __asm__("FUN_080776ec");
void nvptr_reset(void **pp) __asm__("FUN_080777f8");
void *nvptr_assign(void **pp, void *q) __asm__("FUN_0807782a");
void nv_pair_init(struct nv_pair *p) throw() __asm__("FUN_0807786e");
int nv_failed(int r) throw() __asm__("FUN_0804f7ec");
int dp_map_error(unsigned hr) __asm__("FUN_08063e20");
void dp_send_error(struct iom_graph *p, struct dp_event *ev, int fatal) __asm__("FUN_08064470");
void graph_error(void *h, struct dp_event *e, const char *msg, ...) __asm__("FUN_0807c5e0");
const char *nv_strerror(int r) __asm__("FUN_080bbbc0");
void nv_io_enable(void *io, int update) __asm__("FUN_0804c6f8");
void nv_io_disable(void *io, int update) __asm__("FUN_0804c878");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
int dp_encode_start(DAudioEncoder *e, const char *path) __asm__("FUN_080646fc");
int dp_navcheck(struct iom_graph *gr) __asm__("FUN_0806a068");

int dp_play(struct iom_graph *gr, int x) __asm__("FUN_0806c058");

int dp_play(struct iom_graph *gr, int x)
{
    int r = 0;
    struct dp_event ev;
    nv_sync sync;
    int hr;
    int tries;
    dp_nav *n;
    int arg;

    memset(&ev, 0, 16);
    TRACE0(msg_play_in);
    TRACE(fmt_line, x ? str_api_called : str_internally_called);
    if (gr->play_state > 1) {
        TRACE(fmt_line, msg_already_playing);
        return r;
    }
    gr->state &= ~0x300;
    TRACE(fmt_line, msg_new_player);
    nv_add_drive();
    nvptr_assign(&gr->player, new DPlayer(gr));
    pthread_create(&gr->x34, 0, dp_stopit, gr);
    if (nvptr_get(&gr->player) && (r = dp_navcheck(gr)) == 0) {
        tries = 0;
        n = nvptr_deref(&dp_player(&gr->player)->m_nav)->get();
        nv_io_enable(gr->io, 1);
        if (gr->resume) {
            arg = gr->resume;
            gr->busy++;
            hr = sync.wait(n->resume(arg, &sync));
            if (nv_failed(hr)) {
                for (;;) {
                    hr = sync.wait(n->stop(&sync));
                    if (hr != (int)0x80000012)
                        break;
                    delay(250);
                }
                nvptr_reset(&gr->player);
                nvptr_assign(&gr->player, new DPlayer(gr));
                gr->state &= ~0x80;
                pthread_mutex_lock(gr->gr_mutex);
                gr->busy--;
                pthread_mutex_unlock(gr->gr_mutex);
                if ((r = dp_navcheck(gr)) != 0) {
                    ev.code = r;
                    printf(msg_give_up_navcheck, ev.code);
                    dp_send_error(gr, &ev, 1);
                    return r;
                }
                n = nvptr_deref(&dp_player(&gr->player)->m_nav)->get();
                hr = sync.wait(n->resume(arg, &sync));
            } else {
                pthread_mutex_lock(gr->gr_mutex);
                gr->busy--;
                pthread_mutex_unlock(gr->gr_mutex);
            }
        } else {
            gr->busy++;
            hr = sync.wait(n->first_play(&sync));
            pthread_mutex_lock(gr->gr_mutex);
            gr->busy--;
            pthread_mutex_unlock(gr->gr_mutex);
            if (nv_failed(hr)) {
                gr->state &= ~0x80;
                hr = sync.wait(n->first_play(&sync));
            }
        }
        if (nv_failed(hr)) {
            hr = sync.wait(n->first_play(&sync));
            if (nv_failed(hr)) {
                ev.code = dp_map_error(hr);
                printf(msg_give_up_firstplay, ev.code);
                dp_send_error(gr, &ev, 1);
                return ev.code;
            }
        }
        gr->state &= ~32;
        tries = 0;
        nv_pair conf;
        nv_pair_init(&conf);
        conf.a = 0;
        TRACE(fmt_line, msg_set_video_conf);
        hr = nvptr_deref(&dp_player(&gr->player)->m_nav)->set_video_conf(conf);
        if (nv_failed(hr)) {
            for (;;) {
                hr = sync.wait(n->stop(&sync));
                if (hr != (int)0x80000012)
                    break;
                delay(250);
            }
            nvptr_reset(&gr->player);
            nvptr_assign(&gr->player, 0);
            ev.code = dp_map_error(hr);
            if (x)
                graph_error(gr->err_handle, &ev, msg_video_conf_failed, nv_strerror(hr));
            TRACE(fmt_line, msg_video_conf_abort);
            TRACE(msg_aborting, ev.code);
            return ev.code;
        }
        TRACE(fmt_line, msg_get_uop);
        if (gr->speed != 1000) {
            arg = (gr->speed / 1000 << 16) + ((gr->speed % 1000 << 16) / 1000 & 0xffff);
            TRACE(msg_set_speed, arg);
            sync.wait(n->set_speed(arg, &sync));
        }
        if (!(gr->state & 0x100))
            gr->play_state = 4;
        nv_emit(gr->owner, 4, gr->status, 24);
        if ((gr->cl->flags & 2) && gr->title && gr->chapter) {
            TRACE(msg_pre_ptt, gr->title, gr->chapter);
            sync.wait(n->ptt_play(gr->title, gr->chapter, &sync));
            gr->ptt_title = gr->title;
            gr->ptt_chapter = gr->chapter;
            gr->state |= 4;
            TRACE(fmt_line, msg_post_ptt);
        }
        if (gr->state & 0xc0000000) {
            TRACE(fmt_line, msg_disable_routes);
            nv_io_disable(gr->io, 1);
            TRACE(fmt_line, msg_new_ripper);
            dp_player(&gr->player)->m_ripper = new DAudioEncoder((graph_ref *)gr);
            if (dp_player(&gr->player)->m_ripper->ok) {
                TRACE(msg_encode, gr->rip_path);
                hr = dp_encode_start(dp_player(&gr->player)->m_ripper, gr->rip_path);
            } else {
                delete dp_player(&gr->player)->m_ripper;
                dp_player(&gr->player)->m_ripper = 0;
                gr->state &= 0x3fffffff;
                dp_mutex_lock(gr->event_mutex, msg_event_mutex, src_file, 1725);
                nv_emit(gr->owner, 1, &gr->track, 8);
                nv_emit(gr->owner, 5, &gr->track, 8);
                ev.code = 0x80002;
                if (x)
                    graph_error(gr->err_handle, &ev, msg_no_encoder);
                dp_mutex_unlock(gr->event_mutex, msg_event_mutex);
                TRACE(fmt_line, msg_leaving);
                n->stop(0);
                nvptr_reset(&gr->player);
                nvptr_assign(&gr->player, 0);
                TRACE(fmt_line, msg_play_out);
                return ev.code;
            }
        }
    } else {
        nvptr_reset(&gr->player);
        nvptr_assign(&gr->player, 0);
    }
    TRACE(msg_play_result, r ? str_failed : str_success);
    TRACE(fmt_line, msg_play_out);
    return r;
}
