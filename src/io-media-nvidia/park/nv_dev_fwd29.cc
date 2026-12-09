/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "../nv_dev_fwd.h"

extern const long long nv_time_invalid __asm__("d_082a6a18");

struct fo_req {
    virtual void v0();
    virtual int done();
    long long start;
    long long cur;
    long long end;
};

struct fo_buf;

fo_req *fo_buf_req(fo_buf *b) __asm__("FUN_08106c60") __attribute__((nothrow));
int fo_aq_put(void *q, fo_req *r) __asm__("FUN_080e05a0");

static inline bool NV_FAILED(int r) { return r < 0; }

int fo_dev_a9e0(fo_dev *const d, fo_buf *b, int x, int y, volatile unsigned pos, unsigned len) __asm__("FUN_0818a9e0");
int fo_dev_a9e0(fo_dev *const d, fo_buf *b, int x, int y, volatile unsigned pos, unsigned len)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 29);
    int hr;
    fo_req *r = fo_buf_req(b);
    long long e = len ? (long long)(pos += len) : nv_time_invalid;
    { register __typeof__(r) r_h __asm__("r14") = r;
    r_h->end = e;
    }
    r->cur = r->start;
    hr = fo_aq_put(d->b, r);
    __asm__ volatile ("" : : "r" (hr));
    if (__builtin_expect(hr < 0, 1))
        return hr;
    r->done();
    return hr;
}
