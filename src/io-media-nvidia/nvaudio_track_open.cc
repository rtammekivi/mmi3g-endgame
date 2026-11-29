/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN7nv_syncC1Ev=0x080634b0 _ZN7nv_syncD1Ev=0x08063508 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807c4)

#define TRACE(lvl, fmt, ...) \
    if (DBG->verbose > (lvl)) \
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

struct nvm_video {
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
    virtual int play_start();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual int set_speed(float s);
    virtual int set_position(long long t);
};

struct nvm_audio {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int play_start();
    virtual void v10();
    virtual int set_speed(float s);
    virtual int set_position(long long t);
};

struct nvm_cdda {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int play_start();
    virtual void v10();
    virtual void v11();
    virtual int set_speed(float s);
    virtual void v13();
    virtual int set_position(long long t);
};

struct nv_graph {
    char pad[20];
    struct nvm_audio *audio;
    struct nvm_video *video;
    struct nvm_cdda *cdda;
};

struct nv_event {
    int code;
    int x4;
    int x8;
    int xc;
};

struct video_status {
    int x0;
    int x4;
    int x8;
};

struct nv_src {
    char pad[8];
    int state;
    int prio;
};

struct mixer_io {
    long long ptm;
};

struct pos_info {
    int valid;
    char pad[20 - 4];
    int speed;
    char pad2[36 - 24];
    long long start;
    long long len;
    char rest[64 - 52];
};

struct track_info {
    char pad[4];
    long long x4;
    char pad1[20 - 12];
    char *next_path;
    char pad2[28 - 24];
    void *x28;
    char pad3[44 - 32];
    unsigned flags;
    char rest[64 - 48];
};

struct nv_track {
    void *owner;
    struct nv_src *src;
    char pad0[12 - 8];
    void *mm;
    char pad1[28 - 16];
    char gr_mutex[8];
    char pad2[44 - 36];
    char bt_mutex[8];
    char bt_cond[8];
    char pad3[68 - 60];
    int copy_thread;
    int thread;
    char pad4[80 - 76];
    int count;
    char pad5[88 - 84];
    struct mixer_io io;
    char pad6[100 - 96];
    unsigned state;
    void *output;
    char pad7[112 - 108];
    struct nv_graph *graph;
    char pad8[0x7c - 116];
    struct pos_info pos;
    struct track_info a;
    struct track_info b;
    char pad9[0x7d3 - 0x13c];
    unsigned char prot;
    char pad10[0xef0 - 0x7d4];
    unsigned ev_flags;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_bt_mutex[] __asm__("s_082985f8");
extern const char msg_gr_mutex[] __asm__("s_08298f58");
extern const char msg_meta[] __asm__("s_082995c0");
extern const char msg_play[] __asm__("s_08299c54");
extern const char msg_playing[] __asm__("s_08299c64");
extern const char msg_no_input[] __asm__("s_08299c74");
extern const char msg_copying[] __asm__("s_08299ca4");
extern const char msg_need_targets[] __asm__("s_08299cb4");
extern const char msg_no_copier[] __asm__("s_08299cdc");
extern const char msg_copy_launched[] __asm__("s_08299cf4");
extern const char msg_no_output[] __asm__("s_08299d48");
extern const char msg_play4[] __asm__("s_08299d64");
extern const char msg_bt_start[] __asm__("s_08299d6c");
extern const char msg_mmstart_failed[] __asm__("s_08299d80");
extern const char msg_mmstart[] __asm__("s_08299d90");
extern const char msg_play41[] __asm__("s_08299da8");
extern const char msg_protected[] __asm__("s_08299df0");
extern const char msg_play_protected[] __asm__("s_08299e04");
extern const char msg_play5[] __asm__("s_08299e2c");
extern const char msg_play6[] __asm__("s_08299e34");
extern const char msg_play_failed[] __asm__("s_08299e4c");
extern const char msg_eof[] __asm__("s_08299e58");
extern const char msg_play7[] __asm__("s_08299eac");
extern const char msg_video_start[] __asm__("s_08299eb4");
extern const char msg_speed_neg[] __asm__("s_08299ed4");
extern const char msg_wrap[] __asm__("s_08299f10");
extern const char msg_wrap_failed[] __asm__("s_08299f4c");
extern const char msg_seek[] __asm__("s_08299f88");
extern const char msg_audio_start[] __asm__("s_08299fa0");
extern const char msg_wrap_ok[] __asm__("s_08299fc0");
extern const char msg_cdda_start[] __asm__("s_08299ff8");
extern const char msg_wrap_ok2[] __asm__("s_0829a010");
extern const char msg_start_failed[] __asm__("s_0829a048");
extern const char msg_bad_type[] __asm__("s_0829a064");
extern const char msg_play_end[] __asm__("s_0829a08c");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n) throw();
void free(void *p);
int *__get_errno_ptr(void) __attribute__((__const__));
int pthread_create(int *t, const void *attr, void *(*fn)(void *), void *arg);
int pthread_cond_signal(void *c);
int MmStart(void *mm, int a, int b);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
void nv_io_enable(struct mixer_io *io, int update) __asm__("FUN_0804c6f8");
void nv_io_disable(struct mixer_io *io, int update) __asm__("FUN_0804c878");
void graph_set_error(void *c, int err, const char *msg) __asm__("FUN_08056080");
void nv_track_next(struct nv_track *t) __asm__("FUN_08058a44");
void nv_dsp_wait_idle(void) __asm__("FUN_0804fce8");
int nv_track_load_info(struct nv_track *t, const char *path, void *m, void *f, void *cc) __asm__("FUN_08061afc");
int nv_check_path(struct nv_track *t, int err) __asm__("FUN_08054394");
int nv_track_video_status(struct nv_track *t, struct video_status *out, int report) __asm__("FUN_08061298");
int nv_failed(int r) throw() __asm__("FUN_0804f7ec");
int nv_succeeded(int r) __asm__("FUN_0804f7d4");
int nv_set_speed(void *x, int speed) __asm__("FUN_08058908");
int nv_map_error(struct nv_track *t, int err) __asm__("FUN_08054744");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
void nvaudio_emit_status(struct nv_track *t) __asm__("FUN_08050a24");
int nv_track_flush(struct nv_track *t, int all) __asm__("FUN_0805b6d0");
void *nv_copier(void *arg) __asm__("FUN_08056620");
void *nv_track_thread(void *arg) __asm__("FUN_0805c98c");
int nv_track_prepare(struct nv_track *t, int x) __asm__("FUN_0805eaf8");
int nv_track_route(struct nv_track *t, int x) __asm__("FUN_08058e10");

int nv_track_open(struct nv_track *t, int x) __asm__("FUN_08059164");

#include "a2dp_avrcp.h"

int nv_track_open(struct nv_track *t, int x)
{
    int hr;
    nv_sync sync;
    struct nv_event ev;
    int e = 0;
    int r;
    struct video_status vs;
    int i;
    long long st;

    TRACE(0, fmt_s, msg_play);
    memset(&ev, 0, 16);
    nv_io_enable(&t->io, 0);
    if ((t->b.flags & 0x200) || (x == 0 && (t->b.flags & 8) && t->count <= 1)) {
        nv_io_disable(&t->io, 0);
        return 0;
    }
    if (t->graph->audio || t->graph->video || t->graph->cdda) {
        if (x)
            graph_set_error(t, 0x20002, msg_playing);
        return -1;
    }
    if (t->a.next_path == 0) {
        if (x)
            graph_set_error(t, 0x20002, msg_no_input);
        nv_io_disable(&t->io, 0);
        return -1;
    }
    nv_dsp_wait_idle();
    if (t->b.flags & 0x80) {
        if (t->a.x28 == 0 || (t->a.flags & 0x100)) {
            if (x)
                graph_set_error(t, 0x20002, (t->a.flags & 0x100) ? msg_copying : msg_need_targets);
            return -1;
        }
        t->b.flags |= 0x100;
        nv_lock(t->gr_mutex, msg_gr_mutex, src_file, 1977);
        nv_track_next(t);
        if (pthread_create(&t->copy_thread, 0, nv_copier, t) != 0) {
            t->a.flags &= ~0x100;
            if (x)
                graph_set_error(t, *__get_errno_ptr(), msg_no_copier);
            nv_unlock(t->gr_mutex, msg_gr_mutex);
            return -1;
        }
        t->count = t->pos.speed == 0 ? 2 : 4;
        nvaudio_emit_status(t);
        nv_unlock(t->gr_mutex, msg_gr_mutex);
        TRACE(0, msg_copy_launched, t->copy_thread, t->src->prio);
        return 0;
    }
    if (t->output == 0) {
        if (x)
            graph_set_error(t, 0x20002, msg_no_output);
        nv_io_disable(&t->io, 0);
        return -1;
    }
    TRACE(0, fmt_s, msg_play4);
    if (t->src->state == 2 && (t->a.flags & 0x1000) == 0) {
        TRACE(0, fmt_s, msg_bt_start);
        r = AVRCP(t)->open ? 0 : MmStart(t->mm, 0, 0);
        if (r != 0) {
            TRACE(0, fmt_s, msg_mmstart_failed);
            nv_io_disable(&t->io, 0);
            return -1;
        }
        t->b.flags |= 0x1000;
        TRACE(0, fmt_s, msg_mmstart);
        if (AVRCP(t)->open || t->pos.speed == 0 || (r = nv_set_speed(t->mm, t->pos.speed)) == 0) {
            nvaudio_emit_status(t);
            nv_lock(t->bt_mutex, msg_bt_mutex, src_file, 2013);
            pthread_cond_signal(t->bt_cond);
            nv_unlock(t->bt_mutex, msg_bt_mutex);
        }
    }
    if (t->ev_flags & 2) {
        TRACE(0, fmt_s, msg_play41);
        if (t->b.flags & 0x10e4) {
            t->b.flags |= 0x100000;
        } else if (nv_track_load_info(t, t->a.next_path, (char *)t + 0x12c, (char *)t + 0x184, (char *)t + 0x7a0) == 0) {
            TRACE(0, msg_meta, t->io.ptm, t->a.next_path);
            if (t->prot) {
                if (x) {
                    nv_track_next(t);
                    graph_set_error(t, nv_check_path(t, 0x40003), msg_protected);
                } else {
                    nv_track_next(t);
                    ev.code = nv_check_path(t, 0x40003);
                    t->count = 1;
                    nv_emit(t->owner, 8, &ev, 16);
                }
                nv_io_disable(&t->io, 0);
                TRACE(0, fmt_s, msg_play_protected);
                return -1;
            }
        }
    }
    TRACE(0, fmt_s, msg_play5);
    t->state &= ~26;
    if (AVRCP(t)->open && AVRCP(t)->mdev)
        mdev_set_speed(AVRCP(t)->mdev, ((struct avrcp_graph *)t)->next_speed);
    e = nv_track_prepare(t, x);
    if (e != 0) {
        TRACE(0, fmt_s, msg_play6);
        if (x) {
            nv_track_next(t);
            graph_set_error(t, nv_check_path(t, e), msg_play_failed);
        } else {
            nv_track_next(t);
            ev.code = nv_check_path(t, 0x40002);
            nv_emit(t->owner, 8, &ev, 16);
        }
        free(t->a.next_path);
        t->a.next_path = 0;
        nv_track_flush(t, x);
        return -1;
    }
    TRACE(0, fmt_s, msg_eof);
    t->a.flags &= ~2;
    TRACE(0, fmt_s, msg_play7);
    pthread_create(&t->thread, 0, nv_track_thread, t);
    if ((t->b.flags & 96) && nv_track_route(t, x) == -1)
        return -1;
    nv_io_enable(&t->io, 1);
    if (t->graph->video) {
        TRACE(0, fmt_s, msg_video_start);
        hr = t->graph->video->play_start();
        if (nv_succeeded(hr)) {
            if (t->a.x4 == 0 && t->pos.speed < 0) {
                t->a.x4 = t->pos.len;
                TRACE(0, fmt_s, msg_speed_neg);
            }
            if (t->a.x4 != 0) {
                r = 0;
                i = 2000;
                hr = t->graph->video->set_speed(0.0f);
                do {
                    st = (t->pos.len - i) * 90;
                    if (r > 4)
                        st >>= 1;
                    if (r > 3)
                        st >>= 1;
                    TRACE(0, msg_wrap, st / 90, t->pos.speed);
                    hr = t->graph->video->set_position(st);
                    i += 5000;
                } while (nv_failed(hr) && r++ <= 4);
                if (nv_failed(hr)) {
                    TRACE(0, msg_wrap_failed, t->pos.len - i);
                    if (x) {
                        graph_set_error(t, 0x50001, msg_seek);
                    } else {
                        nv_track_next(t);
                        memset(&ev, 0, 16);
                        ev.code = nv_map_error(t, hr);
                        nv_emit(t->owner, 8, &ev, 16);
                    }
                    free(t->a.next_path);
                    t->a.next_path = 0;
                    nv_track_flush(t, x);
                    return -1;
                }
                t->pos.start = t->pos.len - i;
            }
            hr = t->graph->video->set_speed(t->pos.speed / 1000.0);
            t->count = t->pos.speed == 0 ? 2 : 4;
            if (nv_track_video_status(t, &vs, 0) == 0)
                nv_emit(t->owner, 12, &vs, 12);
        }
    } else if (t->graph->audio) {
        TRACE(0, fmt_s, msg_audio_start);
        hr = t->graph->audio->play_start();
        if (nv_succeeded(hr) && t->mm == 0) {
            if (t->a.x4 == 0 && t->pos.speed < 0) {
                t->a.x4 = t->pos.len;
                TRACE(0, fmt_s, msg_speed_neg);
            }
            if (t->a.x4 != 0) {
                t->graph->audio->set_speed(0.0f);
                i = 0;
                r = 2000;
                do {
                    st = (t->pos.len - r) * 90;
                    if (i > 4)
                        st >>= 1;
                    if (i > 3)
                        st >>= 1;
                    TRACE(0, msg_wrap, st / 90, t->pos.speed);
                    hr = t->graph->audio->set_position(st);
                    r += 5000;
                } while (nv_failed(hr) && i++ <= 4);
                if (nv_failed(hr)) {
                    TRACE(0, msg_wrap_failed, t->pos.len - r);
                    if (x) {
                        graph_set_error(t, 0x50001, msg_seek);
                    } else {
                        nv_track_next(t);
                        memset(&ev, 0, 16);
                        ev.code = nv_map_error(t, hr);
                        nv_emit(t->owner, 8, &ev, 16);
                    }
                    free(t->a.next_path);
                    t->a.next_path = 0;
                    nv_track_flush(t, x);
                    return -1;
                }
                t->pos.start = t->pos.len - r;
                TRACE(0, msg_wrap_ok, t->pos.len - r);
            }
            hr = t->graph->audio->set_speed(t->pos.speed / 1000.0);
        } else if (nv_succeeded(hr))
            t->graph->audio->set_speed(1.0f);
    } else if (t->graph->cdda) {
        TRACE(0, fmt_s, msg_cdda_start);
        hr = t->graph->cdda->play_start();
        if (nv_succeeded(hr)) {
            if (t->a.x4 == 0 && t->pos.speed < 0) {
                t->a.x4 = t->pos.len;
                TRACE(0, fmt_s, msg_speed_neg);
            }
            if (t->a.x4 != 0) {
                t->graph->cdda->set_speed(0.0f);
                i = 0;
                r = 2000;
                do {
                    st = (t->pos.len - r) * 90;
                    if (i > 4)
                        st >>= 1;
                    if (i > 3)
                        st >>= 1;
                    TRACE(0, msg_wrap, st / 90, t->pos.speed);
                    hr = t->graph->cdda->set_position(st);
                    r += 5000;
                } while (nv_failed(hr) && i++ <= 4);
                if (nv_failed(hr)) {
                    if (x) {
                        graph_set_error(t, nv_check_path(t, 0x50001), msg_seek);
                    } else {
                        nv_track_next(t);
                        memset(&ev, 0, 16);
                        ev.code = nv_map_error(t, hr);
                        nv_emit(t->owner, 8, &ev, 16);
                    }
                    free(t->a.next_path);
                    t->a.next_path = 0;
                    TRACE(0, msg_wrap_failed, t->pos.len - r);
                    nv_track_flush(t, x);
                    return -1;
                }
                t->pos.start = t->pos.len - r;
                TRACE(0, msg_wrap_ok2, t->pos.len - r);
            }
            hr = t->graph->cdda->set_speed(t->pos.speed / 1000.0);
        }
    }
    if (nv_failed(hr)) {
        TRACE(0, fmt_s, msg_start_failed);
        free(t->a.next_path);
        t->a.next_path = 0;
        nv_track_flush(t, x);
        if (x)
            graph_set_error(t, nv_map_error(0, hr), msg_bad_type);
        return -1;
    }
    t->count = t->pos.speed == 0 ? 2 : 4;
    nv_track_next(t);
    nvaudio_emit_status(t);
    TRACE(0, fmt_s, msg_play_end);
    return 0;
}

__asm__(".set _ZN7nv_syncC1Ev, FUN_080634b0\n.set _ZN7nv_syncD1Ev, FUN_08063508");
