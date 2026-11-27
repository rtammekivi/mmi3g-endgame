/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: atexit=0x08045b1c _ZdaPv=0x08045984 _ZdlPv=0x08045420 __udivdi3_i4=0x08045bac */
struct dsp_usage {
    int x[1];
};

struct nv_trace {
    char pad[16];
    void *buf;
};

int atexit(void (*fn)(void));
void _ZdaPv(void *p);
void _ZdlPv(void *p);
extern struct dsp_usage dsp_usage_obj __asm__("d_08380fa4");
extern char dsp_usage_guard __asm__("d_08380f9c");
extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char obj_08380ee0[] __asm__("d_08380ee0");
extern char vt_082a69f8[] __asm__("d_082a69f8");

void dsp_usage_ctor(struct dsp_usage *o) __asm__("FUN_080b0320");
void dsp_usage_dtor(struct dsp_usage *o) __asm__("FUN_080b04a0");
void dsp_usage_tcf(void) __asm__("FUN_080b0a20");
void f_08165400(void *o) __asm__("FUN_08165400");
unsigned long long f_08168b40(void) __asm__("FUN_08168b40");

struct dsp_usage *dsp_usage_get0(void) __asm__("FUN_080b0900");
struct dsp_usage *dsp_usage_get0(void)
{
    if (__builtin_expect(dsp_usage_guard == 0, 0)) {
        dsp_usage_ctor(&dsp_usage_obj);
        dsp_usage_guard = 1;
        atexit(dsp_usage_tcf);
    }
    return &dsp_usage_obj;
}

struct dsp_usage *dsp_usage_get(void) __asm__("FUN_080b0960");
struct dsp_usage *dsp_usage_get(void)
{
    if (__builtin_expect(dsp_usage_guard == 0, 0)) {
        dsp_usage_ctor(&dsp_usage_obj);
        dsp_usage_guard = 1;
        atexit(dsp_usage_tcf);
    }
    return &dsp_usage_obj;
}

void nv_trace_free(void) __asm__("FUN_080b09c0");
void nv_trace_free(void)
{
    if (nv_trace_obj.buf != 0)
        _ZdaPv(nv_trace_obj.buf);
}

void tcf_080b0a00(void)
{
    f_08165400(obj_08380ee0);
}

void dsp_usage_tcf(void)
{
    dsp_usage_dtor(&dsp_usage_obj);
}

void vt_ctor_080b0a40(void **o)
{
    *o = vt_082a69f8;
}

void vt_delete_080b0a60(void **o)
{
    *o = vt_082a69f8;
    _ZdlPv(o);
}

unsigned long long nv_time_scaled(void) __asm__("FUN_080b0a80");
unsigned long long nv_time_scaled(void)
{
    return f_08168b40() * 9 / 100;
}
