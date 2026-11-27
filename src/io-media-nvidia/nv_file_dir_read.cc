/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <string>

struct fr_rd_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fr_rd_trace fr_rd_trace_obj __asm__("d_083807ac");
extern char fr_rd_trace_guard __asm__("d_0838079c");

extern "C" void *_Znaj(unsigned int n);
void fr_rd_trace_print(fr_rd_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void fr_rd_trace_tcf(void) __asm__("FUN_0819d680");
const char *fr_rd_error_string(int hr) __asm__("FUN_080bbbc0");

static inline fr_rd_trace *fr_rd_trace_get(void)
{
    if (fr_rd_trace_guard == 0) {
        fr_rd_trace *t = &fr_rd_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        fr_rd_trace_guard = 1;
        atexit(fr_rd_trace_tcf);
    }
    return &fr_rd_trace_obj;
}

extern const char fr_rd_s_get_data[] __asm__("s_082b96c0");
extern const char fr_rd_s_where[] __asm__("s_082b9660");
extern const char fr_rd_s_file[] __asm__("s_082b966c");
extern const char fr_rd_s_pct_s[] __asm__("s_082b969c");
extern const char fr_rd_s_read_failed[] __asm__("s_082b96c8");
extern const char fr_rd_s_err[] __asm__("s_082b96b8");

struct FrRdFile {
    virtual int AddRef();
    virtual int Release();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int Seek(long long off, int whence);
    virtual int m6();
    virtual int m7();
    virtual int m8();
    virtual int ReadData(void *buf, int len, int flags, long long *n);
};

struct FrRdDir {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int Select(int a, long long off);
    virtual int SetOffset(long long off);
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int GetData(void *buf, int len, int flags, long long *n);
    int x4;
    std::string name;
    FrRdFile *file;
    long long pos;
};

int fr_rd_get_data(FrRdDir *d, void *buf, int len, int flags, long long *nread) __asm__("FUN_0819cb20");
int fr_rd_get_data(FrRdDir *d, void *buf, int len, int flags, long long *nread)
{
    long long n = 0;
    int r = d->file->ReadData(buf, len, flags, &n);
    *nread = n;
    d->pos += n;
    if (__builtin_expect(r < 0, 1)) {
        if (r == (int)0x8000001c && n != 0)
            return 0;
        if (r != (int)0x8000001c) {
            fr_rd_trace_print(fr_rd_trace_get(), 1, fr_rd_s_where, fr_rd_s_file, 168, fr_rd_s_get_data);
            fr_rd_trace_print(fr_rd_trace_get(), 1, fr_rd_s_pct_s, fr_rd_s_read_failed);
            fr_rd_trace_print(fr_rd_trace_get(), 1, fr_rd_s_err, fr_rd_error_string(r));
        }
        return r;
    }
    return 0;
}

int fr_rd_get_data_at(FrRdDir *d, long long off, int flags, void *buf, int len, long long *nread) __asm__("FUN_0819cd00");
int fr_rd_get_data_at(FrRdDir *d, long long off, int flags, void *buf, int len, long long *nread)
{
    int r = d->SetOffset(off);
    if (__builtin_expect(r < 0, 1))
        return r;
    return d->GetData(buf, len, flags, nread);
}

int fr_rd_get_data_sel(FrRdDir *d, int a, long long off, void *buf, int len, int flags, long long *nread) __asm__("FUN_0819cd40");
int fr_rd_get_data_sel(FrRdDir *d, int a, long long off, void *buf, int len, int flags, long long *nread)
{
    int r = d->Select(a, off);
    if (__builtin_expect(r < 0, 1))
        return r;
    return d->GetData(buf, len, flags, nread);
}

struct FrRdName {
    int x0;
    std::string name;
};

const char *fr_rd_name(FrRdName *p) __asm__("FUN_0819cd80");
const char *fr_rd_name(FrRdName *p)
{
    return p->name.c_str();
}
