/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: __udivdi3=0x08045bac */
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

#define errno (*__get_errno_ptr())
#define FOURCC(s) ((s[0] << 24) | (s[1] << 16) | (s[2] << 8) | s[3])

struct nv_stat {
    char pad[8];
    int st_size;
    char rest[72 - 12];
};

struct nv_sched_param {
    int sched_priority;
    char rest[40 - 4];
};

struct nv_event {
    int code;
    int count;
    long long err;
};

struct nv_src {
    char pad[12];
    int prio;
    int copy_prio;
};

struct nv_track {
    void *owner;
    struct nv_src *src;
    char pad0[28 - 8];
    char gr_mutex[8];
    char mutex[8];
    char pad1[68 - 44];
    int copy_thread;
    char pad2[80 - 72];
    int copy_done;
    char pad3[88 - 84];
    long long id;
    char pad4[124 - 96];
    unsigned step;
    char pad5[152 - 128];
    long long start;
    long long copied;
    long long size;
    char pad6[216 - 176];
    char *target;
    int fd;
    int target_fd;
    char *path;
    unsigned flags;
    char pad7[0x12c - 236];
    char *title;
    char pad8[0x184 - 0x130];
    int title_charset;
    char title_buf[64];
    char pad9[0x7a0 - 0x1c8];
    char cc[0x7d3 - 0x7a0];
    unsigned char has_title;
    char pad10[0xef0 - 0x7d4];
    unsigned ev_flags;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char src_file[] __asm__("s_082981d4");
extern const char msg_track_mutex[] __asm__("s_08298474");
extern const char msg_read[] __asm__("s_08298aa4");
extern const char msg_gr_mutex[] __asm__("s_08298f58");
extern const char msg_copier[] __asm__("s_0829956c");
extern const char msg_source[] __asm__("s_08299580");
extern const char msg_metadata[] __asm__("s_082995a0");
extern const char msg_collected[] __asm__("s_082995c0");
extern const char msg_metadata_end[] __asm__("s_08299600");
extern const char msg_title[] __asm__("s_08299618");
extern const char fmt_title[] __asm__("s_0829965c");
extern const char msg_target[] __asm__("s_08299660");
extern const char msg_progress[] __asm__("s_08299680");
extern const char msg_write_failed[] __asm__("s_082996b8");
extern const char msg_exists[] __asm__("s_082996f8");
extern const char msg_open_failed[] __asm__("s_08299750");
extern const char str_null[] __asm__("s_08299788");
extern const char msg_mkdir_failed[] __asm__("s_082997a4");
extern const char msg_failed[] __asm__("s_082997e0");
extern const char msg_complete[] __asm__("s_082997fc");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int snprintf(char *s, unsigned n, const char *fmt, ...);
void *memset(void *d, int c, unsigned n);
char *strdup(const char *s);
void free(void *p);
int open(const char *path, int flags, ...);
int close(int fd);
int read(int fd, void *buf, unsigned n);
int write(int fd, const void *buf, unsigned n);
int fstat(int fd, struct nv_stat *st);
int stat(const char *path, struct nv_stat *st);
int unlink(const char *path);
int sched_yield(void);
int pthread_setschedparam(int t, int policy, const struct nv_sched_param *p);
int pthread_detach(int t);
void pthread_exit(void *v);
int *__get_errno_ptr(void) __attribute__((__const__));
}
int nv_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08062710");
int nv_unlock(void *m, const char *name) __asm__("FUN_08062830");
char *nv_strrchr(char *s, int c) __asm__("FUN_08062de0");
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
int nv_mkdir_p(const char *path) __asm__("FUN_08052494");
int nv_track_load_info(struct nv_track *t, const char *path, char **m, int *f, char *cc) __asm__("FUN_08061afc");
void nvaudio_emit_status(struct nv_track *t) __asm__("FUN_08050a24");

void *nv_copier(void *arg) __asm__("FUN_08056620");

void *nv_copier(void *arg)
{
    struct nv_track *t = (struct nv_track *)arg;
    struct nv_src *d = t->src;
    char buf[0x10000];
    struct nv_stat st;
    unsigned long long total = 0;
    struct nv_event ev;
    int n;
    int nread;
    int off;
    int prio;
    struct nv_sched_param param;
    struct nv_sched_param param_hi;
    char *p;
    char *name;

    TRACE(0, fmt_s, msg_copier);
    memset(&ev, 0, 16);
    if (d->copy_prio <= 0)
        prio = d->prio;
    else
        prio = d->copy_prio;
    param.sched_priority = prio;
    param_hi.sched_priority = d->prio;
    pthread_setschedparam(pthread_self(), 2, &param_hi);
    if (t->target != 0 && (t->fd = open(t->path, 0)) >= 0) {
        TRACE(0, msg_source, t->path);
        if (fstat(t->fd, &st) == 0 && (t->size = st.st_size) != 0) {
            if (t->ev_flags & 2) {
                TRACE(0, fmt_s, msg_metadata);
                if (nv_track_load_info(t, t->path, &t->title, &t->title_charset, t->cc) == 0) {
                    TRACE(0, msg_collected, t->id, t->path);
                }
                TRACE(0, fmt_s, msg_metadata_end);
                if (t->has_title) {
                    t->flags &= ~0x100;
                    ev.code = 0x40003;
                } else if (t->title == 0) {
                    if ((p = nv_strrchr(t->path, '/')) == 0)
                        p = t->path;
                    else
                        p = p + 1;
                    name = strdup(p);
                    if ((p = nv_strrchr(name, '.')) != 0)
                        *p = 0;
                    TRACE(0, msg_title, name);
                    snprintf(t->title_buf, 64, fmt_title, name);
                    free(name);
                    t->title_charset = FOURCC("UTF8");
                    t->title = t->title_buf;
                    t->flags = (t->flags & ~0x100000) | 0x4000;
                    nv_emit(t->owner, 14, 0, 0);
                }
            }
            if (t->flags & 0x100) {
                if (nv_mkdir_p(t->target) == 0) {
                    st.st_size = 0;
                    if ((stat(t->target, &st) != 0 || st.st_size != (int)t->size)
                        && (t->target_fd = open(t->target, 0x301, 0666)) >= 0) {
                        TRACE(0, msg_target, t->target);
                        pthread_setschedparam(pthread_self(), 2, &param);
                        while ((t->flags & 0x100) && (nread = read(t->fd, buf, 0x10000)) > 0) {
                            off = 0;
                            do {
                                TRACE(2, msg_read, nread);
                                n = write(t->target_fd, buf + off, nread - off);
                                if (n > 0) {
                                    off += n;
                                    total += n;
                                    if (!(t->flags & 0x200) && total - t->copied >= t->step) {
                                        t->copied = total;
                                        nv_emit(t->owner, 2, &t->start, 32);
                                        TRACE(1, msg_progress, total, t->size, total * 100 / t->size, '%');
                                    }
                                } else if (n == 0 || (n == -1 && errno != 11)) {
                                    TRACE(0, msg_write_failed, errno);
                                    ev.code = 0x50002;
                                    ev.count = 1;
                                    ev.err = errno;
                                    t->flags &= ~0x100;
                                    break;
                                }
                                pthread_setschedparam(pthread_self(), 2, &param_hi);
                                sched_yield();
                                pthread_setschedparam(pthread_self(), 2, &param);
                            } while (nread - off > 0);
                        }
                        pthread_setschedparam(pthread_self(), 2, &param_hi);
                        close(t->target_fd);
                    } else if (st.st_size != 0) {
                        TRACE(0, msg_exists, t->target);
                    } else {
                        TRACE(0, msg_open_failed, t->target ? t->target : str_null, errno);
                        t->flags &= ~0x100;
                        ev.code = 0x40001;
                        ev.count = 1;
                        ev.err = errno;
                    }
                } else {
                    TRACE(0, msg_mkdir_failed, t->target);
                    t->flags &= ~0x100;
                    ev.code = 0x40001;
                    ev.count = 1;
                    ev.err = errno;
                }
            }
        }
        close(t->fd);
        t->fd = -1;
    } else {
        t->flags &= ~0x100;
        ev.code = 0x40001;
        ev.count = 1;
        ev.err = errno;
    }
    nv_lock(t->gr_mutex, msg_gr_mutex, src_file, 1617);
    if (!(t->flags & 0x100) || nread < 0) {
        TRACE(0, fmt_s, msg_failed);
        if (t->target_fd != -1)
            unlink(t->target);
        if (!(t->flags & 0x200)) {
            nv_lock(t->mutex, msg_track_mutex, src_file, 1624);
            t->flags |= 0x2000;
            t->copy_done = 1;
            nv_emit(t->owner, 8, &ev, 16);
            nv_unlock(t->mutex, msg_track_mutex);
        }
    } else {
        TRACE(0, fmt_s, msg_complete);
    }
    t->flags &= ~0x100;
    t->copy_done = 1;
    nv_unlock(t->gr_mutex, msg_gr_mutex);
    nv_lock(t->mutex, msg_track_mutex, src_file, 1636);
    nv_emit(t->owner, 5, &t->start, 8);
    nv_unlock(t->mutex, msg_track_mutex);
    nvaudio_emit_status(t);
    t->target_fd = -1;
    t->copy_thread = -1;
    pthread_detach(pthread_self());
    pthread_exit(0);
    return 0;
}
