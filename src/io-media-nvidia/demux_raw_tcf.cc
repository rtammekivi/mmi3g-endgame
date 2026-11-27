/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _ZdaPv=0x08045984 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

void demux_raw_trace_tcf(void) __asm__("FUN_080e8060");
void demux_raw_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void demux_raw_mutex_tcf(void) __asm__("FUN_080e80a0");
void demux_raw_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

#define NOTIMPL(a) \
    int h264cb_##a(void *p) __asm__("FUN_" #a); \
    int h264cb_##a(void *p) { return 0x8000000c; }
#define RET1(a) \
    int h264cb_##a(void *p) __asm__("FUN_" #a); \
    int h264cb_##a(void *p) { return 1; }

NOTIMPL(080e80c0)
NOTIMPL(080e80e0)
NOTIMPL(080e8100)
NOTIMPL(080e8120)
NOTIMPL(080e8140)
NOTIMPL(080e8160)
NOTIMPL(080e8180)
NOTIMPL(080e81a0)
NOTIMPL(080e81c0)
NOTIMPL(080e81e0)
NOTIMPL(080e8200)
NOTIMPL(080e8220)
RET1(080e8240)
RET1(080e8260)
RET1(080e8280)
NOTIMPL(080e82a0)
NOTIMPL(080e82c0)
