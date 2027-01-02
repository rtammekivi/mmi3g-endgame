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
    char pad[16 - 8];
    void *filter;
    char ptm_mutex[8];
    char file_mutex[8];
    char pad1[80 - 36];
    int count;
    char pad3[0x7c - 84];
    struct pos_info pos;
    struct track_info a;
    struct track_info b;
};

extern const char fmt_s[] __asm__("nvaudio_id3_fmt_s");
extern const char src_file[] __asm__("nvaudio_id3_src_file");
extern const char msg_ptm_mutex[] __asm__("a2dp_status_thread_gr_stop_mutex");
extern const char msg_file_mutex[] __asm__("nvaudio_on_ptm_gr_gr_mutex");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void free(void *p);
int a2dp_phone_time(void *filter, long long *pos, long long *dur);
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
    TRACE(0, fmt_s, "nvaudio: detaching input");
    TRACE(0, "%.8s  (( %d )) Detaching for audio == stop of input IDL %llu\n", t->pos.times.start);
    if (t->src->state == 2) {
        nv_dev_event(t, 22, "No input to detach");
        return -1;
    }
    if (t->count > 1 && (t->a.flags & 2) == 0) {
        nv_dev_event(t, 0x20002, "Track still playing");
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
    TRACE(0, fmt_s, "/nvaudio: detached input");
    return 0;
}

int nv_track_get_times(struct nv_track *t, struct nv_times *out)
{
    TRACE(3, fmt_s, "nVAudio_get_time");
    nv_lock(t->file_mutex, msg_file_mutex, src_file, 2894);
    *out = t->pos.times;
    if (t->filter)
        a2dp_phone_time(t->filter, &out->len, &out->pos);
    TRACE(3, "%.8s  (( %d )) returning time with track_id of %lld\n", out->start);
    nv_unlock(t->file_mutex, msg_file_mutex);
    TRACE(3, fmt_s, "/nVAudio_get_time");
    return 0;
}

int nv_track_get_status(struct nv_track *t, struct nv_status *st)
{
    TRACE(0, fmt_s, "nVAudio_get_status");
    nv_lock(t->file_mutex, msg_file_mutex, src_file, 2904);
    st->start = t->pos.times.start;
    st->speed = t->pos.speed;
    if (t->a.flags & 0x2000)
        st->count = 1;
    else
        st->count = t->count;
    nv_unlock(t->file_mutex, msg_file_mutex);
    TRACE(0, "%.8s  (( %d )) /nVAudio_get_status status was %d\n", st->count);
    return 0;
}

int nv_track_set_x24(struct nv_track *t, int x)
{
    t->pos.x24 = x;
    TRACE(0, "%.8s  (( %d )) <API Set PlaySpeed> to %d\n", x);
    if ((t->b.flags & 0x80000) == 0)
        return 0;
    return nv_track_apply(t, x, 1);
}
