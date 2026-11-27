/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: printf=0x0804503c atexit=0x08045b1c */
extern "C" int printf(const char *fmt, ...);
extern "C" int atexit(void (*f)(void));

struct CNvThreadingQnx {
    char d[8];
};

extern CNvThreadingQnx nv_threading_obj __asm__("d_08382358");
extern char nv_threading_guard __asm__("d_08382350");

void nv_threading_ctor(CNvThreadingQnx *o) __asm__("FUN_08163120");
void nv_threading_tcf(void) __asm__("FUN_08164840");

void nv_print(void *ctx, const char *s) __asm__("FUN_08162ec0");
void nv_print(void *ctx, const char *s)
{
    printf(s);
}

CNvThreadingQnx *nv_threading_get(void) __asm__("FUN_08162ee0");
CNvThreadingQnx *nv_threading_get(void)
{
    if (__builtin_expect(nv_threading_guard == 0, 0)) {
        nv_threading_ctor(&nv_threading_obj);
        nv_threading_guard = 1;
        atexit(nv_threading_tcf);
    }
    return &nv_threading_obj;
}
