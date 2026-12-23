/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "CISPos.h"

CISPosTwid &CISPosTwid::operator=(const CISPosTwid &other)
{
    m_vid = other.m_vid;
    m_isReverse = other.m_isReverse;
    return *this;
}
