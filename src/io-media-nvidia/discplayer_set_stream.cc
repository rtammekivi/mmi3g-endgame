/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN7nv_syncC1Ev=0x080634b0 _ZN7nv_syncD1Ev=0x08063508 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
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
    virtual int audio_change(int index, nv_sync *s);
    virtual int sp_change(int index, bool display, nv_sync *s);
    virtual int angle_change(int angle, nv_sync *s);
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
    char pad1[0x2c - 0x10];
    int audio_count;
    int x30;
    int sp_count;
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
    char clock[0xd0 - 0x84];
    int title;
    char pad1[0xf8 - 0xd4];
    unsigned char angles;
    char pad2[0x100 - 0xf9];
    unsigned char sp_max;
    char pad3[0x1f0 - 0x101];
    int pml_wait;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_pml_wait[] __asm__("s_0829e894");
extern const char msg_stop_mutex[] __asm__("s_0829eef4");
extern const char msg_set_angle[] __asm__("s_0829f29c");
extern const char msg_angle_range[] __asm__("s_0829f2c8");
extern const char fmt_angle_error[] __asm__("s_0829f2dc");
extern const char msg_set_audio_in[] __asm__("s_0829f2f4");
extern const char msg_audio_wait[] __asm__("s_0829f304");
extern const char fmt_set_audio_failed[] __asm__("s_0829f340");
extern const char msg_audio_range[] __asm__("s_0829f354");
extern const char msg_audio_not_playing[] __asm__("s_0829f378");
extern const char fmt_set_audio_out[] __asm__("s_0829f39c");
extern const char msg_set_subtitle_in[] __asm__("s_0829f3c8");
extern const char msg_dvd_not_playing[] __asm__("s_0829f3e0");
extern const char msg_subtitles_off[] __asm__("s_0829f3f4");
extern const char fmt_sp_change[] __asm__("s_0829f40c");
extern const char fmt_sp_failed[] __asm__("s_0829f47c");
extern const char msg_einval[] __asm__("s_0829f4e4");
extern const char msg_sp_wrong_title[] __asm__("s_0829f4f8");
extern const char msg_set_subtitle_out[] __asm__("s_0829f518");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
}
void graph_error(void *h, struct graph_err *e, const char *msg, ...) __asm__("FUN_0807c5e0");
int nvptr_null(void *p) __asm__("FUN_08077788");
int nvptr_get(void *p) __asm__("FUN_0807774c");
dp_player *nvptr_deref(void *p) __asm__("FUN_080776ec");
struct dp_nav *dp_nav(void *p) __asm__("FUN_08077c98");
int dp_block_wait(nv_sync *b, int v) __asm__("FUN_08077a20");
int dp_map_error(int hr) __asm__("FUN_08063e20");
const char *nv_error_string(int hr) __asm__("FUN_080bbbc0");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");

int discplayer_set_angle(struct iom_graph *g, int title, int angle) __asm__("FUN_08073524");
int discplayer_set_audio(struct iom_graph *g, int title, int index) __asm__("FUN_080738e8");
int discplayer_set_subtitle(struct iom_graph *g, int title, int index) __asm__("FUN_08073da4");

int discplayer_set_angle(struct iom_graph *g, int title, int angle)
{
    int hr;
    struct graph_err err;
    int r;

    r = 1;
    TRACEL(0, fmt_line, msg_set_angle);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2669);
    if (g->pml_wait) {
        err.code = 0x30003;
        graph_error(g->err_handle, &err, msg_pml_wait);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return -1;
    }
    if (nvptr_null(g->clock) || angle > g->angles) {
        err.code = 0x20001;
        err.a = 2;
        err.b = angle;
        graph_error(g->err_handle, &err, msg_angle_range);
        r = -1;
    } else {
        nv_sync s;
        dp_uop *uop = nvptr_deref(&dp_nav(g->clock)->player)->uop();
        hr = dp_block_wait(&s, uop->angle_change(angle, &s));
        if ((err.code = dp_map_error(hr)) != 0) {
            err.a = 0;
            err.b = 0;
            graph_error(g->err_handle, &err, fmt_angle_error, nv_error_string(hr));
        }
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    return r;
}

int discplayer_set_audio(struct iom_graph *g, int title, int index)
{
    int r;
    struct graph_err err;

    r = 0;
    err.a = 0;
    err.b = 0;
    TRACEL(0, fmt_line, msg_set_audio_in);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2706);
    if (g->pml_wait) {
        err.code = 0x30003;
        graph_error(g->err_handle, &err, msg_pml_wait);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return -1;
    }
    if (nvptr_get(g->clock)) {
        if (index < dp_nav(g->clock)->audio_count) {
            nv_sync s;
            int hr;
            dp_uop *uop = nvptr_deref(&dp_nav(g->clock)->player)->uop();
            TRACEL(1, fmt_line, msg_audio_wait);
            hr = dp_block_wait(&s, uop->audio_change(index, &s));
            if ((err.code = dp_map_error(hr)) != 0) {
                graph_error(g->err_handle, &err, fmt_set_audio_failed, nv_error_string(hr));
                r = -1;
            }
        } else {
            err.code = r = 0x80002;
            graph_error(g->err_handle, &err, msg_audio_range);
        }
    } else {
        err.code = r = 0x20002;
        graph_error(g->err_handle, &err, msg_audio_not_playing);
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    TRACEL(0, fmt_set_audio_out, r);
    return r;
}

int discplayer_set_subtitle(struct iom_graph *g, int title, int index)
{
    int r;
    int display;
    struct graph_err err;

    r = 0;
    display = 1;
    err.a = 0;
    err.b = 0;
    TRACEL(0, fmt_line, msg_set_subtitle_in);
    dp_mutex_lock(g->stop_mutex, msg_stop_mutex, src_file, 2750);
    if (!nvptr_get(g->clock)) {
        err.code = 0x20002;
        graph_error(g->err_handle, &err, msg_dvd_not_playing);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    }
    if (g->pml_wait) {
        err.code = 0x30003;
        graph_error(g->err_handle, &err, msg_pml_wait);
        dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
        return -1;
    }
    if (index < dp_nav(g->clock)->sp_count) {
        nv_sync s;
        dp_uop *uop = nvptr_deref(&dp_nav(g->clock)->player)->uop();
        if (index == -1 || index == 32) {
            index = 0;
            display = 0;
            TRACEL(0, fmt_line, msg_subtitles_off);
        }
        TRACEL(0, fmt_sp_change, index, display);
        dp_block_wait(&s, uop->sp_change(index, display, &s));
    } else {
        TRACEL(0, fmt_sp_failed, g->title, title, index, g->sp_max);
        TRACEL(0, fmt_line, msg_einval);
        err.code = 0x20001;
        graph_error(g->err_handle, &err, msg_sp_wrong_title);
        r = 22;
    }
    dp_mutex_unlock(g->stop_mutex, msg_stop_mutex);
    TRACEL(0, fmt_line, msg_set_subtitle_out);
    return r;
}

__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508");
