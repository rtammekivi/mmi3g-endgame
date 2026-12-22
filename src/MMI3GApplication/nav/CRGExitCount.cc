/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
#include "CRGManeuver.h"

struct CRGExits {
    char m_pad0[2];
    signed char m_isKnown;
    char m_pad3[0x16 - 3];
    signed char m_count;
    signed char m_passed;
    char m_pad18[0x78 - 0x18];
    int m_direction;
};

class CRGExitCount {
public:
    void apply(const CRGExits *exits, CRGManeuver *maneuver) __asm__("FUN_0828c7fa");
};

void CRGExitCount::apply(const CRGExits *exits, CRGManeuver *maneuver)
{
    if (exits->m_isKnown)
        maneuver->m_exits =
            exits->m_direction == 1 ? exits->m_passed + 1 : exits->m_count - exits->m_passed + 1;
    else
        maneuver->m_exits = 0;
}
