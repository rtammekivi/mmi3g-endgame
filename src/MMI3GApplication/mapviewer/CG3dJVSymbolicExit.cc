/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN17CG3dJVSegmentBaseC2Ev=0x080c4f94 _ZN13CGLineStippleC1Ev=0x080c488c _ZN24CG3dJVSymbolicDoubleExitC1Ei=0x080c6aa0 _ZN19CG3dJVLaneSelectionC1Ev=0x080c6a7e memset=0x0804b7cc __fpscr_values=0x09a61230 _ZTV18CG3dJVSymbolicExit=0x093e1c20 _ZN18CG3dJVSymbolicExitC1Ei=0x080c5f38 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicExit.h"
#include "CGManeuverTile.h"
#include "CGMapJVRenderer.h"

CG3dJVSymbolicExit::CG3dJVSymbolicExit(int isSecond)
    : m_amount(0), m_shownAmount(0), m_nextAmount(0), m_line(m_points, LineAmount), m_exit(isSecond), m_isRamp(0)
{
    m_points[0].m_coordinates[0] = 0.0f;
    m_arrow[0].m_coordinates[0] = 0.0f;
}

int CG3dJVSymbolicExit::calculate(const CGManeuverTile *tile, int street, int isReversed,
                                  const CGMapSymbolicJVStyleDB *const style)
{
    int isCalculated = 1;
    const int direction = isReversed ^ 1;
    int nextDirection = direction;
    const int next = tile->nextStreet(street, &nextDirection);
    int lastDirection = nextDirection;
    const int last = tile->nextStreet(next, &lastDirection);
    m_isRamp = tile->isRamp(last);
    m_amount = tile->laneAmount(last, lastDirection);
    m_shownAmount = tile->laneAmount(last, lastDirection);
    m_nextAmount = tile->laneAmount(next, nextDirection);
    m_points[0].m_coordinates[0] = 0.0f;
    m_points[0].m_coordinates[1] = 100.0f;
    m_points[0].m_coordinates[2] = 0.0f;
    m_points[1].m_coordinates[0] = 0.0f;
    m_points[1].m_coordinates[1] = -100.0f;
    m_points[1].m_coordinates[2] = 0.0f;
    CG3dVertex start = {{0.0f}};
    const float width = m_amount * style->laneWidth();
    start.m_coordinates[0] = m_isRamp ? 0.5f * width : -0.5f * width;
    if (tile->connectionAmount(street, direction, 0, 0) > 2)
        isCalculated = m_exit.calculate(m_isRamp, style, 0, &start, 0, 0, 0, 0);
    m_arrow[0].m_coordinates[0] = 0.0f;
    m_arrow[0].m_coordinates[1] = 15.0f;
    m_arrow[0].m_coordinates[2] = 0.0f;
    m_arrow[1].m_coordinates[0] = 0.0f;
    m_arrow[1].m_coordinates[1] = 0.0f;
    m_arrow[1].m_coordinates[2] = 0.0f;
    m_arrow[2].m_coordinates[0] = 0.0f;
    m_arrow[2].m_coordinates[1] = -15.0f;
    m_arrow[2].m_coordinates[2] = 0.0f;
    return isCalculated;
}
