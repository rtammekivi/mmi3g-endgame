/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nostdinc -D__GNUC__=3 -D__GNUC_MINOR__=3 -D__LANGUAGE_C -D_LANGUAGE_C -D__QNX__ -D__QNXNTO__ -D__unix__ -D__unix -D__ELF__ -D__SH__ -D__SH4__ -D__sh__ -D__LITTLEENDIAN__ -I.cache/qnx-target/usr/include/c++/3.3.5 -I.cache/qnx-target/usr/include/c++/3.3.5/sh-unknown-nto-qnx6.3.0 -I.cache/qnx-target/usr/include */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZNSsC1ERKSs=0x080451c8 _ZNSs6appendEPKcj=0x08045e70 _ZNSs6assignERKSs=0x080453e4 _ZNSs6assignEPKcj=0x08044fe8 strlen=0x08045d20 memcmp=0x08045828 pthread_create=0x08045090 pthread_mutex_lock=0x08045c48 pthread_mutex_unlock=0x08045a5c _ZNSs4_Rep10_M_destroyERKSaIcE=0x08045da4 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
#include <pthread.h>
#pragma weak pthread_create
static inline int gx_gthr_() { return &pthread_create != 0; }
#define __gthread_active_p(x) gx_gthr_##x()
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

extern const char fr_s_open_file[] __asm__("s_082b96e4");
extern const char fr_s_where[] __asm__("s_082b9660");
extern const char fr_s_file[] __asm__("s_082b966c");
extern const char fr_s_pct_s[] __asm__("s_082b969c");
extern const char fr_s_open_failed[] __asm__("s_082b96f0");
extern const char fr_s_err[] __asm__("s_082b96b8");

struct FrFile {
    virtual int AddRef();
    virtual int Release();
};

struct FrFs {
    virtual int Open(const char *path, int a, int b, FrFile **out, int mode);
};

FrFs *fr_fs_get(void) __asm__("FUN_08170040");

struct FrDir {
    virtual int m0();
    std::string root;
    std::string name;
    FrFile *file;
    long long pos;
};

int fr_dir_open_file(FrDir *d, const char *path) __asm__("FUN_0819cda0");
int fr_dir_open_file(FrDir *d, const char *path)
{
    std::string s;
    if (path[0] != '/' && path[1] != ':') {
        s = d->root + path;
    } else {
        s = path;
    }
    if (d->file == 0 || d->name != s) {
        if (d->file) {
            d->file->Release();
            d->file = 0;
        }
        int r = fr_fs_get()->Open(s.c_str(), 0, 0, &d->file, 1);
        if (__builtin_expect(r < 0, 1)) {
            fr_trace_print(fr_trace_get(), 1, fr_s_where, fr_s_file, 229, fr_s_open_file);
            fr_trace_print(fr_trace_get(), 1, fr_s_pct_s, fr_s_open_failed);
            fr_trace_print(fr_trace_get(), 1, fr_s_err, fr_error_string(r));
            return r;
        }
        d->name = s;
        d->pos = 0;
    }
    return 0;
}
