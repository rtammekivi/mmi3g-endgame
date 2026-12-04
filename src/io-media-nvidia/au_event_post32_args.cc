/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "au_event_post32.h"

int au_obj::post32(int a, unsigned long long t, int b, int c)
{
    if (m_flushing != 0)
        return 0x80000013;
    ev32 e;
    e.key = t;
    e.d[0] = 1;
    e.d[3] = a;
    e.d[4] = b;
    e.d[5] = c;
    m_q32.push(e);
    return 0;
}
extern "C" void FUN_080b3860() __attribute__((alias("_ZN6au_obj6post32Eiyii")));
