/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c open=0x08045d38 strcpy=0x08044fb8 mmap=0x08045438 mem_offset=0x08045a08 getenv=0x08045198 atoi=0x08045ca8 close=0x08045e10 munmap=0x08045108 */
extern "C" {
int atexit(void (*f)(void));
void *_Znaj(unsigned int n);
int open(const char *path, int flags, ...);
char *strcpy(char *d, const char *s);
void *mmap(void *addr, unsigned len, int prot, int flags, int fd, long off);
int mem_offset(const void *addr, int fd, unsigned len, long *off, unsigned *contig);
char *getenv(const char *name);
int atoi(const char *s);
int close(int fd);
int munmap(void *addr, unsigned len);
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

extern const char s_atapi_open_failed[] __asm__("s_082b795c");
extern const char s_atapi_mem_offset_failed[] __asm__("s_082b7914");
extern const char s_atapi_mmap_failed[] __asm__("s_082b793c");
extern const char s_atapi_retry_timeout[] __asm__("s_082b78fc");

struct NvtiAtapiQnx {
    void *vt;
    void *rvt;
    int ref;
    int fd;
    char path[0x114 - 16];
    void *mem;
    long mem_phys;
    int x11c;
    int retry_timeout;
    int Open(const char *path) __asm__("FUN_0817c800");
    int Close() __asm__("FUN_0817ca20");
};

int NvtiAtapiQnx::Open(const char *path)
{
    NvtiAtapiQnx *a = this;
    a->fd = open(path, 0);
    if (__builtin_expect(a->fd == -1, 0)) {
        nv_trace_print(nv_trace_get(), 1, s_atapi_open_failed, path);
        return 0x8000000b;
    }
    strcpy(a->path, path);
    if (a->mem == 0) {
        a->mem = mmap(0, 0x1000, 0xb00, 0xf0000, -1, 0);
        if (__builtin_expect(a->mem == (void *)-1, 0)) {
            nv_trace_print(nv_trace_get(), 1, s_atapi_mmap_failed);
            return 0x8000000b;
        }
        if (__builtin_expect(mem_offset(a->mem, -1, 0x1000, &a->mem_phys, 0) != 0, 0)) {
            nv_trace_print(nv_trace_get(), 1, s_atapi_mem_offset_failed);
            return 0x8000000b;
        }
    }
    const char *s = getenv(s_atapi_retry_timeout);
    if (s)
        a->retry_timeout = atoi(s);
    else
        a->retry_timeout = 30;
    return 0;
}

int NvtiAtapiQnx::Close()
{
    NvtiAtapiQnx *a = this;
    if (a->fd != -1) {
        close(a->fd);
        a->fd = -1;
    }
    if (a->mem) {
        munmap(a->mem, 0x1000);
        a->mem = 0;
        a->mem_phys = 0;
    }
    return 0;
}
