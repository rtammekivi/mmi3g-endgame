/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __assert=0x0804cd20 */
#include "CSensorPhalanx.h"

int CSensorGps::longitude() const
{
    return m_data.m_longitude / 10;
}

int CSensorGps::latitude() const
{
    return m_data.m_latitude / 10;
}

short CSensorGps::metresPerSecond() const
{
    return m_data.m_speed / 100;
}
