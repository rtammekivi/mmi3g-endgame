/* asmtree-cflags: -O0 -fomit-frame-pointer */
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

struct CAudioEncoder {
    virtual ~CAudioEncoder();
};

struct nvm_video {
    virtual void v0();
    virtual int Release();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Close();
};

struct nvm_audio {
    virtual void v0();
    virtual int Release();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Close();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int PlayStop();
};

struct nvm_cdda {
    virtual void v0();
    virtual int Release();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Close();
};

struct nv_graph {
    char pad[16];
    CAudioEncoder *ripper;
    nvm_audio *audio;
    nvm_video *video;
    nvm_cdda *cdda;
};

struct nv_src {
    char pad[8];
    int state;
};

struct mixer_io {
    long long ptm;
};

struct pos_info {
    int valid;
    char pad[20 - 4];
    int speed;
    int next_speed;
    long long start;
    unsigned long long len;
    unsigned long long pos;
    char rest[64 - 52];
};

struct track_info {
    char pad[4];
    long long x4;
    unsigned long long x12;
    char *next_path;
    char pad2[44 - 24];
    unsigned flags;
    char rest[64 - 48];
};

struct nv_track {
    void *owner;
    struct nv_src *src;
    char pad0[12 - 8];
    void *mm;
    char pad1[20 - 16];
    char stop_mutex[8];
    char gr_mutex[8];
    char event_mutex[8];
    char pad2[60 - 44];
    char cond[8];
    int copy_thread;
    int thread;
    int api_thread;
    int count;
    char pad3[88 - 84];
    struct mixer_io io;
    char pad4[100 - 96];
    unsigned state;
    char pad5[112 - 104];
    struct nv_graph *graph;
    char pad6[124 - 116];
    struct pos_info pos;
    struct track_info a;
    struct track_info b;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_event_mutex[] __asm__("s_08298474");
extern const char msg_gr_mutex[] __asm__("s_08298f58");
extern const char msg_pre[] __asm__("s_0829a09c");
extern const char msg_user_stop[] __asm__("s_0829a0b0");
extern const char msg_route[] __asm__("s_0829a0d4");
extern const char msg_stop[] __asm__("s_0829a0ec");
extern const char msg_copier[] __asm__("s_0829a0fc");
extern const char msg_joining[] __asm__("s_0829a110");
extern const char msg_joined[] __asm__("s_0829a13c");
extern const char msg_self_cleaned[] __asm__("s_0829a16c");
extern const char msg_video_close[] __asm__("s_0829a188");
extern const char msg_video_release[] __asm__("s_0829a1a4");
extern const char msg_audio_stop[] __asm__("s_0829a1c4");
extern const char msg_audio_close[] __asm__("s_0829a1e4");
extern const char msg_audio_release[] __asm__("s_0829a200");
extern const char msg_cdda_close[] __asm__("s_0829a220");
extern const char msg_cdda_release[] __asm__("s_0829a234");
extern const char msg_api_stop[] __asm__("s_0829a24c");
extern const char msg_cond[] __asm__("s_0829a260");
extern const char msg_enc_stopped[] __asm__("s_0829a26c");
extern const char msg_ripper_down[] __asm__("s_0829a284");
extern const char msg_ripper_stopped[] __asm__("s_0829a29c");
extern const char msg_closed[] __asm__("s_0829a2ac");
extern const char msg_no_transition[] __asm__("s_0829a2c0");
extern const char msg_no_ev_track[] __asm__("s_0829a2ec");
extern const char msg_noop[] __asm__("s_0829a30c");
extern const char msg_destroying[] __asm__("s_0829a33c");
extern const char msg_api_called[] __asm__("s_0829a364");
extern const char msg_url_null[] __asm__("s_0829a390");
extern const char msg_finished[] __asm__("s_0829a3b8");
extern const char msg_eof[] __asm__("s_0829a3d0");
extern const char msg_release_api[] __asm__("s_0829a42c");
extern const char msg_stop_end[] __asm__("s_0829a448");

#define STR_NO ((const char *)0x0829a334)
#define STR_YES ((const char *)0x0829a338)
#define STR_NO_LC ((const char *)0x0829a38c)

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_join(int t, void **v);
int pthread_create(int *t, const void *attr, void *(*fn)(void *), void *arg);
int pthread_cond_signal(void *c);
int MmStop(void *mm);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
int nv_wait(void *c, const char *cname, void *m, const char *mname) __asm__("FUN_08062924");
void nv_io_disable(struct mixer_io *io, int update) __asm__("FUN_0804c878");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
void nvaudio_emit_status(struct nv_track *t) __asm__("FUN_08050a24");
void nv_track_term(struct nv_track *t) __asm__("FUN_0805d1e0");
void nv_tracks_update(void) __asm__("FUN_08056448");
void nv_encoder_stop(CAudioEncoder *e) __asm__("FUN_08052b44");
void *nv_track_restart(void *arg) __asm__("FUN_08050b6c");

int nvAudio_stop(struct nv_track *gr, int api) __asm__("FUN_0805b6d0");

#include "a2dp_avrcp.h"

int nvAudio_stop(struct nv_track *gr, int api)
{
    int hr;
    int stopped = 0;
    struct nv_src *src = gr->src;
    int tid;

    TRACE(0, fmt_s, msg_pre);
    nv_lock(gr->gr_mutex, msg_gr_mutex, src_file, 2242);
    gr->a.flags |= 0x40000;
    struct avrcp *v = AVRCP(gr);
    int paused = v->open && !api && gr->count > 1 && !(gr->a.flags & 0x2000) && !(gr->b.flags & 0x200);

    if (!v->open && !api && !(gr->a.flags & 0x2000) && !(gr->state & 2) && gr->pos.valid) {
        if (gr->pos.speed < 0) {
            if (gr->a.x12 != 0) {
                gr->pos.len = 0;
                nv_emit(gr->owner, 2, &gr->pos.start, 32);
            }
        } else {
            if (gr->a.x12 < gr->pos.pos)
                gr->pos.len = gr->pos.pos;
            nv_emit(gr->owner, 2, &gr->pos.start, 32);
        }
    }
    if (api)
        TRACE(0, fmt_s, msg_user_stop);
    TRACE(0, fmt_s, msg_route);
    nv_io_disable(&gr->io, 1);
    if (!(gr->a.flags & 96) && (api || (gr->b.flags & 0x200)))
        nv_track_term(gr);
    TRACE(0, fmt_s, msg_stop);
    if (gr->a.flags & 128) {
        TRACE(0, fmt_s, msg_copier);
        gr->a.flags &= ~0x100;
        nv_unlock(gr->gr_mutex, msg_gr_mutex);
        if (gr->copy_thread != -1) {
            TRACE(0, msg_joining, tid = gr->copy_thread);
            pthread_join(gr->copy_thread, 0);
            TRACE(0, msg_joined, tid);
        } else {
            TRACE(0, fmt_s, msg_self_cleaned);
        }
        gr->a.flags &= ~0x40000;
        return 0;
    }
    if (src->state == 2 && api && gr->mm) {
        MmStop(gr->mm);
        gr->a.flags &= ~0x1000;
        gr->b.flags &= ~0x1000;
        stopped = 1;
    }
    if (v->open) {
        if (paused) {
            TRACE(0, fmt_s, "we auto-stopped on bluetooth (no audio stream) (device interaction) so we act like a pause");
            gr->pos.speed = 0;
        }
        gr->pos.next_speed = 1000;
    }
    nv_unlock(gr->gr_mutex, msg_gr_mutex);
    if (v->open && v->mdev && mdev_stop_play(v->mdev) == 0 && api) {
        gr->a.flags &= ~0x1000;
        gr->b.flags &= ~0x1000;
    }
    if (gr->graph->video) {
        TRACE(0, fmt_s, msg_video_close);
        hr = gr->graph->video->Close();
        TRACE(0, fmt_s, msg_video_release);
        gr->graph->video->Release();
        gr->graph->video = 0;
        stopped = 1;
    } else if (gr->graph->audio) {
        if (v->open)
            a2dp_avrcp_eof((struct avrcp_graph *)gr);
        TRACE(0, fmt_s, msg_audio_stop);
        hr = gr->graph->audio->PlayStop();
        TRACE(0, fmt_s, msg_audio_close);
        hr = gr->graph->audio->Close();
        TRACE(0, fmt_s, msg_audio_release);
        gr->graph->audio->Release();
        gr->graph->audio = 0;
        stopped = 1;
    } else if (gr->graph->cdda) {
        nv_tracks_update();
        TRACE(0, fmt_s, msg_cdda_close);
        hr = gr->graph->cdda->Close();
        TRACE(0, fmt_s, msg_cdda_release);
        gr->graph->cdda->Release();
        gr->graph->cdda = 0;
        stopped = 1;
    }
    if (gr->graph->ripper && (gr->a.flags & 96)) {
        if (api) {
            if (!(gr->a.flags & 0x800)) {
                TRACE(0, fmt_s, msg_api_stop);
                nv_lock(gr->event_mutex, msg_event_mutex, src_file, 2333);
                gr->a.flags |= 0x800;
                while (!(gr->a.flags & 0x400))
                    nv_wait(gr->cond, msg_cond, gr->event_mutex, msg_event_mutex);
                gr->a.flags &= ~0x400;
                nv_unlock(gr->event_mutex, msg_event_mutex);
            }
            TRACE(0, fmt_s, msg_enc_stopped);
            return 0;
        }
        TRACE(0, fmt_s, msg_ripper_down);
        nv_encoder_stop(gr->graph->ripper);
        TRACE(0, fmt_s, msg_ripper_stopped);
        delete gr->graph->ripper;
        gr->graph->ripper = 0;
        stopped = 1;
    }
    TRACE(0, fmt_s, msg_closed);
    nv_lock(gr->gr_mutex, msg_gr_mutex, src_file, 2352);
    if (paused) {
        gr->b.flags &= ~8;
        if (gr->count != 2) {
            gr->count = 2;
            nvaudio_emit_status(gr);
        }
    } else if (stopped && !(gr->b.flags & 0x200) && !api && gr->a.next_path) {
        gr->pos.speed = gr->pos.next_speed;
        gr->b.flags |= 8;
        pthread_create(&gr->api_thread, 0, nv_track_restart, gr);
        TRACE(0, fmt_s, msg_no_transition);
    } else {
        gr->b.flags &= ~8;
        gr->count = 1;
        TRACE(0, fmt_s, msg_no_ev_track);
        TRACE(0, msg_noop, stopped ? STR_NO : STR_YES);
        TRACE(0, msg_destroying, (gr->b.flags & 0x200) ? STR_YES : STR_NO);
        TRACE(0, msg_api_called, api ? STR_YES : STR_NO_LC);
        TRACE(0, msg_url_null, gr->a.next_path ? STR_NO : STR_YES);
        if (!(gr->a.flags & 0x2000) && !(gr->state & 2)) {
            if (!api) {
                if ((gr->a.flags & 0x18200) == 0x8000) {
                    TRACE(0, fmt_s, msg_finished);
                    nv_emit(gr->owner, 5, 0, 0);
                    gr->a.flags |= 0x10000;
                }
                if (!(gr->a.flags & 2)) {
                    TRACE(0, fmt_s, msg_eof);
                    nv_emit(gr->owner, 1, &gr->pos.start, 8);
                    gr->a.flags |= 2;
                }
            }
            nvaudio_emit_status(gr);
        }
        if (!(gr->b.flags & 0x80000)) {
            gr->count = 0;
            nvaudio_emit_status(gr);
        }
        if ((gr->a.flags & 96) && !api) {
            TRACE(0, fmt_s, msg_release_api);
            gr->a.flags |= 0x400;
            pthread_cond_signal(gr->cond);
        }
    }
    if (!(gr->state & 2))
        gr->a.x4 = 0;
    gr->a.flags &= ~0x40000;
    nv_unlock(gr->gr_mutex, msg_gr_mutex);
    TRACE(0, fmt_s, msg_stop_end);
    return 0;
}
