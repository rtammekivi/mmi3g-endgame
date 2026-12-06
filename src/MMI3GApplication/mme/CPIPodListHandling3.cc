/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
#include "CPIPodListRaw.h"

void CPIPodListRaw::onUpdateB(const CMmePlaybackUpdate &u)
{
    switch (u.id()) {
    case 0xc0000000:
        if (m_40->m_sub.m_24 && m_36->m_118 == 2) {
            CPIPodSub20 *s = &m_36->m_sub;
            int order = s->m_20;
            if (order > 0)
                setOrder(order);
        }
        break;
    case 0x80000005:
        handleSecond(u);
        break;
    }
}
