/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZdlPv=0x0807e414 _ZTV24CG3dJVSymbolicDoubleExit=0x093e1c5c _ZN24CG3dJVSymbolicDoubleExitD0Ev=0x080c6d1c _ZN24CG3dJVSymbolicDoubleExitD1Ev=0x080c6ce8  _ZN24CG3dJVSymbolicDoubleExitC1Ei=0x080c6aa0 _ZN19CG3dJVLaneSelectionC1Ev=0x080c6a7e memcpy=0x08049910 _Znwj=0x0807e738 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGMapJVRenderer.h"

extern "C" void *memcpy(void *destination, const void *source, unsigned size);

struct CGRGSymbol {
    int m_0[121];
    int m_hasStreetsBefore;
    int m_hasStreetsAfter;
};

CG3dJVSymbolicDoubleExit::~CG3dJVSymbolicDoubleExit()
{
    delete m_tunnel;
    m_tunnel = 0;
}

int CG3dJVSymbolicDoubleExit::calculate(int isRamp, const CGMapSymbolicJVStyleDB *style,
                                        const CG3dJVLaneSelection *selection, const CG3dVertex *start,
                                        CG3dVertex *before, CG3dVertex *after, int side, CG3dVertex *lanes)
{
    int isBorderCalculated = 1;
    if (!m_tunnel)
        m_tunnel = new CG3dJVSymbolicDoubleExit(1);
    if (m_tunnel)
        m_tunnel->m_isCalculated = 0;
    if (selection)
        memcpy(&m_selection, selection, sizeof m_selection);
    else
        m_selection.m_isSet = 0;
    if (style->borderWidth() != 0.0f) {
        int isCalculated = 0;
        if (calculateStreet(isRamp, style, start, before->m_coordinates, after->m_coordinates, 1, side,
                            lanes->m_coordinates))
            isCalculated = 1;
        isBorderCalculated = isCalculated;
    }
    int isCalculated = 0;
    if (isBorderCalculated
        && calculateStreet(isRamp, style, start, before->m_coordinates, after->m_coordinates, 0, side,
                           lanes->m_coordinates))
        isCalculated = 1;
    m_isCalculated = isCalculated;
    return isCalculated;
}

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
        rightStart->m_coordinates[0] = m_rightStart.m_coordinates[0];
        rightStart->m_coordinates[1] = m_rightStart.m_coordinates[1];
        rightStart->m_coordinates[2] = m_rightStart.m_coordinates[2];
        rightEnd->m_coordinates[0] = m_rightEnd.m_coordinates[0];
        rightEnd->m_coordinates[1] = m_rightEnd.m_coordinates[1];
        rightEnd->m_coordinates[2] = m_rightEnd.m_coordinates[2];
        leftStart->m_coordinates[0] = m_leftStart.m_coordinates[0];
        leftStart->m_coordinates[1] = m_leftStart.m_coordinates[1];
        leftStart->m_coordinates[2] = m_leftStart.m_coordinates[2];
        leftEnd->m_coordinates[0] = m_leftEnd.m_coordinates[0];
        leftEnd->m_coordinates[1] = m_leftEnd.m_coordinates[1];
        leftEnd->m_coordinates[2] = m_leftEnd.m_coordinates[2];
        if (leftSide) {
            leftSide->m_coordinates[0] = m_leftSide.m_coordinates[0];
            leftSide->m_coordinates[1] = m_leftSide.m_coordinates[1];
            leftSide->m_coordinates[2] = m_leftSide.m_coordinates[2];
        }
        if (rightSide) {
            rightSide->m_coordinates[0] = m_rightSide.m_coordinates[0];
            rightSide->m_coordinates[1] = m_rightSide.m_coordinates[1];
            rightSide->m_coordinates[2] = m_rightSide.m_coordinates[2];
        }
    }
}
