/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "au_event_post32.h"

extern const unsigned long long au_time_invalid __asm__("d_082a6a18");

int au_obj::post36(int a, unsigned long long t, int b, int c)
{
    if (m_flushing != 0)
        return 0x80000013;
    ev36 e;
    e.key = t;
    e.rev = m_rate < 0.0;
    e.d[0] = 1;
    e.d[3] = a;
    e.d[4] = b;
    e.d[5] = c;
    if (t == au_time_invalid)
        deliver(e, 0);
    else
        m_q36.push(e);
    return 0;
}
extern "C" void FUN_080b3aa0() __attribute__((alias("_ZN6au_obj6post36Eiyii")));
