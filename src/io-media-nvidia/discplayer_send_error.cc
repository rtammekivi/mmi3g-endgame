/* asmtree-cflags: -O0 -fomit-frame-pointer */
struct dbg {
    char pad[0x38];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACE(fmt, ...) \
    if (DBG->verbose > 0) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct dp_event {
    int code;
    int x4;
    int x8;
    int xc;
};

struct disc_player {
    int x0;
    int x4;
    int x8;
    unsigned flags;
    void *owner;
    int x14;
    char mutex[8];
    char event_mutex[8];
    char pad[0x7c - 40];
    unsigned state;
    char pad2[0x1a8 - 0x80];
    int failed;
};

struct dp_owner {
    int x0;
    int x4;
    struct disc_player *player;
};

extern const char src_file[] __asm__("s_0829c444");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char msg_send_error[] __asm__("s_0829c5c8");
extern const char msg_error_sent[] __asm__("s_0829c600");
extern const char msg_event_mutex[] __asm__("s_0829c614");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int pthread_mutex_lock(void *m);
int pthread_mutex_unlock(void *m);
void *memset(void *d, int c, unsigned n);
char *strdup(const char *s);
int access(const char *path, int mode);
int mkdir(const char *path, int mode);
void free(void *p);
}
void nv_emit(void *owner, int what, void *data, int len) __asm__("FUN_0807b580");
void dp_stop(struct disc_player *p) __asm__("FUN_0806f014");
int dp_mutex_lock(void *m, const char *name, const char *file, int line) __asm__("FUN_08077228");
int dp_mutex_unlock(void *m, const char *name) __asm__("FUN_08077348");
int dp_map_error(unsigned hr) __asm__("FUN_08063e20");
char *nv_strchr(char *s, int c) __asm__("FUN_08062db8");

void dp_send_error(struct disc_player *p, struct dp_event *ev, int fatal) __asm__("FUN_08064470");
void dp_on_error(struct dp_owner *o, unsigned hr) __asm__("FUN_080645c0");
int dp_mkdirs(const char *path) __asm__("FUN_08064650");

void dp_send_error(struct disc_player *p, struct dp_event *ev, int fatal)
{
    TRACE(msg_send_error, ev->code);
    pthread_mutex_lock(p->mutex);
    if (fatal == 1) {
        p->failed = 1;
        p->state &= ~0x80;
        p->state |= 0x100;
    }
    nv_emit(p->owner, 8, ev, 16);
    pthread_mutex_unlock(p->mutex);
    TRACE(fmt_line, msg_error_sent);
    if (fatal == 1)
        dp_stop(p);
}

void dp_on_error(struct dp_owner *o, unsigned hr)
{
    struct dp_event ev;

    memset(&ev, 0, 16);
    ev.code = dp_map_error(hr);
    dp_mutex_lock(o->player->event_mutex, msg_event_mutex, src_file, 347);
    dp_send_error(o->player, &ev, 1);
    dp_mutex_unlock(o->player->event_mutex, msg_event_mutex);
}

int dp_mkdirs(const char *path)
{
    char *s;
    char *dup;

    dup = strdup(path);
    s = dup + 1;
    while ((s = nv_strchr(s, '/')) != 0) {
        *s = 0;
        if (access(dup, 0) != 0 && mkdir(dup, 0777) != 0) {
            free(dup);
            return -1;
        }
        *s++ = '/';
    }
    free(dup);
    return 0;
}
