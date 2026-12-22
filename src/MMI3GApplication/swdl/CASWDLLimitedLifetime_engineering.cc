/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
#include "CASWDLLimitedLifetime.h"

void CASWDLLimitedLifetime::updateEngineering()
{
    m_stub->m_engineering.setEngineering(countdown() != Unlimited);
}
