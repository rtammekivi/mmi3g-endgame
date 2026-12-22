/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CScreenRectC1Ev=0x080bbd60 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"

CScreenRect::CScreenRect() : m_position(0, 0), m_size(0, 0)
{
}

bool CScreenRect::operator!=(const CScreenRect &other) const
{
    if (other.isEmpty() && isEmpty())
        return false;
    bool isDifferent = false;
    if (!(m_position.m_x == other.m_position.m_x && m_position.m_y == other.m_position.m_y &&
        (m_size == other.m_size) > 0))
        isDifferent = true;
    return isDifferent;
}

inline void moveBack(CScreenPoint &point, CScreenPoint offset)
{
    point.m_x -= offset.m_x;
    point.m_y -= offset.m_y;
}

CScreenRect &CScreenRect::normalize()
{
    int width = 0;
    int height = 0;
    m_size.normalize(width, height);
    moveBack(m_position, CScreenPoint(width, height));
    return *this;
}
