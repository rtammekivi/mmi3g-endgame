/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3dJVSymbolicTurn.h"
#include "CGMapJVRenderer.h"

int CG3dJVSymbolicTurn::calculate(int isRight, const CGMapSymbolicJVStyleDB *style)
{
    m_isRight = isRight;
    m_amount = 2;
    m_points[0].m_coordinates[0] = 0.0f;
    m_points[0].m_coordinates[1] = 100.0f;
    m_points[0].m_coordinates[2] = 0.0f;
    m_points[1].m_coordinates[0] = 0.0f;
    m_points[1].m_coordinates[1] = -100.0f;
    m_points[1].m_coordinates[2] = 0.0f;
    const float width = isRight ? style->laneWidth() : -style->laneWidth();
    m_arrow[0].m_coordinates[0] = -0.5f * width;
    m_arrow[0].m_coordinates[1] = 15.0f;
    m_arrow[0].m_coordinates[2] = 0.0f;
    m_arrow[1].m_coordinates[0] = -0.5f * width;
    m_arrow[1].m_coordinates[1] = 10.0f;
    m_arrow[1].m_coordinates[2] = 0.0f;
    m_arrow[2].m_coordinates[0] = -0.5f * width;
    m_arrow[2].m_coordinates[1] = 5.0f;
    m_arrow[2].m_coordinates[2] = 0.0f;
    m_arrow[3].m_coordinates[0] = -0.5f * width;
    m_arrow[3].m_coordinates[1] = 0.0f;
    m_arrow[3].m_coordinates[2] = 0.0f;
    m_arrow[4].m_coordinates[0] = 0.0f;
    m_arrow[4].m_coordinates[1] = -5.0f;
    m_arrow[4].m_coordinates[2] = 0.0f;
    m_arrow[5].m_coordinates[0] = 0.5f * width;
    m_arrow[5].m_coordinates[1] = -10.0f;
    m_arrow[5].m_coordinates[2] = 0.0f;
    m_arrow[6].m_coordinates[0] = 0.5f * width;
    m_arrow[6].m_coordinates[1] = -15.0f;
    m_arrow[6].m_coordinates[2] = 0.0f;
    m_arrow[7].m_coordinates[0] = 0.5f * width;
    m_arrow[7].m_coordinates[1] = -20.0f;
    m_arrow[7].m_coordinates[2] = 0.0f;
    m_arrow[8].m_coordinates[0] = 0.5f * width;
    m_arrow[8].m_coordinates[1] = -25.0f;
    m_arrow[8].m_coordinates[2] = 0.0f;
    return 1;
}
