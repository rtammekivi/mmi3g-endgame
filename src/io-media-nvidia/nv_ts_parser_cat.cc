/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void ft_ts_trace_tcf(void) __asm__("FUN_081c0220");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(ft_ts_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_on_cat[] __asm__("s_082b9fcc");
extern const char s_on_tsd[] __asm__("s_082b9ff0");

struct CNvTransportSectionFilter;

struct CNvTransportParser {
    int OnCATSection(CNvTransportSectionFilter *f) __asm__("FUN_081adc40");
    int OnTSDSection(CNvTransportSectionFilter *f) __asm__("FUN_081adce0");
};

int CNvTransportParser::OnCATSection(CNvTransportSectionFilter *f)
{
    nv_trace_nop(nv_trace_get(), 3, s_on_cat);
    return 0;
}

int CNvTransportParser::OnTSDSection(CNvTransportSectionFilter *f)
{
    nv_trace_nop(nv_trace_get(), 3, s_on_tsd);
    return 0;
}
