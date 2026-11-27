/* asmtree-cflags: -gcc=2.95 -O1 */
#include "mediafs.h"

extern const char s_lock_failed[] __asm__("s_08296588");
extern const char s_signal_failed[] __asm__("s_082965b4");
extern const char s_no_resource[] __asm__("s_08296ce8");
extern const char s_bad[] __asm__("s_08296d10");
extern const char s_set_transition[] __asm__("s_08296d18");

struct graph_funcs;

typedef struct {
    long *next_o;
    long *next_o_limit;
    float *next_fp;
    float *next_fp_limit;
    long *next_stack;
} va_list;

#define va_start(AP, LASTARG) \
    __extension__ ({ \
        (AP).next_fp = (float *)__builtin_saveregs(); \
        (AP).next_fp_limit = (AP).next_fp + (__builtin_args_info(1) < 8 ? 8 - __builtin_args_info(1) : 0); \
        (AP).next_o = (long *)(AP).next_fp_limit; \
        (AP).next_o_limit = (AP).next_o + (__builtin_args_info(0) < 4 ? 4 - __builtin_args_info(0) : 0); \
        (AP).next_stack = (long *)__builtin_next_arg(LASTARG); \
    })

struct mfs_param {
    char pad[4];
    unsigned short off;
    char name[8];
    unsigned char count;
    char values[37];
};

struct mfs_trans {
    int a;
    int b;
    long long t;
};

int pthread_mutex_lock(struct pthread_mutex *m);
int pthread_mutex_unlock(struct pthread_mutex *m);
int pthread_cond_signal(struct pthread_cond *c);
unsigned strlen(const char *s);
char *strncpy(char *d, const char *s, unsigned n);
int snprintf(char *buf, unsigned n, const char *fmt, ...);
void mfs_error(struct mfs *m, int code, const char *fmt, ...) __asm__("FUN_0804a7a0");
const struct mfs_param *mfs_find_param(const char *name) __asm__("FUN_08046120");

int mfs_get_param(struct mfs *m, const char *name, char *buf, int len) __asm__("FUN_0804a380");
int mfs_set_transition(struct mfs *m, const struct mfs_trans *t) __asm__("FUN_0804a480");

static inline int mfs_signal(struct mfs *m, const char *who)
{
    int r;

    if ((r = pthread_cond_signal(&m->cond)) != 0) {
        mfs_error(m, 1, s_signal_failed, who, r);
        return -1;
    }
    return 0;
}

static inline int mfs_lock(struct mfs *m)
{
    int r;

    if ((r = pthread_mutex_lock(&m->mutex)) != 0) {
        mfs_error(m, 1, s_lock_failed, r);
        return -1;
    }
    return 0;
}

int mfs_get_param(struct mfs *m, const char *name, char *buf, int len)
{
    const struct mfs_param *p;
    const char *v;
    unsigned char i;
    int r;

    p = mfs_find_param(name);
    if (p == 0) {
        mfs_error(m, 0x10001, s_no_resource);
        r = -1;
    } else {
        pthread_mutex_lock(&m->mutex);
        i = ((unsigned char *)m)[p->off];
        if (i >= p->count)
            r = snprintf(buf, len, s_bad, i);
        else {
            v = p->values;
            while (i != 0) {
                v += strlen(v) + 1;
                i--;
            }
            strncpy(buf, v, len);
            r = strlen(v) + 1;
        }
        pthread_mutex_unlock(&m->mutex);
    }
    return r;
}

int mfs_set_transition(struct mfs *m, const struct mfs_trans *t)
{
    if (mfs_lock(m) == 0) {
        m->xf8 = t->t;
        if (mfs_signal(m, s_set_transition) != -1) {
            pthread_mutex_unlock(&m->mutex);
            return 0;
        }
        pthread_mutex_unlock(&m->mutex);
    }
    return -1;
}

extern const char s_no_file[] __asm__("s_08296d38");
extern const char s_meta_error[] __asm__("s_08296d60");

struct mfs_meta {
    long long id;
    void *values;
    void *keys;
};

int FUN_0807da80(char **bufs, const char *file);

int mfs_get_transition(struct mfs *m, struct mfs_trans *t) __asm__("FUN_0804a560");
int mfs_get_outputs(struct mfs *m, int *n) __asm__("FUN_0804a5a0");
struct mfs_meta *mfs_get_metadata(struct mfs *m, const char *file, struct mfs_meta *md) __asm__("FUN_0804a5c0");
void mfs_release_metadata(struct mfs *m) __asm__("FUN_0804a6c0");

int mfs_get_transition(struct mfs *m, struct mfs_trans *t)
{
    t->t = m->xf8;
    t->a = 0;
    t->b = 0;
    return 0;
}

int mfs_get_outputs(struct mfs *m, int *n)
{
    *n = 2;
    return 0;
}

struct mfs_meta *mfs_get_metadata(struct mfs *m, const char *file, struct mfs_meta *md)
{
    pthread_mutex_lock(&m->mutex);
    if (file == 0 && m->state == 0) {
        mfs_error(m, 0x20002, s_no_file);
        pthread_mutex_unlock(&m->mutex);
        return 0;
    }
    if (file != 0) {
        if (FUN_0807da80(m->ptrb, file) == 0) {
            md->id = 0;
            md->keys = m->pe20;
            md->values = m->ptrb;
        } else {
            mfs_error(m, 0x20002, s_meta_error, file);
            return 0;
        }
    } else {
        md->id = m->xb0;
        md->keys = m->x188;
        if (m->flags & 0x10)
            md->values = m->ptra;
    }
    return md;
}

void mfs_release_metadata(struct mfs *m)
{
    pthread_mutex_unlock(&m->mutex);
}

extern const char s_2wire[] __asm__("s_08296560");
extern const char s_metadata_timeout[] __asm__("s_08296e44");
extern const char s_setting_missing[] __asm__("s_08296e58");
extern const struct graph_funcs mfs_graph_funcs __asm__("d_08296e18");
extern unsigned mfs_tick_ms __asm__("d_083806f0");

struct mfs_cfg {
    int x0;
    void *config;
};

struct mfs_errinfo {
    int code;
    int a;
    int b;
    int c;
};

unsigned long strtoul(const char *s, char **end, int base);
void mfs_log(const char *mod, int level, const char *fmt, ...) __asm__("FUN_0807c420");
const char *config_get(void *config, const char *key) __asm__("FUN_080781c0");
int graph_register(void *dll, const struct graph_funcs *funcs, struct mfs_cfg *cfg) __asm__("FUN_08078b00");
void graph_verror(int h, struct mfs_errinfo *e, const char *fmt, va_list ap) __asm__("FUN_0807c4a0");

int mfs_dll_init(void *dll, struct mfs_cfg *cfg) __asm__("FUN_0804a6e0");

int mfs_dll_init(void *dll, struct mfs_cfg *cfg)
{
    const char *s;
    char *end;
    long v;

    s = config_get(cfg->config, s_metadata_timeout);
    if (s == 0 || (v = strtoul(s, &end, 0)) < 0 || v > 0x7fffffff || *end != 0) {
        mfs_log(s_2wire, 2, s_setting_missing, s_metadata_timeout);
        return -1;
    }
    mfs_tick_ms = v;
    return graph_register(dll, &mfs_graph_funcs, cfg);
}

void mfs_error(struct mfs *m, int code, const char *fmt, ...)
{
    struct mfs_errinfo e = { code };
    va_list ap;

    va_start(ap, fmt);
    graph_verror(m->x4, &e, fmt, ap);
}
