/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZdlPv=0x0807e414 _ZTV24CG3dJVSymbolicDoubleExit=0x093e1c5c _ZN24CG3dJVSymbolicDoubleExitD0Ev=0x080c6d1c _ZN24CG3dJVSymbolicDoubleExitD1Ev=0x080c6ce8 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGMapJVRenderer.h"

struct CGRGSymbol {
    int m_0[121];
    int m_hasStreetsBefore;
    int m_hasStreetsAfter;
};

void CG3dJVSymbolicDoubleExit::setSideStreets(const void *data, unsigned char before, unsigned char after,
                                              unsigned char side)
{
    const CGRGSymbol *symbol = static_cast<const CGRGSymbol *>(data);
    m_sideStreetsBefore = 0;
    m_sideStreetsAmount = 0;
    m_side = 0;
    if ((m_isSecond == 1 && symbol->m_hasStreetsBefore) || (m_isSecond == 0 && symbol->m_hasStreetsAfter)) {
        m_sideStreetsBefore = before;
        m_sideStreetsAmount = after;
        m_side = side;
        if (after < before)
            m_sideStreetsAmount = before;
    }
}

void CG3dJVSymbolicDoubleExit::draw(const CGMapSymbolicJVStyleDB *style, const void *options)
{
    if (style->borderWidth() != 0.0f)
        drawStreet(style, 1, options);
}

void CG3dJVSymbolicDoubleExit::getPoints(CG3dVertex *leftStart, CG3dVertex *rightStart, CG3dVertex *leftEnd,
                                         CG3dVertex *rightEnd, CG3dVertex *leftSide, CG3dVertex *rightSide) const
{
    if ((leftStart != 0 && rightStart != 0) != 0 && (leftEnd != 0 && rightEnd != 0) != 0) {
        rightStart->m_x = m_rightStart.m_x;
        rightStart->m_y = m_rightStart.m_y;
        rightStart->m_z = m_rightStart.m_z;
        rightEnd->m_x = m_rightEnd.m_x;
        rightEnd->m_y = m_rightEnd.m_y;
        rightEnd->m_z = m_rightEnd.m_z;
        leftStart->m_x = m_leftStart.m_x;
        leftStart->m_y = m_leftStart.m_y;
        leftStart->m_z = m_leftStart.m_z;
        leftEnd->m_x = m_leftEnd.m_x;
        leftEnd->m_y = m_leftEnd.m_y;
        leftEnd->m_z = m_leftEnd.m_z;
        if (leftSide) {
            leftSide->m_x = m_leftSide.m_x;
            leftSide->m_y = m_leftSide.m_y;
            leftSide->m_z = m_leftSide.m_z;
        }
        if (rightSide) {
            rightSide->m_x = m_rightSide.m_x;
            rightSide->m_y = m_rightSide.m_y;
            rightSide->m_z = m_rightSide.m_z;
        }
    }
}
