/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __divdi3_i4=0x08045630 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
}

void cdx_trace_tcf(void) __asm__("FUN_081a46e0");
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void nv_trace_print(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");

extern const char s_cdx_invalid_pos[] __asm__("s_082b9bfc");
extern const char s_cdx_new_pos[] __asm__("s_082b9bd4");
extern const char s_cdx_set_position[] __asm__("s_082b9bc8");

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
        atexit(cdx_trace_tcf);
    }
    return &nv_trace_obj;
}

struct cdx_sdemux {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual int flush(int x);
    char pad4[0x118 - 4];
    unsigned int size;
    char pad11c[0x138 - 0x11c];
    unsigned int pos;
    unsigned int start;
    unsigned int end;
    int SetPosition(long long t, int seek) __asm__("FUN_081a3ae0");
};

int cdx_sdemux::SetPosition(long long t, int seek)
{
    long long s = t * 44100 / 90000;
    unsigned int p = 0xffffffff;
    if (s >= 0)
        p = (unsigned int)(s * 4);
    int flush_it = 0;

    if (__builtin_expect(seek, 1) && end) {
        flush_it = 1;
        if (__builtin_expect(p >= size, 0)) {
            nv_trace_print(nv_trace_get(), 1, s_cdx_invalid_pos);
            return 0x8000000f;
        }
    } else if (p < start || p >= (end ? end : size)) {
        nv_trace_print(nv_trace_get(), 1, s_cdx_invalid_pos);
        return 0x8000000f;
    }
    pos = p / 2352 * 2352;
    nv_trace_nop(nv_trace_get(), 3, s_cdx_new_pos, s_cdx_set_position, (unsigned int)t,
                 (unsigned int)(t / 90), pos);
    if (flush_it)
        flush(0);
    return 0;
}
