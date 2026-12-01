/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "au_event_post32.h"

int au_obj::post32(int a, int b, unsigned long long t)
{
    if (m_flushing != 0)
        return 0x80000013;
    ev32 e;
    e.key = t;
    e.d[0] = 0;
    e.d[1] = a;
    e.d[2] = b;
    m_q32.push(e);
    return 2;
}
extern "C" void FUN_080b3d40() __attribute__((alias("_ZN6au_obj6post32Eiiy")));
