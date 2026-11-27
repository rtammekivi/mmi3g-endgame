/* asmtree-cflags: -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: atexit=0x08045b1c */
inline void *operator new(unsigned, void *p) { return p; }

extern "C" int atexit(void (*fn)(void));

struct sv_alloc {
    sv_alloc() throw() {}
    ~sv_alloc() throw() {}
};

struct sv_vec {
    int *b, *e, *c;
    sv_vec(const sv_alloc &) : b(0), e(0), c(0) {}
};

extern sv_vec sv_obj __asm__("d_08380f90");
extern char sv_guard __asm__("d_08380f88");

void sv_tcf(void) __asm__("FUN_080afc20");

void sv_nop(void) __asm__("FUN_080acae0");
void sv_nop(void)
{
}

int sv_get(sv_vec **p) __asm__("FUN_080acb00");
int sv_get(sv_vec **p)
{
    if (__builtin_expect(sv_guard == 0, 0)) {
        new (&sv_obj) sv_vec(sv_alloc());
        sv_guard = 1;
        atexit(sv_tcf);
    }
    if (p == 0)
        return 0x8000000e;
    *p = &sv_obj;
    return 0;
}
