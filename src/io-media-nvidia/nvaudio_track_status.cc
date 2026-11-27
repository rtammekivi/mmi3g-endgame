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

struct nv_times {
    long long start;
    long long len;
    long long pos;
    long long x18;
};

struct nv_status {
    long long start;
    int count;
    int speed;
};

struct pos_info {
    int valid;
    char pad[20 - 4];
    int speed;
    int x24;
    struct nv_times times;
    char rest[64 - 60];
};

struct track_info {
    char pad[20];
    char *next_path;
    char pad2[44 - 24];
    unsigned flags;
    char rest[64 - 48];
};

struct nv_src {
    char pad[8];
    int state;
};

struct nv_track {
    void *owner;
    struct nv_src *src;
    char pad[20 - 8];
    char ptm_mutex[8];
    char file_mutex[8];
    char pad1[80 - 36];
    int count;
    char pad3[0x7c - 84];
    struct pos_info pos;
    struct track_info a;
    struct track_info b;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_ptm_mutex[] __asm__("s_082985e8");
extern const char msg_file_mutex[] __asm__("s_08298f58");
extern const char msg_play[] __asm__("s_0829ad20");
extern const char msg_play_pos[] __asm__("s_0829ad3c");
extern const char msg_play_stopped[] __asm__("s_0829ad7c");
extern const char msg_play_busy[] __asm__("s_0829ad90");
extern const char msg_play_end[] __asm__("s_0829ada4");
extern const char msg_times[] __asm__("s_0829adc0");
extern const char msg_times_start[] __asm__("s_0829add4");
extern const char msg_times_end[] __asm__("s_0829ae0c");
extern const char msg_status[] __asm__("s_0829ae20");
extern const char msg_status_count[] __asm__("s_0829ae34");
extern const char msg_set_x24[] __asm__("s_0829ae68");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void free(void *p);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
void nv_dev_event(struct nv_track *t, int code, const char *fmt, ...) __asm__("FUN_08056080");
void nvaudio_emit_status(struct nv_track *t) __asm__("FUN_08050a24");
int nv_track_apply(struct nv_track *t, int x, int y) __asm__("FUN_0805fc80");

int nv_track_play(struct nv_track *t) __asm__("FUN_0805f6d4");
int nv_track_get_times(struct nv_track *t, struct nv_times *out) __asm__("FUN_0805f8f4");
int nv_track_get_status(struct nv_track *t, struct nv_status *st) __asm__("FUN_0805fa84");
int nv_track_set_x24(struct nv_track *t, int x) __asm__("FUN_0805fbc8");

int nv_track_play(struct nv_track *t)
{
    TRACE(0, fmt_s, msg_play);
    TRACE(0, msg_play_pos, t->pos.times.start);
    if (t->src->state == 2) {
        nv_dev_event(t, 22, msg_play_stopped);
        return -1;
    }
    if (t->count > 1 && (t->a.flags & 2) == 0) {
        nv_dev_event(t, 0x20002, msg_play_busy);
        return -1;
    }
    nv_lock(t->ptm_mutex, msg_ptm_mutex, src_file, 2879);
    t->b.flags &= ~0xa0000;
    free(t->a.next_path);
    t->a.next_path = 0;
    if (t->count == 1) {
        t->count = 0;
        nvaudio_emit_status(t);
    }
    nv_unlock(t->ptm_mutex, msg_ptm_mutex);
    TRACE(0, fmt_s, msg_play_end);
    return 0;
}

int nv_track_get_times(struct nv_track *t, struct nv_times *out)
{
    TRACE(3, fmt_s, msg_times);
    nv_lock(t->file_mutex, msg_file_mutex, src_file, 2894);
    *out = t->pos.times;
    TRACE(3, msg_times_start, out->start);
    nv_unlock(t->file_mutex, msg_file_mutex);
    TRACE(3, fmt_s, msg_times_end);
    return 0;
}

int nv_track_get_status(struct nv_track *t, struct nv_status *st)
{
    TRACE(0, fmt_s, msg_status);
    nv_lock(t->file_mutex, msg_file_mutex, src_file, 2904);
    st->start = t->pos.times.start;
    st->speed = t->pos.speed;
    if (t->a.flags & 0x2000)
        st->count = 1;
    else
        st->count = t->count;
    nv_unlock(t->file_mutex, msg_file_mutex);
    TRACE(0, msg_status_count, st->count);
    return 0;
}

int nv_track_set_x24(struct nv_track *t, int x)
{
    t->pos.x24 = x;
    TRACE(0, msg_set_x24, x);
    if ((t->b.flags & 0x80000) == 0)
        return 0;
    return nv_track_apply(t, x, 1);
}
