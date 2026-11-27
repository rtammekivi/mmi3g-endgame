/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: pthread_create=0x08045090 pthread_mutex_unlock=0x08045a5c _ZdaPv=0x08045984 */
extern "C" {
int pthread_create(void *t, void *a, void *(*f)(void *), void *p) __attribute__((weak));
int pthread_mutex_unlock(void *m);
}
void operator delete[](void *p);

struct fq_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern fq_trace fq_trace_obj __asm__("d_083807ac");
extern char fq_static_obj __asm__("d_08380ee0");

static inline bool FQ_FAILED(int r) { return r < 0; }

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

struct FqFile {
    void *vt;
    int x4;
    FqDev *dev;
};

int fq_stop(FqFile *f) __asm__("FUN_08197c60");
int fq_stop(FqFile *f)
{
    int r;
    do {
        r = f->dev->Stop();
        if (!FQ_FAILED(r))
            break;
    } while (f->dev->CanRetry());
    return r;
}

static void *const fq_active_ptr = (void *)&pthread_create;

static inline int fq_active(void)
{
    return fq_active_ptr != 0;
}

int fq_mutex_unlock(void *m) __asm__("FUN_08197ca0");
int fq_mutex_unlock(void *m)
{
    if (fq_active())
        return pthread_mutex_unlock(m);
    return 0;
}

void fq_trace_tcf(void) __asm__("FUN_08197ce0");
void fq_trace_tcf(void)
{
    if (fq_trace_obj.buf)
        delete[] fq_trace_obj.buf;
}

void fq_static_dtor(void *p) __asm__("FUN_08165400");

void fq_static_tcf(void)
{
    fq_static_dtor(&fq_static_obj);
}

int fq_ev_a(char *p, int a, int b, int c) __asm__("FUN_08195440");
int fq_ev_b(char *p, int a, int b, int c) __asm__("FUN_081958a0");
int fq_rs(char *p, int a, int b, int c) __asm__("FUN_081971a0");

int fq_thunk_ev_a(char *p, int a, int b, int c)
{
    return fq_ev_a(p - 4, a, b, c);
}

int fq_thunk_ev_b(char *p, int a, int b, int c)
{
    return fq_ev_b(p - 4, a, b, c);
}

int fq_thunk_rs(char *p, int a, int b, int c)
{
    return fq_rs(p - 4, a, b, c);
}
