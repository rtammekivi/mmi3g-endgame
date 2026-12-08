/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce= */
/* asmtree-syms: fprintf=0x0804557c _Stderr=0x08380678 fopen=0x08045930 fclose=0x08045990 strcat=0x080455a0 strerror=0x080450b4 __get_errno_ptr=0x08045684 _Znaj=0x08044fdc atexit=0x08045b1c _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 _ZN18CNvFileHandleLinuxC1EPKcP4FILEi=0x08171f20 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
extern const char nv_rc_expr[] __asm__("s_082b6f14");
extern const char nv_rc_fmt[] __asm__("s_082b6f38");
extern const char nv_rc_file[] __asm__("s_082b6f58");
#include "nv_file_handle.h"

extern "C" {
namespace std {
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
}
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *fp);
char *strerror(int e);
int *__get_errno_ptr(void) __attribute__((__const__));
int atexit(void (*f)(void));
void *_Znaj(unsigned int n);
}
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
using std::strcpy;
using std::strcat;

void *operator new(unsigned n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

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
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");
void nv_fs_trace_tcf(void) __asm__("FUN_08172960");

struct nv_place {
};
inline void *operator new(unsigned int, void *p, nv_place) { return p; }

struct NvTraceInit {
    int x0;
    int x4;
    int level;
    const int size;
    char *buf;
    NvTraceInit() : x0(1), x4(0), level(3), size(0x2000), buf(new char[0x2000]) {}
};

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        new (&nv_trace_obj, nv_place()) NvTraceInit;
        nv_trace_guard = 1;
        atexit(nv_fs_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_t[] __asm__("s_082b6f78");
extern const char s_using[] __asm__("s_082b6f7c");
extern const char s_open_err[] __asm__("s_082b6f98");
extern const char s_b[] __asm__("s_082b6fd4");

int nv_fs_url_find(const char *path, void **h) __asm__("FUN_08183820");
int nv_fs_url_open(const char *path, int access, int mode, INvFile::IHandle **out, void *h, int x) __asm__("FUN_08183b00");

int nv_fs_open(NvFs *fs, const char *path, int access, int mode, INvFile::IHandle **out, int x) __asm__("FUN_081719e0");
int nv_fs_open(NvFs *fs, const char *path, int access, int mode, INvFile::IHandle **out, int x)
{
    if (!out)
        return 0x8000000e;
    if (!path || !*path)
        return 0x8000000a;
    void *h = 0;
    if (nv_fs_url_find(path, &h))
        return nv_fs_url_open(path, access, mode, out, h, x);
    if ((unsigned)mode > 3)
        return 0x8000000a;
    char m[16];
    switch (mode) {
    case 0:
        strcpy(m, "r");
        break;
    case 1:
        strcpy(m, "w");
        break;
    case 2:
        strcpy(m, "r+");
        break;
    case 3:
        strcpy(m, "a");
        break;
    }
    switch (__builtin_expect(access, 1)) {
    case 0:
        strcat(m, s_b);
        break;
    case 1:
        strcat(m, s_t);
        break;
    default:
        return 0x8000000a;
    }
    FILE *fp = fopen(path, m);
    if (!fp) {
        const int &err = int(*__get_errno_ptr());
        nv_trace_print(nv_trace_get(), 1, s_open_err, path, m, err, strerror(err));
        return 0x8000000a;
    }
    nv_trace_nop(nv_trace_get(), 3, s_using);
    INvFile::IHandle *ih = new (std::nothrow) CNvFileHandleLinux(path, fp, mode != 0);
    *out = ih;
    if (!ih) {
        fclose(fp);
        return 0x80000010;
    }
    return 0;
}
