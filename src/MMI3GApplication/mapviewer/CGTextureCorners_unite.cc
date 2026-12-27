/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGTextureCorners.h"

static inline const unsigned short &limit(const unsigned short &value)
{
    return value;
}

void CGTextureCorners::unite(const CGTextureCorners &other)
{
    if (other.m_from.m_x < limit(m_from.m_x))
        m_from.m_x = other.m_from.x();
    if (other.m_to.m_x > limit(m_to.m_x))
        m_to.m_x = other.m_to.x();
    if (other.m_from.m_y < limit(m_from.m_y))
        m_from.m_y = other.m_from.y();
    if (other.m_to.m_y > limit(m_to.m_y))
        m_to.m_y = other.m_to.y();
}
