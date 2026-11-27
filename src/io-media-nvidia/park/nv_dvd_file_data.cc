/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c fprintf=0x0804557c _ZNSs4_Rep11_S_terminalE=0x08380540 */
#include <string>

struct fq_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fq_trace fq_trace_obj __asm__("d_083807ac");
extern char fq_trace_guard __asm__("d_0838079c");

extern "C" {
void *_Znaj(unsigned int n);
int fprintf(void *f, const char *fmt, ...);
}
void fq_trace_print(fq_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void fq_trace_tcf(void) __asm__("FUN_08197ce0");
const char *fq_error_string(int hr) __asm__("FUN_080bbbc0");

static inline fq_trace *fq_trace_get(void)
{
    if (__builtin_expect(fq_trace_guard == 0, 0)) {
        fq_trace *t = &fq_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        fq_trace_guard = 1;
        atexit(fq_trace_tcf);
    }
    return &fq_trace_obj;
}

static inline bool FQ_FAILED(int r) { return r < 0; }
static inline bool FQ_SUCCEEDED(int r) { return r >= 0; }

extern const char fq_s_m_pt[] __asm__("s_082b939c");
extern const char fq_s_assert[] __asm__("s_082b93a4");
extern const char fq_s_nvptr_h[] __asm__("s_082b93c4");
extern const char fq_s_get_data[] __asm__("s_082b93f4");
extern const char fq_s_where[] __asm__("s_082b93fc");
extern const char fq_s_file[] __asm__("s_082b9408");
extern const char fq_s_pct_s[] __asm__("s_082b9438");
extern const char fq_s_cd_failed[] __asm__("s_082b943c");
extern const char fq_s_err[] __asm__("s_082b945c");
extern const char fq_s_read_sector[] __asm__("s_082b9464");
extern const char fq_s_file_failed[] __asm__("s_082b9470");

#define FQ_STDERR ((void *)0x08380678)

template <class T> struct FqPtr {
    T *m_pT;
    T *operator->()
    {
        (m_pT) || (fprintf(FQ_STDERR, fq_s_assert, fq_s_nvptr_h, 0x85, fq_s_m_pt) && --*(volatile int *)0);
        return m_pT;
    }
};

struct FqDev {
    virtual int Open(int a, const char *name);
    virtual int Release();
    virtual int Select(unsigned char a, int b);
    virtual int m3();
    virtual int IsReady();
    virtual int Start();
    virtual int m6();
    virtual int Read(int lba, unsigned n, int buf);
    virtual int m8();
    virtual int Flush(int buf);
    virtual int m10();
    virtual int m11();
    virtual int Recover(int lba, unsigned n, int buf);
    virtual int CanRetry();
    virtual int Stop();
};

struct FqSink {
    virtual int m0();
    virtual int Release();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int ReadSector(unsigned lba, int buf);
    virtual int Attach(int a);
    virtual int Reset();
    virtual int SetOpen(int on);
    virtual int Done(int buf, int lba, unsigned n);
};

struct FqFile {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int Open1(int a, int b, int c);
    virtual int Open2(int a, int b, int c);
    virtual int m7();
    virtual int m8();
    virtual int m9();
    virtual int m10();
    virtual int Open3(int a, int b, int c, int d);
    virtual int m12();
    virtual int m13();
    virtual int m14();
    virtual int m15();
    virtual int m16();
    virtual int m17();
    virtual int Extent(int a, int *lba, unsigned *len);
    int x4;
    FqDev *dev;
    std::string name;
    int x10;
    FqPtr<FqSink> sink;
    int x18;
    int open;
    unsigned start;
    int x24;
    unsigned long long pos;
};

int fq_get_data(FqFile *f, long long x, int buf, unsigned long long *got) __asm__("FUN_08196b40");
int fq_get_data(FqFile *f, long long x, int buf, unsigned long long *got)
{
    unsigned lba = f->pos >> 11;
    int r = f->sink->ReadSector(lba, buf);
    *got = 0x800;
    f->pos += 0x800;
    if (__builtin_expect(FQ_FAILED(r), 1)) {
        fq_trace_print(fq_trace_get(), 1, fq_s_where, fq_s_file, 0xf9, fq_s_get_data);
        fq_trace_print(fq_trace_get(), 1, fq_s_pct_s, fq_s_cd_failed);
        fq_trace_print(fq_trace_get(), 1, fq_s_err, fq_error_string(r));
        return r;
    }
    if (f->open && *got == 0x800 && (f->pos & 0x7ff) == 0) {
        r = f->dev->Flush(buf);
        if (FQ_FAILED(r))
            return r;
    }
    return 0;
}

int fq_open(FqFile *f, unsigned char a, int b) __asm__("FUN_08196e40");
int fq_open(FqFile *f, unsigned char a, int b)
{
    f->open = 0;
    int r = f->dev->Open(0, f->name.c_str());
    if (__builtin_expect(FQ_FAILED(r), 1))
        return 0;
    if (!f->dev->IsReady()) {
        f->dev->Release();
        return 0;
    }
    r = f->dev->Select(a, b);
    if (FQ_FAILED(r))
        goto fail;
    r = f->dev->Start();
    if (FQ_FAILED(r))
        goto fail;
    f->open = 1;
    f->sink->SetOpen(f->open);
    return 0;
fail:
    f->dev->Release();
    return r;
}

int fq_read(FqFile *f, int buf, int a) __asm__("FUN_08196fe0");
int fq_read(FqFile *f, int buf, int a)
{
    if (!f->open)
        return 0;
    int lba;
    unsigned len;
    if (!f->Extent(a, &lba, &len))
        return 0x80000046;
    int r = f->sink->Reset();
    if (r < 0)
        return r;
    unsigned n = (len + 0x7ff) >> 11;
    for (;;) {
        r = f->dev->Read(lba, n, buf);
        if (!FQ_FAILED(r) || !f->dev->CanRetry())
            break;
        f->dev->Recover(lba, n, buf);
    }
    if (FQ_FAILED(r) && !f->dev->CanRetry())
        return r;
    if (__builtin_expect(FQ_SUCCEEDED(r), 1))
        f->sink->Done(buf, lba, n);
    return r;
}

int fq_read_sector(FqFile *f, unsigned lba, int buf) __asm__("FUN_081971a0");
int fq_read_sector(FqFile *f, unsigned lba, int buf)
{
    int r = f->sink->ReadSector(lba, buf);
    if (__builtin_expect(FQ_FAILED(r), 1)) {
        fq_trace_print(fq_trace_get(), 1, fq_s_where, fq_s_file, 0x17c, fq_s_read_sector);
        fq_trace_print(fq_trace_get(), 1, fq_s_pct_s, fq_s_file_failed);
        fq_trace_print(fq_trace_get(), 1, fq_s_err, fq_error_string(r));
        return r;
    }
    return 0;
}
