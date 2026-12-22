/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN10CGManeuverC1Ev=0x08d572c4 _ZN17CGIZManeuverArrayC1Ev=0x08d565ec */
#include "CGIZManeuverArray.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_0983a028");

CGIZManeuverArray::CGIZManeuverArray()
    : m_count(0)
{
    m_25c = 0;
    for (signed char i = Capacity - 1; i >= 0; i--)
        m_maneuvers[i].m_id = 0;
}

int CGIZManeuverArray::contains(unsigned short id) const
{
    if (m_count >= Capacity)
        hbAssertFailed(41, s_file);
    short i = m_count;
    do {
        i--;
    } while (i >= 0 && (unsigned char)m_maneuvers[i].m_id != (unsigned char)id);
    return i >= 0;
}
