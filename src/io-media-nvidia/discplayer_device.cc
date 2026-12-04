/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN6nv_uniC1Ev=0x08062fd8 _ZN6nv_uniD1Ev=0x08062e08 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct dbg {
    char pad[0x30];
    unsigned char region;
    char pad1[0x38 - 0x31];
    int verbose;
};

#define DBG ((volatile struct dbg *)0x08380734)
#define DBG_TIME ((long *)0x083807f8)

#define TRACEL(level, fmt, ...) \
    if (DBG->verbose > level) \
        printf(fmt, ctime((*DBG_TIME = time(0), DBG_TIME)) + 11, pthread_self(), __VA_ARGS__); \
    else \
        DBG->verbose = DBG->verbose

struct nv_uni {
    nv_uni();
    ~nv_uni();
    void *p;
};

struct graph_err {
    int code;
    int a;
    long long b;
};

struct iom_graph {
    int x0;
    int x4;
    unsigned long long track;
    void *owner;
    void *err_handle;
    char pad[0x48 - 0x18];
    char *device;
    char pad1[0x7c - 0x4c];
    unsigned flags;
    char pad2[0xb0 - 0x80];
    int titles;
    char pad3[0x1a8 - 0xb4];
    unsigned state;
};

extern const char str_cd0[] __asm__("s_0829c528");
extern const char fmt_line[] __asm__("s_0829c534");
extern const char fmt_set_device[] __asm__("s_0829f588");
extern const char fmt_region[] __asm__("s_0829f5ac");
extern const char path_audio_ts[] __asm__("s_0829f600");
extern const char msg_trackplayer[] __asm__("s_0829f620");
extern const char msg_set_device_out[] __asm__("s_0829f664");
extern const char msg_device_playing[] __asm__("s_0829f670");
extern const char msg_set_device_failed[] __asm__("s_0829f69c");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
int access(const char *path, int mode);
void free(void *p);
char *strdup(const char *s);
}
void graph_error(void *h, struct graph_err *e, const char *msg, ...) __asm__("FUN_0807c5e0");
int discplayer_check_region(struct iom_graph *g, const char *dev) __asm__("FUN_080743b0");

int discplayer_set_device(struct iom_graph *g, const char *dev) __asm__("FUN_08074480");
int discplayer_get_titles(struct iom_graph *g, int *n) __asm__("FUN_0807489c");

int discplayer_set_device(struct iom_graph *g, const char *dev)
{
    struct graph_err err;

    err.a = 0;
    err.b = 0;
    TRACEL(0, fmt_set_device, dev);
    TRACEL(0, fmt_region, DBG->region, 0);
    if (access(path_audio_ts, 0) == 0) {
        TRACEL(0, fmt_line, msg_trackplayer);
        g->flags |= 4;
    } else
        g->flags &= ~4;
    if (g->state <= 1) {
        if (discplayer_check_region(g, dev))
            return -1;
        nv_uni name;
        free(g->device);
        g->device = strdup(str_cd0);
        TRACEL(0, fmt_line, msg_set_device_out);
        return 0;
    }
    err.code = 0x20002;
    graph_error(g->err_handle, &err, msg_device_playing);
    TRACEL(0, fmt_line, msg_set_device_failed);
    return -1;
}

int discplayer_get_titles(struct iom_graph *g, int *n)
{
    *n = g->titles;
    return 0;
}

__asm__(".set _ZN6nv_uniC1Ev, FUN_08062fd8\n.set _ZN6nv_uniD1Ev, FUN_08062e08");
