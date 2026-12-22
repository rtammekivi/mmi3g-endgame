/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN17CG3dJVSegmentBaseC2Ev=0x080c4f94 _ZN13CGLineStippleC1Ev=0x080c488c _ZN24CG3dJVSymbolicDoubleExitC1Ei=0x080c6aa0 _ZN19CG3dJVLaneSelectionC1Ev=0x080c6a7e memset=0x0804b7cc __fpscr_values=0x09a61230 _ZTV24CG3dJVSymbolicTripleExit=0x093e1c74 _ZN24CG3dJVSymbolicTripleExitC1Ev=0x080ca3dc */
#include "CG3dJVSymbolicExit.h"

CG3dJVSymbolicTripleExit::CG3dJVSymbolicTripleExit()
    : m_amount(0), m_line(m_points, LineAmount), m_exit(0), m_leftExit(1), m_rightExit(1), m_isLeft(0), m_isSecond(0)
{
    m_points[0].m_coordinates[0] = 0.0f;
    m_arrow[0].m_coordinates[0] = 0.0f;
    m_tip.m_coordinates[0] = 0.0f;
}

int CG3dJVSymbolicTripleExit::addTo(CG3dJVDrawList *drawList) const
{
    CG3dVertex tip[3] = {{{0.0f}}};
    tip[0].m_coordinates[0] = m_arrow[0].m_coordinates[0];
    tip[0].m_coordinates[1] = m_arrow[0].m_coordinates[1] + 30.0f;
    tip[0].m_coordinates[2] = m_arrow[0].m_coordinates[2];
    tip[1].m_coordinates[0] = m_arrow[0].m_coordinates[0];
    tip[1].m_coordinates[1] = m_arrow[0].m_coordinates[1] + 15.0f;
    tip[1].m_coordinates[2] = m_arrow[0].m_coordinates[2];
    tip[2].m_coordinates[0] = m_arrow[0].m_coordinates[0];
    tip[2].m_coordinates[1] = m_arrow[0].m_coordinates[1];
    tip[2].m_coordinates[2] = m_arrow[0].m_coordinates[2];
    int isTipAdded = 0;
    if (drawList->addTriangle(tip, 0, 0))
        isTipAdded = 1;
    int isAdded = 0;
    if (isTipAdded && drawList->addTriangle(&m_arrow[0], 0, 0) && drawList->addTriangle(&m_arrow[2], 0, 0) &&
        drawList->addTriangle(&m_arrow[4], 0, 0) && drawList->addTriangle(&m_arrow[6], 0, 0) &&
        drawList->addTriangle(&m_arrow[8], 0, 0) && drawList->addTriangle(&m_arrow[10], 0, 0))
        isAdded = 1;
    return isAdded;
}
