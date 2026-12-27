/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "nv_dev_fwd_req.h"

int fo_aq_put(void *q, fo_req *r) __asm__("FUN_080de980");

int fo_dev_put_timed(fo_dev *const d, fo_buf *b, fo_time start, unsigned pos, unsigned len, unsigned a, int f) __asm__("FUN_0818a7c0");
int fo_dev_put_timed(fo_dev *const d, fo_buf *b, fo_time start, unsigned pos, unsigned len, unsigned a, int f)
{
    fo_scope s(d->trace.tracer, d->trace.ctx, 28);
    int hr;
    fo_req *r = fo_buf_req(b);
    long long e;
    if (len) {
        pos += len;
        e = pos;
    } else {
        e = nv_time_invalid;
    }
    r->end = e;
    r->cur.lo = start.lo;
    r->cur.hi = start.hi;
    r->x28 = a;
    if (f)
        r->flags |= 1;
    hr = fo_aq_put(d->p3e0 + 4, r);
    if (NV_FAILED(hr))
        return hr;
    r->done();
    return 0;
}
