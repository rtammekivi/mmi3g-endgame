/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c open=0x08045d38 close=0x08045e10 devctl=0x08045690 usleep=0x080451f8 clock_gettime=0x08044fac puts=0x080452ac */
extern "C" {
struct timespec {
    long tv_sec;
    long tv_nsec;
};
int atexit(void (*f)(void));
void *_Znaj(unsigned int n);
int open(const char *path, int flags, ...);
int close(int fd);
int devctl(int fd, int dcmd, void *data, int nbytes, int *info);
int usleep(unsigned us);
int clock_gettime(int id, struct timespec *ts);
int puts(const char *s);
}

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nvti_atapi_trace_tcf(void) __asm__("FUN_0817e080");

static inline nv_trace *nv_trace_get_z(int z)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = z;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nvti_atapi_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nvti_atapi_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_atapi_decrypt_method_failed[] __asm__("s_082b79e4");
extern const char s_atapi_decrypt_key_failed[] __asm__("s_082b7a1c");
extern const char s_atapi_decrypt_disable_failed[] __asm__("s_082b7a50");
extern const char s_atapi_clk_stop[] __asm__("s_082b7a88");
extern const char s_atapi_open_retry[] __asm__("s_082b7aa0");
extern const char s_atapi_clk_start[] __asm__("s_082b7ad8");
extern const char s_atapi_reopen_failed[] __asm__("s_082b7af0");

struct NvtiAtapiKey {
    int len;
    unsigned char data[0x100];
};

struct NvtiAtapiQnx {
    void *vt;
    void *rvt;
    int ref;
    int fd;
    char path[0x114 - 16];
    void *mem;
    long mem_phys;
    int status;
    unsigned retry_timeout;
    int SetKey(const unsigned char *key) __asm__("FUN_0817cda0");
    int Disable() __asm__("FUN_0817cf20");
    void ClearStatus() __asm__("FUN_0817d140");
    int Reset() __asm__("FUN_0817d160");
    int GetStatus() __asm__("FUN_0817d240");
};

int NvtiAtapiQnx::Disable()
{
    struct timespec ts[2];
    volatile int retry = 0;
    int failed;

    if (clock_gettime(0, &ts[0]) == -1)
        puts(s_atapi_clk_start);
    register int zero __asm__("r13") = 0;
    do {
        struct timespec *t = ts;
        int r = devctl(fd, 0x1000, 0, 0, (int *)zero);
        failed = 0;
        if (r != 0) {
            nv_trace_print(nv_trace_get_z(zero), 1, s_atapi_decrypt_disable_failed, r);
            failed = 1;
            close(fd);
            fd = -1;
            usleep(250000);
            fd = open(path, 0);
            if (fd == -1)
                nv_trace_print(nv_trace_get(), 1, s_atapi_open_retry, path, retry);
            retry++;
        }
        if (clock_gettime(0, t + 1) == -1)
            puts(s_atapi_clk_stop);
        if (ts[1].tv_sec - ts[0].tv_sec > retry_timeout) {
            status = zero;
            return 0x8000000a;
        }
    } while (failed);
    return 0;
}
