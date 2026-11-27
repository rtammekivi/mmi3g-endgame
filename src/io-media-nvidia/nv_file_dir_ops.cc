/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZNSs7replaceEjjPKcj=0x080454ec */
#include <string>

struct fr_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fr_trace fr_trace_obj __asm__("d_083807ac");
extern char fr_trace_guard __asm__("d_0838079c");

extern "C" void *_Znaj(unsigned int n);
void fr_trace_print(fr_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void fr_trace_tcf(void) __asm__("FUN_0819d680");
const char *fr_error_string(int hr) __asm__("FUN_080bbbc0");

static inline fr_trace *fr_trace_get(void)
{
    if (fr_trace_guard == 0) {
        fr_trace *t = &fr_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        fr_trace_guard = 1;
        atexit(fr_trace_tcf);
    }
    return &fr_trace_obj;
}

extern const char fr_s_set_offset[] __asm__("s_082b9654");
extern const char fr_s_where[] __asm__("s_082b9660");
extern const char fr_s_file[] __asm__("s_082b966c");
extern const char fr_s_pct_s[] __asm__("s_082b969c");
extern const char fr_s_seek_failed[] __asm__("s_082b96a0");
extern const char fr_s_err[] __asm__("s_082b96b8");

struct FrFile {
    virtual int AddRef();
    virtual int Release();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int Seek(long long off, int whence);
};

struct FrDir {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int SetOffset(long long off);
    int x4;
    std::string name;
    FrFile *file;
    long long pos;
};

int fr_dir_close(FrDir *d) __asm__("FUN_0819bba0");
int fr_dir_close(FrDir *d)
{
    if (d->file) {
        d->file->Release();
        d->file = 0;
    }
    return 0;
}

int fr_dir_attach(FrDir *d, FrFile *f) __asm__("FUN_0819bbe0");
int fr_dir_attach(FrDir *d, FrFile *f)
{
    if (d->file && d->file != f) {
        d->file->Release();
        d->file = 0;
    }
    d->file = f;
    f->AddRef();
    d->name.erase();
    d->pos = 0;
    return 0;
}

int fr_dir_prepare(FrDir *d, int a, long long off) __asm__("FUN_0819cda0");

int fr_dir_open(FrDir *d, int a, long long off) __asm__("FUN_0819bc60");
int fr_dir_open(FrDir *d, int a, long long off)
{
    if (fr_dir_prepare(d, a, off) < 0)
        return 0x80000046;
    return d->SetOffset(off);
}

int fr_dir_set_offset(FrDir *d, long long off) __asm__("FUN_0819bca0");
int fr_dir_set_offset(FrDir *d, long long off)
{
    if (__builtin_expect(d->pos != off, 1)) {
        int r = d->file->Seek(off, 0);
        if (__builtin_expect(r < 0, 1)) {
            fr_trace_print(fr_trace_get(), 1, fr_s_where, fr_s_file, 105, fr_s_set_offset);
            fr_trace_print(fr_trace_get(), 1, fr_s_pct_s, fr_s_seek_failed);
            fr_trace_print(fr_trace_get(), 1, fr_s_err, fr_error_string(r));
            return r;
        }
        d->pos = off;
    }
    return 0;
}

int fr_dir_get_offset(FrDir *d, long long *off) __asm__("FUN_0819be40");
int fr_dir_get_offset(FrDir *d, long long *off)
{
    *off = d->pos;
    return 0;
}
