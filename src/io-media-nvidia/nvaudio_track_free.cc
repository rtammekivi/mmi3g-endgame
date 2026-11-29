/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZdlPv=0x08045420 */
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

struct nv_node {
    int x0;
    int x4;
    int kind;
};

struct nv_buf {
    char b[4];
};

struct nv_list {
    virtual ~nv_list();
};

struct nv_io {
    long long ptm;
};

struct nv_drv {
    char pad[4];
    void *busy;
    char pad1[20 - 8];
    char mutex[8];
    struct nv_buf *buf;
};

struct nv_span {
    int x0;
    int x4;
    int x8;
    int xc;
};

struct pos_info {
    int valid;
    struct nv_span span;
    char pad[28 - 20];
    long long start;
    long long len;
    long long pos;
    char rest[64 - 52];
};

struct nv_event {
    long long pos;
    char rest[24];
};

struct track_info {
    char pad[4];
    long long x4;
    long long x12;
    char *next_path;
    char *x24;
    char *x28;
    char pad2[40 - 32];
    char *path;
    unsigned flags;
    char rest[64 - 48];
};

struct nv_track {
    void *owner;
    struct nv_drv *drv;
    int x8;
    void *graph;
    void *filter;
    char ptm_mutex[8];
    char file_mutex[8];
    char mutex[8];
    char ev_mutex[8];
    char ev_cond[8];
    char cond[8];
    int status_thread;
    int thread_a;
    int thread_b;
    char pad3[88 - 80];
    struct nv_io io;
    char pad4[112 - 96];
    struct nv_list *list;
    char pad5[120 - 116];
    int id;
    struct pos_info pos;
    struct track_info a;
    struct track_info b;
    char pad6[0xef0 - 0x13c];
    unsigned ev_flags;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_ptm_mutex[] __asm__("s_082985e8");
extern const char msg_drv_mutex[] __asm__("s_08299824");
extern const char msg_drv_free[] __asm__("s_082999ec");
extern const char msg_drv_busy[] __asm__("s_082999fc");
extern const char msg_drv_free_end[] __asm__("s_08299a4c");
extern const char msg_track_free[] __asm__("s_08299a60");
extern const char msg_track_free_mid[] __asm__("s_08299a90");
extern const char msg_track_free_end[] __asm__("s_08299ab4");
extern const char msg_track_mutex[] __asm__("s_08298474");
extern const char msg_speed[] __asm__("s_08299ae4");
extern const char msg_next[] __asm__("s_08299b04");
extern const char msg_next_state[] __asm__("s_08299b48");
extern const char str_yes[] __asm__("s_08299b68");
extern const char str_no[] __asm__("s_08299b6c");
extern const char msg_next_start[] __asm__("s_08299b70");
extern const char msg_next_meta[] __asm__("s_08299b9c");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void free(void *p);
int pthread_join(int t, void **v);
int pthread_mutex_destroy(void *m);
int pthread_cond_destroy(void *c);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
int pthread_cond_signal(void *c);
int MmDestroyGraph(void *graph);
void *memset(void *d, int c, unsigned n);
int MmPause(void *x);
int MmResume(void *x);
int MmScanBackward(void *x, int speed, int flags);
int MmScanForward(void *x, int speed, int flags);
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
struct nv_node *nv_node_new(void *x) __asm__("FUN_08058104");
void nv_track_flush(struct nv_track *t, int all) __asm__("FUN_0805b6d0");
void nv_io_release(struct nv_io *io) __asm__("FUN_0804f240");
void nv_io_deregister(struct nv_io *io) __asm__("FUN_0804ca04");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
void nv_dummy(void) __asm__("FUN_08057bc0");
void nv_tracks_update(void) __asm__("FUN_08056448");

struct nv_node *nv_node_new0(void *x) __asm__("FUN_08058400");
struct nv_node *nv_node_new2(void *x) __asm__("FUN_08058428");
void nv_drv_free(struct nv_drv *d) __asm__("FUN_08058450");
void nv_track_free(struct nv_track *t) __asm__("FUN_080585cc");
int nv_set_speed(void *x, int speed) __asm__("FUN_08058908");
void nv_track_next(struct nv_track *t) __asm__("FUN_08058a44");
int nv_track_set_span(struct nv_track *t, struct nv_span *s) __asm__("FUN_08058dbc");
int nv_track_get_span(struct nv_track *t, struct nv_span *s) __asm__("FUN_08058de6");

#include "a2dp_avrcp.h"

struct nv_node *nv_node_new0(void *x)
{
    struct nv_node *n = nv_node_new(x);

    n->kind = 0;
    return n;
}

struct nv_node *nv_node_new2(void *x)
{
    struct nv_node *n = nv_node_new(x);

    n->kind = 2;
    return n;
}

void nv_drv_free(struct nv_drv *d)
{
    TRACE(0, fmt_s, msg_drv_free);
    nv_lock(d->mutex, msg_drv_mutex, src_file, 1812);
    if (d->busy) {
        TRACE(0, fmt_s, msg_drv_busy);
    }
    nv_unlock(d->mutex, msg_drv_mutex);
    pthread_mutex_destroy(d->mutex);
    delete d->buf;
    free(d);
    TRACE(0, fmt_s, msg_drv_free_end);
}

void nv_track_free(struct nv_track *t)
{
    struct nv_drv *d = t->drv;

    a2dp_avrcp_close((struct avrcp_graph *)t);
    if (t->filter) {
        pthread_mutex_lock(t->ev_mutex);
        t->filter = 0;
        pthread_cond_signal(t->ev_cond);
        pthread_mutex_unlock(t->ev_mutex);
        pthread_join(t->status_thread, 0);
        MmDestroyGraph(t->graph);
        t->graph = 0;
    }
    TRACE(0, msg_track_free, t->id);
    nv_lock(d->mutex, msg_drv_mutex, src_file, 1828);
    t->b.flags |= 0x200;
    t->a.flags |= 0x200;
    nv_lock(t->ptm_mutex, msg_ptm_mutex, src_file, 1831);
    nv_track_flush(t, 1);
    nv_io_release(&t->io);
    nv_unlock(t->ptm_mutex, msg_ptm_mutex);
    if (t->thread_a != -1)
        pthread_join(t->thread_a, 0);
    if (t->thread_b != -1)
        pthread_join(t->thread_b, 0);
    free(t->a.next_path);
    free(t->a.path);
    free(t->a.x28);
    free(t->a.x24);
    nv_io_deregister(&t->io);
    pthread_cond_destroy(t->cond);
    nv_unlock(d->mutex, msg_drv_mutex);
    pthread_mutex_destroy(t->file_mutex);
    pthread_mutex_destroy(t->ptm_mutex);
    pthread_mutex_destroy(t->mutex);
    delete t->list;
    pthread_mutex_destroy(t->ev_mutex);
    pthread_cond_destroy(t->ev_cond);
    TRACE(0, fmt_s, msg_track_free_mid);
    nv_dummy();
    nv_tracks_update();
    nv_unlock(d->mutex, msg_drv_mutex);
    TRACE(0, msg_track_free_end, t->id);
    free(t);
}

int nv_set_speed(void *x, int speed)
{
    TRACE(0, msg_speed, speed);
    if (speed == 0)
        return MmPause(x);
    else if (speed == 1000)
        return MmResume(x);
    else if (speed < 0)
        return MmScanBackward(x, (9 - speed) / 10, 0);
    else
        return MmScanForward(x, (speed + 9) / 10, 0);
}

void nv_track_next(struct nv_track *t)
{
    struct nv_event ev;

    TRACE(0, fmt_s, msg_next);
    TRACE(0, msg_next_state, (t->b.flags & 8) ? str_yes : str_no);
    free(t->a.path);
    t->a.path = t->a.next_path;
    t->a.next_path = 0;
    t->pos.len = t->a.x12 = 0;
    t->pos.start = t->io.ptm;
    if (t->b.flags & 8) {
        TRACE(0, msg_next_start, t->pos.start);
        nv_lock(t->mutex, msg_track_mutex, src_file, 1883);
        nv_emit(t->owner, 3, &t->pos.start, 8);
        nv_unlock(t->mutex, msg_track_mutex);
        t->b.flags &= ~8;
    }
    if (t->ev_flags & 2) {
        memset(&ev, 0, 32);
        ev.pos = t->pos.start;
        if (t->b.flags & 0x4000) {
            nv_emit(t->owner, 14, &ev, 32);
            TRACE(0, fmt_s, msg_next_meta);
        } else {
            nv_emit(t->owner, 14, 0, 0);
        }
    }
    if (t->a.x4 == 0 && t->pos.valid)
        nv_emit(t->owner, 2, &t->pos.start, 32);
    t->a.x4 = 0;
    t->a.flags = t->b.flags;
    t->b.flags &= 0xa0004;
}

int nv_track_set_span(struct nv_track *t, struct nv_span *s)
{
    t->pos.span = *s;
    return 0;
}

int nv_track_get_span(struct nv_track *t, struct nv_span *s)
{
    *s = t->pos.span;
    return 0;
}
