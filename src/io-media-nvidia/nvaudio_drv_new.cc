/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: _ZN9nv_deviceC1Ev=0x08052ea8 _Znwj=0x08045c60 _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 */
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

struct nv_device {
    nv_device();
    char b[8];
};

struct nv_drv {
    void *x0;
    void *busy;
    int kind;
    unsigned tracks;
    unsigned inputs;
    char mutex[8];
    struct nv_device *dev;
};

struct nv_parent {
    char pad[8];
    void **config;
};

extern const char fmt_s[] __asm__("s_0829819c");
extern const char msg_drv_new[] __asm__("s_08299998");
extern const char msg_drv_init[] __asm__("s_082999ac");
extern const char key_tracks[] __asm__("s_082999cc");
extern const char key_inputs[] __asm__("s_082999d8");

extern "C" {
long time(long *t);
char *ctime(const long *t);
int pthread_self(void);
int printf(const char *fmt, ...);
void *calloc(unsigned n, unsigned size);
void free(void *p);
long atol(const char *s);
int pthread_mutex_init(void *m, void *attr);
}
const char *config_get(void *config, const char *key) __asm__("FUN_080781c0");
void nv_global_init(void) __asm__("FUN_08057bc4");

struct nv_drv *nv_drv_new(struct nv_parent *p) __asm__("FUN_08058104");

struct nv_drv *nv_drv_new(struct nv_parent *p)
{
    struct nv_drv *d;
    int r;
    void *config;
    const char *s;
    unsigned n;

    TRACE(0, fmt_s, msg_drv_new);
    d = (struct nv_drv *)calloc(1, 32);
    if (d) {
        r = pthread_mutex_init(d->mutex, 0);
        if (r == 0) {
            d->x0 = d->busy = 0;
            TRACE(0, fmt_s, msg_drv_init);
            nv_global_init();
            d->dev = new nv_device;
            d->tracks = 8;
            d->inputs = 10;
            config = *p->config;
            s = config_get(config, key_tracks);
            if (s && (n = atol(s)) && n <= 0x7ffe)
                d->tracks = n;
            s = config_get(config, key_inputs);
            if (s && (n = atol(s)) && n <= 0x7ffe)
                d->inputs = n;
            return d;
        }
        free(d);
    }
    return 0;
}

__asm__(".set _ZN9nv_deviceC1Ev, FUN_08052ea8");
