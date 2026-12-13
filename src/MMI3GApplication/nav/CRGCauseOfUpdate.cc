/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "CRGCauseOfUpdate.h"

void CRGCauseOfUpdate::clear()
{
    m_cause = 0;
}

void CRGCauseOfUpdate::set(short cause)
{
    m_cause |= cause;
}

short CRGCauseOfUpdate::get() const
{
    return m_cause;
}

bool CRGCauseOfUpdate::isSet(int cause) const
{
    return (m_cause & (short)cause) != 0;
}
