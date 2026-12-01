/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "dsp_boot.h"

__asm__(".set _ZN7CNvLockC1EP8CNvMutex, FUN_08165640");
__asm__(".set _ZN7CNvLockD1Ev, FUN_08165740");
__asm__(".global FUN_08143700\n.set FUN_08143700, _ZN8CDspBoot6DeinitEv");

struct CNvLock {
    CNvLock(CNvMutex *m);
    ~CNvLock();
    int d[2];
};

struct DspWatch;
struct dsp_usage;
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");
int dsp_watch_destroy(DspWatch **pw) __asm__("FUN_08145ca0");
dsp_usage *dsp_usage_get0(void) __asm__("FUN_080b0900");
int dsp_usage_release(void *u, int id) __asm__("FUN_080b07a0");
extern const char s_deinit[] __asm__("s_082b38c4");
extern const char s_watch_failed[] __asm__("s_082b38dc");

inline nv_trace *nv_trace_get_new(void)
{
    if (nv_trace_guard == 0) {
        nv_trace *t = &nv_trace_obj;
        unsigned n = 0x2000;
        __asm__ ("" : "+r" (n));
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = n;
        t->buf = (char *)_Znaj(n);
        nv_trace_guard = 1;
        atexit(dsp_boot_trace_tcf);
    }
    return &nv_trace_obj;
}

int CDspBoot::Deinit()
{
    CNvLock lock(&m_mutex);
    int r = 0;
    if (m_running && --m_running == 0) {
        nv_trace_nop(nv_trace_get_new(), 3, s_deinit);
        if (dsp_watch_destroy((DspWatch **)&m_state) != 0) {
            nv_trace_print(nv_trace_get(), 1, s_watch_failed);
            r = 0x8000000a;
        }
        dsp_usage *u = dsp_usage_get0();
        if (u)
            dsp_usage_release(u, 23);
    }
    return r;
}
