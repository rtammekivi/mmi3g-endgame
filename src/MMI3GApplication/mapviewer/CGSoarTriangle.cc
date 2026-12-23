/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
#include "CGSoarTriangle.h"

void CGSoarTriangle::setMiddle(const unsigned long long &index)
{
    m_middle.m_index = index;
    m_middle.setMiddle(m_left, m_right);
}

void CGSoarTriangle::split(CGSoarTriangle &left, CGSoarTriangle &right) const
{
    splitInto(left, right);
}
