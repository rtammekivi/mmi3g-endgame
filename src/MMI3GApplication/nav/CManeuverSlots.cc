/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CManeuverTurnC1Ev=0x08213d3c _ZN14CManeuverStoreC1Ev=0x082200f4 _ZN9CManeuverC1ERK13CManeuverTurn=0x082227f8 */
#pragma interface
#include "CManeuver.h"

class CManeuverStore {
public:
    CManeuverStore();

    CManeuver *getFirst() __asm__("FUN_0821f508");
    CManeuver *getSecond() __asm__("FUN_0821f526");

private:
    CManeuver m_maneuvers[2];
    int m_index;
};

CManeuverStore::CManeuverStore()
{
    m_index = 0;
    getFirst()->clearLinks();
    getSecond()->clearLinks();
}
