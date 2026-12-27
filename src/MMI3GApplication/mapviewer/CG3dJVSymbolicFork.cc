/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZTV18CG3dJVSymbolicFork=0x093e1e0c memset=0x0804b7cc _ZN17CG3dJVSegmentBaseC2Ev=0x080c4f94 _ZN13CGLineStippleC1Ev=0x080c488c _ZN13CGLineStippleC1Ejf=0x080c492c _ZN18CG3dJVSymbolicForkC1Ei=0x080cbb04 _ZN24CG3dJVSymbolicDoubleExitC1Ei=0x080c6aa0 _ZN19CG3dJVLaneSelectionC1Ev=0x080c6a7e */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGMapJVRenderer.h"

CG3dJVSymbolicFork::CG3dJVSymbolicFork(int isSecond)
    : m_amount(0), m_leftAmount(0), m_rightAmount(0), m_line(m_points, LineAmount), m_arrowAmount(2),
      m_leftExit(isSecond), m_rightExit(1), m_isDouble(0), m_isSecond(isSecond)
{
    m_points[0].m_coordinates[0] = 0.0f;
    m_arrow[0].m_coordinates[0] = 0.0f;
}

int CG3dJVSymbolicFork::addTo(CG3dJVDrawList *drawList) const
{
    CG3dVertex tip[3] = {{0.0f}};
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
    int isAdded = isTipAdded;
    for (unsigned i = 0; i < m_arrowAmount; i++)
        isAdded = isAdded && drawList->addTriangle(&m_arrow[2 * i], 0, 0);
    return isAdded;
}
