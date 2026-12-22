/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZTV18CG3dJVSymbolicTurn=0x093e1b98 _ZN17CG3dJVSegmentBaseC2Ev=0x080c4f94 _ZN13CGLineStippleC1Ev=0x080c488c _ZN18CG3dJVSymbolicTurnC1Ev=0x080c33bc */
#include "CG3dJVSymbolicTurn.h"

CG3dJVSymbolicTurn::CG3dJVSymbolicTurn() : m_amount(0), m_line(m_points, LineAmount), m_isRight(0)
{
    m_points[0].m_coordinates[0] = 0.0f;
    m_arrow[0].m_coordinates[0] = 0.0f;
}

int CG3dJVSymbolicTurn::addTo(CG3dJVDrawList *drawList) const
{
    int isAdded = 0;
    if (drawList->addTriangle(&m_arrow[0], 0, 0) && drawList->addTriangle(&m_arrow[2], 0, 0) &&
        drawList->addTriangle(&m_arrow[4], 0, 0) && drawList->addTriangle(&m_arrow[6], 0, 0))
        isAdded = 1;
    return isAdded;
}
