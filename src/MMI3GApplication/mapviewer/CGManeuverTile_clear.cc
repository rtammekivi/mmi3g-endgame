/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN14CGManeuverTileC1Ev=0x08d57c94 _ZN16CGManeuverSymbolC1Ev=0x080cf588 _ZN14CGIZPagedArrayC1Ev=0x08d57978 _ZdaPv=0x0807e79c */
#include "CGManeuverTile.h"

CGManeuverTile::CGManeuverTile()
    : m_isLoaded(0), m_4(1), m_id(0), m_c(0), m_isClassified(0), m_1c(0), m_20(0xffff), m_22(0), m_24(0x100), m_26(0), m_28(0), m_nodes(0), m_nodeAmount(0), m_streets(0), m_streetAmount(0),
      m_streetCount(0), m_40(0), m_44(0)
{
    m_c0 = 0;
    m_ec = 0;
    for (int i = ManeuverAmount - 1; i >= 0; i--) {
        m_paths[i] = 0;
        m_pathSizes[i] = 0;
        m_10[i] = 0;
    }
    clear();
}

void CGManeuverTile::clear()
{
    m_isLoaded = 0;
    m_4 = 1;
    m_id = 0;
    m_c = 0;
    m_isClassified = 0;
    m_1c = 0;
    m_20 = 0xffff;
    m_c0 = 0;
    m_ec = 0;
    m_nodeAmount = 0;
    m_streetAmount = 0;
    m_maneuverAmount = 0;
    delete[] m_nodes;
    m_nodes = 0;
    delete[] m_streets;
    m_streets = 0;
    m_lanes.clear();
    delete[] m_40;
    m_40 = 0;
    m_44 = 0;
    for (int i = ManeuverAmount - 1; i >= 0; i--) {
        m_kinds[i] = 2;
        m_maneuvers[i] = 0;
        m_endStreets[i] = -1;
        m_startStreets[i] = -1;
        m_startDirections[i] = -1;
        m_symbols[i].m_24 = 0;
        m_symbols[i].m_type = 0;
        m_isHighway[i] = 0;
        m_58[i] = 0;
        m_10[i] = 0;
        delete[] m_paths[i];
        m_paths[i] = 0;
        m_pathSizes[i] = 0;
    }
    m_48 = 0;
    m_4c = 0;
}
