/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "CRGFlags.h"

bool CRGFlags::isSet(int mask) const
{
    return (m_bits & (unsigned char)mask) != 0;
}
