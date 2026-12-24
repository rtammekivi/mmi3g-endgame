/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CGMapLineRangeC1ERKS_=0x092789bc _ZN14CGMapLineRangeD1Ev=0x0926a294 _ZN14CGMapLineFlagsC1ERKS_=0x092788f0 _ZN14CGMapLineFlagsD1Ev=0x0926a286 */
#include "CGGRLineStyle.h"

enum { PassCount = 5, FirstLevel = 3 };

extern const int passParts[PassCount] __asm__("d_09a06f50");

static inline int minimum(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

static inline int maximum(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

void CGGRLineStyle::setStyles(const SGMapLineStyles &styles)
{
    SGMapLineStyles updated(styles);
    updateLine(0, updated.m_bottomLine, m_bottomLine);
    updateLine(1, updated.m_middleLine, m_middleLine);
    updateLine(2, updated.m_topLine, m_topLine);
    SGMapLineStyles::operator=(updated);
    if (m_bottomLine.m_borderWidth <= m_middleLine.m_borderWidth)
        m_bottomLine.m_borderWidth = 0;
    if (m_middleLine.m_borderWidth <= m_topLine.m_borderWidth)
        m_middleLine.m_borderWidth = 0;
    m_levels.m_minimum = 0x7fffffff;
    m_levels.m_maximum = -0x7fffffff;
    for (int i = 0; i < PassCount; i++) {
        int part = passParts[i];
        if (isEnabled(part) && borderWidth(part) > 0) {
            m_ids[i] = part;
            m_levels.m_minimum = minimum(m_levels.m_minimum, i + FirstLevel);
            m_levels.m_maximum = maximum(m_levels.m_maximum, i + FirstLevel);
        } else {
            m_ids[i] = -1;
        }
    }
}
