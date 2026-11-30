/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct nv_surface;

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" int atexit(void (*fn)(void));
extern "C" void *_Znaj(unsigned int n);
void nv_trace_tcf(void) __asm__("FUN_080a0d20");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
int nvma_surface_clear(nv_surface *s, int a, unsigned b, unsigned c, unsigned d, unsigned e) __asm__("FUN_0814a980");

void nedl_render_black_bar(void *self, nv_surface *s, int a) __asm__("FUN_0809e8e0");

extern const char s_black_bar_failed[] __asm__("s_082a5948");

static inline nv_trace *nv_trace_get()
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_trace_tcf);
    }
    return &nv_trace_obj;
}

void nedl_render_black_bar(void *self, nv_surface *s, int a)
{
    if (nvma_surface_clear(s, a, 0xff000000, 0xff000000, 0xff000000, 0xff000000) == 0)
        nv_trace_print(nv_trace_get(), 1, s_black_bar_failed);
}
