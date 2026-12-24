/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "CSensorPhalanx.h"

extern const char g_requestReset[] __asm__("s_09a1be2c");

void CGyroKalman::requestReset()
{
    if (!(m_flags >> 3 & 1)) {
        sensorPhalanx()->trace(2, g_requestReset);
        m_flags |= 13;
    }
}
