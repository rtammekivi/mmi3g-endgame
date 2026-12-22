/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZTV19CG3dJVSymbolicFork2=0x093e1e98 _ZN17CG3dJVSegmentBaseC2Ev=0x080c4f94 _ZN13CGLineStippleC1Ev=0x080c488c _ZN19CG3dJVSymbolicFork2C1Ev=0x080ccfe4 */
#include "CG3dJVSymbolicFork2.h"

CG3dJVSymbolicFork2::CG3dJVSymbolicFork2()
    : m_amount(0), m_leftAmount(0), m_rightAmount(0), m_line(m_points, LineAmount), m_isMirrored(0)
{
    m_left[0].m_coordinates[0] = 0.0f;
    m_points[0].m_coordinates[0] = 0.0f;
    m_right[0].m_coordinates[0] = 0.0f;
}

int CG3dJVSymbolicFork2::addTo(CG3dJVDrawList *drawList) const
{
    int isAdded = 0;
    if (drawList->addTriangle(m_left, 0, 0) && drawList->addTriangle(m_right, 0, 0))
        isAdded = 1;
    return isAdded;
}
