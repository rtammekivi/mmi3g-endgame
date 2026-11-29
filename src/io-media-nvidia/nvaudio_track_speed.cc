/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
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
    virtual void v10();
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
    virtual void v9();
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
    virtual void v9();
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

struct pos_info {
    int valid;
    char pad[20 - 4];
    int speed;
    char pad2[36 - 24];
    unsigned long long len;
    char rest[64 - 44];
};

struct track_info {
    char pad[44];
    unsigned flags;
    char rest[64 - 48];
};

struct nv_track {
    void *owner;
    char pad[12 - 4];
    void *mm;
    char pad0[20 - 16];
    char ptm_mutex[8];
    char file_mutex[8];
    char pad1[80 - 36];
    int count;
    char pad2[112 - 84];
    struct nv_graph *graph;
    char pad3[0x7c - 116];
    struct pos_info pos;
    struct track_info a;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_ptm_mutex[] __asm__("s_082985e8");
extern const char msg_file_mutex[] __asm__("s_08298f58");
extern const char msg_speed[] __asm__("s_0829ae94");
extern const char msg_speed_apply[] __asm__("s_0829aec4");
extern const char msg_speed_video[] __asm__("s_0829aed8");
extern const char msg_speed_audio[] __asm__("s_0829aef8");
extern const char msg_speed_seek[] __asm__("s_0829af18");
extern const char msg_speed_seek_failed[] __asm__("s_0829af34");
extern const char msg_speed_cdda[] __asm__("s_0829af68");
extern const char msg_speed_same[] __asm__("s_0829af80");
extern const char msg_speed_set[] __asm__("s_0829afb4");
extern const char msg_speed_end[] __asm__("s_0829afe4");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
int nv_failed(int r) __asm__("FUN_0804f7ec");
int nv_set_speed(void *x, int speed) __asm__("FUN_08058908");
int nv_track_open(struct nv_track *t, int x) __asm__("FUN_08059164");
const char *nv_error_string(int hr) __asm__("FUN_080bbbc0");
int nv_map_error(struct nv_track *t, int err) __asm__("FUN_08054744");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
void nv_track_close(struct nv_track *t) __asm__("FUN_0805d2b8");
void nvaudio_emit_status(struct nv_track *t) __asm__("FUN_08050a24");

int nv_track_set_speed(struct nv_track *t, int speed, int apply) __asm__("FUN_0805fc80");

#include "a2dp_avrcp.h"

int nv_track_set_speed(struct nv_track *t, int speed, int apply)
{
    int ret = 0;
    int hr = 0;
    struct nv_event ev;
    long long st;
    struct avrcp *v = AVRCP(t);
    struct avrcp_graph *g = (struct avrcp_graph *)t;
    int old;

    memset(&ev, 0, 16);
    TRACE(0, msg_speed, speed);
    nv_lock(t->ptm_mutex, msg_ptm_mutex, src_file, 2930);
    nv_lock(t->file_mutex, msg_file_mutex, src_file, 2931);
    if (t->count > 1 && t->pos.speed != speed) {
        st = (t->pos.speed != 0 && speed == 1000) ? t->pos.len * 90 + 1 : 0;
        nv_unlock(t->file_mutex, msg_file_mutex);
        if (v->open && v->mdev) {
            if (t->graph->audio == 0) {
                if (speed != 0 && (ret = nv_track_open(t, 0)) != 0) {
                    nv_unlock(t->ptm_mutex, msg_ptm_mutex);
                    return -1;
                }
            } else {
                old = t->pos.speed;
                TRACE(0, fmt_s, "iomm_mediafs_applyspeed");
                ret = mdev_set_speed(v->mdev, speed);
                if (ret != 0) {
                    hr = 0x8000000d;
                    TRACE(0, fmt_s, "iomm_mediafs_applyspeed failed!");
                }
                if (speed != 0 && !nv_failed(hr))
                    hr = t->graph->audio->set_speed(1.0f);
                if (ret == 0 && old == 0)
                    g->last += g->interval;
            }
            if (nv_failed(hr)) {
                ev.code = nv_map_error(t, hr);
                nv_emit(t->owner, 8, &ev, 16);
                nv_unlock(t->ptm_mutex, msg_ptm_mutex);
                return -1;
            }
        } else if (t->mm) {
            nv_set_speed(t->mm, speed);
            TRACE(0, fmt_s, msg_speed_apply);
            if (apply && t->graph->audio == 0)
                ret = nv_track_open(t, 0);
        } else if (t->graph->video) {
            TRACE(0, fmt_s, msg_speed_video);
            hr = t->graph->video->set_speed(speed / 1000.0);
            if (st)
                hr = t->graph->video->set_position(st);
        } else if (t->graph->audio) {
            TRACE(0, fmt_s, msg_speed_audio);
            hr = t->graph->audio->set_speed(speed / 1000.0);
            if (st) {
                TRACE(0, fmt_s, msg_speed_seek);
                hr = t->graph->audio->set_position(st);
                if (nv_failed(hr)) {
                    TRACE(0, msg_speed_seek_failed, hr, nv_error_string(hr));
                }
            }
        } else if (t->graph->cdda) {
            TRACE(0, fmt_s, msg_speed_cdda);
            t->graph->cdda->set_speed(0.0f);
            if (speed)
                hr = t->graph->cdda->set_speed(speed / 1000.0);
            if (st)
                hr = t->graph->cdda->set_position(st);
        }
        if (nv_failed(hr)) {
            nv_lock(t->file_mutex, msg_file_mutex, src_file, 2967);
            t->a.flags |= 0x2000;
            ev.code = nv_map_error(t, hr);
            nv_emit(t->owner, 8, &ev, 16);
            nv_unlock(t->file_mutex, msg_file_mutex);
            nv_unlock(t->ptm_mutex, msg_ptm_mutex);
            nv_track_close(t);
            return -1;
        }
        nv_lock(t->file_mutex, msg_file_mutex, src_file, 2976);
        if (t->count > 1) {
            if (speed == 0) {
                t->count = 2;
                t->pos.speed = speed;
                nvaudio_emit_status(t);
            } else if (t->pos.speed == 0) {
                t->count = 4;
                t->pos.speed = speed;
                nvaudio_emit_status(t);
            } else {
                t->pos.speed = speed;
            }
        }
        t->a.flags &= ~2;
    } else {
        t->pos.speed = speed;
        TRACE(0, fmt_s, msg_speed_same);
    }
    nv_unlock(t->file_mutex, msg_file_mutex);
    nv_unlock(t->ptm_mutex, msg_ptm_mutex);
    TRACE(0, msg_speed_set, speed, t->pos.len);
    TRACE(0, fmt_s, msg_speed_end);
    return ret;
}
