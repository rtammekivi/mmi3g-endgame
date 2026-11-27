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

#define TRACE0(lvl, fmt) \
    if (DBG->verbose > (lvl)) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self()); \
    else \
        DBG->verbose = DBG->verbose

struct vec {
    char b[4];
};

struct nv_io {
    long long ptm;
};

struct nv_src {
    char pad[8];
    int state;
};

struct nv_list {
    char pad[52];
    struct vec v;
};

struct pos_info {
    char pad[28];
    long long start;
    char pad2[44 - 36];
    long long pos;
    char rest[64 - 52];
};

struct track_info {
    char pad[20];
    char *next_path;
    char pad2[40 - 24];
    char *path;
    unsigned flags;
    unsigned index;
    char rest[64 - 52];
};

struct nv_track {
    void *owner;
    struct nv_src *src;
    char pad[20 - 8];
    char ptm_mutex[8];
    char file_mutex[8];
    char mutex[8];
    char pad2[80 - 44];
    int count;
    char pad3[88 - 84];
    struct nv_io io;
    char pad4[100 - 96];
    unsigned state;
    char pad5[112 - 104];
    struct nv_list *list;
    char pad6[0x7c - 116];
    struct pos_info pos;
    struct track_info a;
    struct track_info b;
};

struct nv_event {
    int code;
    int x4;
    int x8;
    int xc;
};

struct nv_dev {
    char pad[8];
    void *sink;
    char pad1[120 - 12];
    struct nv_track *t;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_ptm_mutex[] __asm__("s_082985e8");
extern const char msg_track_mutex[] __asm__("s_08298474");
extern const char msg_ptm[] __asm__("s_08299064");
extern const char msg_first[] __asm__("s_0829909c");
extern const char msg_change[] __asm__("s_082990f0");
extern const char msg_next[] __asm__("s_08299124");
extern const char msg_start[] __asm__("s_08299144");
extern const char msg_pos[] __asm__("s_08299188");
extern const char msg_close[] __asm__("s_082991b4");
extern const char msg_end[] __asm__("s_082991f0");
extern const char msg_end_emit[] __asm__("s_08299250");
extern const char msg_end_skip[] __asm__("s_082992d8");
extern const char msg_eos[] __asm__("s_082992f4");
extern const char msg_eos_emit[] __asm__("s_08299304");
extern const char msg_file_mutex[] __asm__("s_08298f58");
extern const char msg_finished[] __asm__("s_08298f68");
extern const char msg_stop[] __asm__("s_08299398");
extern const char msg_stop_close[] __asm__("s_082993b4");
extern const char msg_stop_closing[] __asm__("s_082993cc");
extern const char msg_stop_closed[] __asm__("s_082993e8");
extern const char msg_stop_end[] __asm__("s_08299424");
extern const char msg_error[] __asm__("s_08299440");
extern const char msg_error_end[] __asm__("s_08299478");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void free(void *p);
void *memset(void *d, int c, unsigned n);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_lock_ptm(void *m, const char *name, const char *file, int line) __asm__("FUN_0806259c");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
unsigned vec_size(struct vec *v) __asm__("FUN_08062d28");
unsigned *vec_at(struct vec *v, unsigned i) __asm__("FUN_08062d6c");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
void nvaudio_on_ptm(struct nv_track *t, long long pts) __asm__("FUN_080549a0");
void nv_track_close(void *x) __asm__("FUN_0805d2b8");
int nv_map_error(struct nv_track *t, int err) __asm__("FUN_08054744");
void nv_send_event(void *sink, struct nv_event *e, const char *fmt, __builtin_va_list ap) __asm__("FUN_0807c4a0");
void nv_io_disable(struct nv_io *io, int update) __asm__("FUN_0804c878");

void nv_dev_on_ptm(struct nv_dev *d, long long pts) __asm__("FUN_0805520c");
void nv_dev_on_track_ptm(struct nv_dev *d, unsigned idx, long long pts) __asm__("FUN_08055290");
void nv_dev_on_end(struct nv_dev *d) __asm__("FUN_080558ac");
void nv_dev_on_eos(struct nv_dev *d) __asm__("FUN_08055a8c");
void nv_dev_stop(struct nv_dev *d) __asm__("FUN_08055be0");
void nv_dev_on_error(struct nv_dev *d, int err) __asm__("FUN_08055ef4");
void nv_dev_event(struct nv_dev *d, int code, const char *fmt, ...) __asm__("FUN_08056080");

void nv_dev_on_ptm(struct nv_dev *d, long long pts)
{
    if (nv_lock_ptm(d->t->ptm_mutex, msg_ptm_mutex, src_file, 1304) == 0) {
        if ((d->t->a.flags & 0x60) == 0)
            nvaudio_on_ptm(d->t, pts);
        nv_unlock(d->t->ptm_mutex, msg_ptm_mutex);
    }
}

void nv_dev_on_track_ptm(struct nv_dev *d, unsigned idx, long long pts)
{
    unsigned v;

    TRACE(5, msg_ptm, idx, d->t->a.index);
    if (nv_lock_ptm(d->t->ptm_mutex, msg_ptm_mutex, src_file, 1314) == 0) {
        if ((d->t->a.flags & 0x40000) == 0) {
            if ((d->t->a.flags & 16) == 0) {
                TRACE(6, msg_first, idx);
                d->t->a.flags |= 16;
            } else if (d->t->a.index != idx) {
                TRACE(3, msg_change, d->t->a.index, idx);
                if (d->t->b.flags & 0x20000) {
                    d->t->b.flags &= ~0x20000;
                    TRACE(0, fmt_s, msg_next);
                    nv_lock(d->t->mutex, msg_track_mutex, src_file, 1324);
                    TRACE(0, msg_start, d->t->pos.start, d->t->io.ptm);
                    d->t->pos.start = d->t->io.ptm;
                    nv_emit(d->t->owner, 3, &d->t->pos.start, 8);
                    nv_unlock(d->t->mutex, msg_track_mutex);
                    d->t->a.index = idx;
                    v = d->t->a.index < vec_size(&d->t->list->v) ? *vec_at(&d->t->list->v, d->t->a.index) : 0;
                    d->t->pos.pos = v / 90;
                    d->t->state &= ~26;
                    d->t->a.flags &= ~2;
                    TRACE(0, msg_pos, v / 90);
                    free(d->t->a.path);
                    d->t->a.path = d->t->a.next_path;
                    d->t->a.next_path = 0;
                } else if (d->t->count > 1 && (d->t->a.flags & 0x8000) == 0) {
                    TRACE(0, fmt_s, msg_close);
                    d->t->a.flags |= 0x8000;
                    nv_track_close(d->t);
                }
            } else {
                nvaudio_on_ptm(d->t, pts);
            }
        }
        nv_unlock(d->t->ptm_mutex, msg_ptm_mutex);
    }
}

void nv_dev_on_end(struct nv_dev *d)
{
    TRACE0(0, msg_end);
    nv_lock(d->t->mutex, msg_track_mutex, src_file, 1390);
    if ((d->t->b.flags & 8) == 0 && (d->t->a.flags & 2) == 0 && d->t->src->state != 2) {
        TRACE(0, msg_end_emit, d->t->pos.start);
        d->t->a.flags |= 2;
        nv_emit(d->t->owner, 1, &d->t->pos.start, 8);
    } else {
        TRACE(0, fmt_s, msg_end_skip);
    }
    nv_unlock(d->t->mutex, msg_track_mutex);
}

void nv_dev_on_eos(struct nv_dev *d)
{
    TRACE(0, fmt_s, msg_eos);
    if ((d->t->a.flags & 0x62) == 0) {
        TRACE(0, msg_eos_emit, d->t->pos.start);
        nv_lock(d->t->mutex, msg_track_mutex, src_file, 1406);
        nv_emit(d->t->owner, 1, &d->t->pos.start, 8);
        nv_unlock(d->t->mutex, msg_track_mutex);
    }
}

void nv_dev_stop(struct nv_dev *d)
{
    TRACE(0, fmt_s, msg_stop);
    if ((d->t->a.flags & 0x60) == 0 && d->t->count > 1) {
        TRACE(0, fmt_s, msg_stop_close);
        nv_lock(d->t->file_mutex, msg_file_mutex, src_file, 1417);
        if ((d->t->a.flags & 0x2000) == 0 && (d->t->state & 2) == 0) {
            if ((d->t->a.flags & 0x200) == 0 && d->t->a.next_path == 0)
                d->t->a.flags |= 0x8000;
            TRACE(0, fmt_s, msg_finished);
        }
        nv_unlock(d->t->file_mutex, msg_file_mutex);
        TRACE(0, fmt_s, msg_stop_closing);
        nv_track_close(d->t);
        TRACE(0, fmt_s, msg_stop_closed);
    } else {
        nv_io_disable(&d->t->io, 1);
    }
    TRACE(0, fmt_s, msg_stop_end);
}

void nv_dev_on_error(struct nv_dev *d, int err)
{
    struct nv_event ev;

    if ((d->t->a.flags & 0x40000) == 0) {
        memset(&ev, 0, 16);
        ev.code = nv_map_error(d->t, err);
        TRACE(0, msg_error, err, ev.code);
        TRACE0(0, msg_error_end);
        d->t->a.flags |= 0x2000;
        d->t->count = d->t->a.next_path != 0;
        nv_emit(d->t->owner, 8, &ev, 16);
        nv_track_close(d->t);
    }
}

void nv_dev_event(struct nv_dev *d, int code, const char *fmt, ...)
{
    struct nv_event ev;
    __builtin_va_list ap;

    memset(&ev, 0, 16);
    ev.code = code;
    __builtin_va_start(ap, fmt);
    nv_send_event(d->sink, &ev, fmt, ap);
}
