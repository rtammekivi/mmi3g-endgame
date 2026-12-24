/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN10CSensorSumC1ERKS_=0x0937b29c */
#include "CGyroKalman.h"

CSensorSum CSensorSum::operator+=(const float &value)
{
    m_rest += value;
    m_count++;
    normalize();
    return *this;
}
