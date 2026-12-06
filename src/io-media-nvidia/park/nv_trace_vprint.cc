/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 atexit=0x08045b1c */
struct au_lock {
    int d[2];
    au_lock(void *m);
    ~au_lock();
};
__asm__(".set _ZN7au_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7au_lockD1Ev, FUN_08165740");

struct nv_trace {
    int x0;
    void (*x4)(char *, int);
    int level;
    int size;
    char *buf;
};

extern char nv_trace_mutex_guard __asm__("d_083807a4");
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" int atexit(void (*f)(void));
void nv_mutex_init(void *m) __asm__("FUN_08165320");
void nv_mutex_tcf(void) __asm__("FUN_080a0d60");
int nv_vsprintf(char *buf, const char *fmt, __builtin_va_list ap) throw() __asm__("FUN_08045048");
void nv_trace_emit(nv_trace *t, char *buf, int n) __asm__("FUN_08162ec0");

void nv_trace_vprint(nv_trace *t, int level, const char *fmt, __builtin_va_list ap) __asm__("FUN_080a29e0");
void nv_trace_vprint(nv_trace * const t, int level, const char *fmt, __builtin_va_list ap)
{
    if (fmt && level <= t->level) {
        if (!nv_trace_mutex_guard) {
            nv_mutex_init(&nv_mutex_obj);
            nv_trace_mutex_guard = 1;
            atexit(nv_mutex_tcf);
        }
        au_lock l(&nv_mutex_obj);
        int n = nv_vsprintf(t->buf, fmt, ap);
        if (n >= 0) {
            if (t->x4)
                t->x4(t->buf, n);
            else if (t->x0)
                nv_trace_emit(t, t->buf, n);
        }
    }
}
