/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN20CGMapJVIntersectionsC2Ev=0x08d55f58 _ZN18CGManeuverRequestsC1Ev=0x08d565ec _ZN14CGManeuverTileC1Ev=0x08d57c94 _ZN12CGeoPositionC1Ev=0x08340410 _ZN12CGeoPositionC1ERKiS1_=0x080c0750 _ZN12CGeoPositionD1Ev=0x0834043a */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVView.h"

CGMapJVIntersections::CGMapJVIntersections() : m_combination(1)
{
    for (int i = TileAmount - 1; i >= 0; i--)
        m_tiles[i].clear();
    m_positions[0] = CGeoPosition(0, 0);
    m_positions[1] = CGeoPosition(0, 0);
    m_positions[2] = CGeoPosition(0, 0);
    m_positions[3] = CGeoPosition(0, 0);
}
