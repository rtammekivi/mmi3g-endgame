/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "dsp_boot.h"

__asm__(".set _ZN7CNvLockC1EP8CNvMutex, FUN_08165640");
__asm__(".set _ZN7CNvLockD1Ev, FUN_08165740");
__asm__(".global FUN_081434c0\n.set FUN_081434c0, _ZN8CDspBoot4InitEv");

struct CNvLock {
    CNvLock(CNvMutex *m);
    ~CNvLock();
    int d[2];
};

struct DspWatch;
struct dsp_usage;
void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) throw() __asm__("FUN_080acae0");
int dsp_watch_create(DspWatch **pw) __asm__("FUN_08145b20");
int dsp_watch_api_rev(DspWatch *w, int *rev) __asm__("FUN_08145d40");
dsp_usage *dsp_usage_get0(void) __asm__("FUN_080b0900");
int dsp_usage_acquire(void *u, int id) __asm__("FUN_080b0660");
extern const char s_init[] __asm__("s_082b3844");
extern const char s_watch_create_failed[] __asm__("s_082b3854");
extern const char s_api_mismatch[] __asm__("s_082b3868");

int CDspBoot::Init()
{
    CNvLock lock(&m_mutex);
    int r = 0;
    if (m_running == 0) {
        nv_trace_nop(nv_trace_get_new(), 3, s_init);
        if (dsp_watch_create((DspWatch **)&m_state) != 0) {
            nv_trace_print(nv_trace_get(), 1, s_watch_create_failed);
            r = 0x8000000a;
        }
        int rev;
        dsp_watch_api_rev((DspWatch *)m_state, &rev);
        if (rev != 0x3ed) {
            nv_trace_print(nv_trace_get(), 1, s_api_mismatch, 0x3ed, rev);
            r = 0x8000000a;
        }
        dsp_usage *u = dsp_usage_get0();
        if (u)
            dsp_usage_acquire(u, 23);
    }
    m_running++;
    return r;
}
