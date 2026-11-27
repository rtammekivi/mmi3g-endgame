/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c read=0x08045714 memcpy=0x0804524c __get_errno_ptr=0x08045684 strerror=0x080450b4 */
extern "C" {
int atexit(void (*f)(void));
void *_Znaj(unsigned int n);
int read(int fd, void *buf, unsigned n);
void *memcpy(void *d, const void *s, unsigned n);
int *__get_errno_ptr(void);
char *strerror(int e);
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

void nv_file_trace_tcf(void) __asm__("FUN_081716e0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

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
        atexit(nv_file_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_read_err[] __asm__("s_082b6aa0");

struct NvFileBuf {
    unsigned count;
    unsigned off;
    char *buf;
    int eof;
};

struct NvFile {
    void *vptr;
    int x4[5];
    int fd;
    NvFileBuf b;
    long long pos;
    long long size;
};

int nv_file_read_buf(NvFile *f, char *dst, unsigned *len) __asm__("FUN_08171340");
int nv_file_read_buf(NvFile *f, char *dst, unsigned *len)
{
    unsigned done = 0;
    unsigned want = *len;

    if (f->b.eof && __builtin_expect(f->b.count == 0, 0)) {
        *len = done;
        return 0x8000001c;
    }
    while (want) {
        unsigned n = f->b.count;
        if (n == 0) {
            f->b.count = 0x10000;
            int r = read(f->fd, f->b.buf, 0x10000);
            if (r == -1) {
                f->b.eof = 1;
                *len = 0;
                f->b.count = 0;
                int e = *__get_errno_ptr();
                nv_trace_print(nv_trace_get(), 1, s_read_err, f->fd, e, strerror(e));
                return 0x8000000a;
            }
            f->b.count = r;
            if (r != 0x10000)
                f->b.eof = 1;
            f->b.off = 0;
            n = f->b.count;
        }
        if (want <= n) {
            memcpy(dst + done, f->b.buf + f->b.off, want);
            f->b.off += want;
            f->b.count -= want;
            break;
        }
        if (f->b.eof) {
            memcpy(dst + done, f->b.buf + f->b.off, n);
            done += f->b.count;
            *len = done;
            f->b.off = 0;
            f->b.count = 0;
            return 0x8000001c;
        }
        memcpy(dst + done, f->b.buf + f->b.off, n);
        want -= f->b.count;
        f->b.off += f->b.count;
        done += f->b.count;
        f->b.count = 0;
    }
    return 0;
}
