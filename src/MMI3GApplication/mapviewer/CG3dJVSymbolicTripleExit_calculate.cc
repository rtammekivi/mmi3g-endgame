/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CG3dJVLaneSelectionC1Ev=0x080c6a7e .rodata=0x093e1cb0 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicExit.h"
#include "CGManeuverTile.h"
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceCalculate __asm__("d_09a6c6fc");

int intersectLines(float &x, float &y, float &t, float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2,
                   float dy2) __asm__("FUN_080c4ed4");

static inline int notNegative(int value)
{
    return value < 0 ? 0 : value;
}

int CG3dJVSymbolicTripleExit::calculate(const CGManeuverTile *tile, const CGManeuverSymbol *symbol, int isReversed,
                                        const CGMapSymbolicJVStyleDB *const style, int isLeft)
{
    CHBTrace trace(&traceCalculate);
    const int street = tile->streetOf(0);
    m_selection.m_isSet = 0;
    m_isSecond = (isLeft && (symbol->m_8[3] & 0xc0000000)) || (!isLeft && (symbol->m_8[3] & 3));
    trace.info("RGSymbol.mSideStreetsBefore %i", symbol->m_8[3]);
    trace.info("mDrawSidestreetIn %i", m_isSecond);
    m_isLeft = isLeft;
    float side = isLeft ? 1.0f : -1.0f;
    const unsigned amount = tile->laneAmount(street, isReversed);
    int leftDirection = isReversed ^ 1;
    int left = tile->nextStreet(street, &leftDirection);
    int rightDirection = leftDirection;
    int right = tile->nextStreet(left, &rightDirection);
    if (isLeft ? right == street + 1 : left == street + 1) {
        trace.error("Problems in IZData (CG3dJVSymbolicDoubleExit::calculate)");
        const int direction = rightDirection;
        rightDirection = leftDirection;
        leftDirection = direction;
        const int next = left;
        left = right;
        right = next;
    }
    unsigned rightAmount = tile->laneAmount(right, rightDirection);
    unsigned leftAmount = tile->laneAmount(left, leftDirection);
    m_amount = m_isLeft ? rightAmount : leftAmount;
    if (!m_amount)
        m_amount = 1;
    if (!rightAmount)
        rightAmount = 1;
    if (!leftAmount)
        leftAmount = 1;
    trace.info("mMainLaneNumber %i, mLeftLaneNumber %i, mRightLaneNumber %i", m_amount, rightAmount, leftAmount);
    m_points[0].m_coordinates[0] = 0.0f;
    m_points[0].m_coordinates[1] = 100.0f;
    m_points[0].m_coordinates[2] = 0.0f;
    m_points[1].m_coordinates[0] = 0.0f;
    m_points[1].m_coordinates[1] = -150.0f;
    m_points[1].m_coordinates[2] = 0.0f;
    CG3dVertex start = {{0.0f}};
    const float width = m_amount * style->laneWidth();
    start.m_coordinates[0] = m_isLeft ? 0.5f * width : -0.5f * width;
    m_exit.setSideStreets(style, amount > m_amount ? amount - m_amount : 1, m_isLeft ? leftAmount : rightAmount,
                          m_isLeft ? leftAmount : rightAmount);
    CG3dJVLaneSelection selection;
    if (m_isSecond)
        selection.find(tile, tile->streetOf(0) + 1);
    CG3dVertex tip = {{0.0f}};
    CG3dVertex rightEnd;
    CG3dVertex leftEnd;
    CG3dVertex leftStart;
    CG3dVertex leftSide;
    CG3dVertex rightSide;
    CG3dVertex rightStart;
    int isCalculated = m_exit.calculate(isLeft, style, m_isSecond ? &selection : 0, &start, &leftEnd, &rightEnd, 0,
                                        m_isSecond ? &m_tip : 0);
    trace.info("exit 1 calculated, result %i, point2 %4.2f %4.2f %4.2f", isCalculated, leftEnd.m_coordinates[0],
               leftEnd.m_coordinates[1], leftEnd.m_coordinates[2]);
    if (isCalculated) {
        trace.info("startPoint %4.2f %4.2f %4.2f", start.m_coordinates[0], start.m_coordinates[1],
                   start.m_coordinates[2]);
        trace.info("exit 2 calculated, result %i", isCalculated);
        if (m_isSecond) {
            m_selection.find(tile, tile->streetOf(1));
            m_leftExit.setSideStreets(style, notNegative(m_selection.m_streetType - m_selection.m_nextType),
                                      m_selection.m_nextType,
                                      notNegative(m_selection.m_streetType - selection.m_nextType));
            tip.m_coordinates[0] = m_tip.m_coordinates[0];
            tip.m_coordinates[1] = m_tip.m_coordinates[1];
            tip.m_coordinates[2] = m_tip.m_coordinates[2];
            tip.m_coordinates[0] += side * style->laneWidth() * m_selection.m_nextType;
        }
        isCalculated = m_leftExit.calculate(isLeft, style, 0, m_isSecond ? &tip : &leftEnd, 0, 0,
                                            reinterpret_cast<const void *>(m_isSecond), 0);
        if (isCalculated) {
            side *= (m_amount - 1) * (style->laneWidth() * 0.5f);
            m_exit.getPoints(&leftStart, &rightStart, &leftEnd, &rightEnd, &leftSide, &rightSide);
            float x;
            float y;
            float t;
            intersectLines(x, y, t, side, 0.0f, 0.0f, 1.0f, leftStart.m_coordinates[0], leftStart.m_coordinates[1],
                           rightStart.m_coordinates[0], rightStart.m_coordinates[1]);
            leftEnd.m_coordinates[1] += 1.5f;
            leftSide.m_coordinates[1] -= 1.5f;
            m_arrow[0].m_coordinates[0] = x;
            m_arrow[0].m_coordinates[1] = y + 3.0f;
            m_arrow[0].m_coordinates[2] = 0.0f;
            m_arrow[1].m_coordinates[0] = x;
            m_arrow[1].m_coordinates[1] = y;
            m_arrow[1].m_coordinates[2] = 0.0f;
            m_arrow[3].m_coordinates[0] = leftStart.m_coordinates[0];
            m_arrow[3].m_coordinates[1] = leftStart.m_coordinates[1];
            m_arrow[3].m_coordinates[2] = leftStart.m_coordinates[2];
            m_arrow[2].m_coordinates[0] = (m_arrow[1].m_coordinates[0] + m_arrow[3].m_coordinates[0]) * 0.5f;
            m_arrow[2].m_coordinates[1] = (m_arrow[1].m_coordinates[1] + m_arrow[3].m_coordinates[1]) * 0.5f;
            m_arrow[2].m_coordinates[2] = (m_arrow[1].m_coordinates[2] + m_arrow[3].m_coordinates[2]) * 0.5f;
            m_arrow[7].m_coordinates[0] = leftEnd.m_coordinates[0];
            m_arrow[7].m_coordinates[1] = leftEnd.m_coordinates[1] - 3.0f;
            m_arrow[7].m_coordinates[2] = leftEnd.m_coordinates[2];
            m_arrow[6].m_coordinates[0] = (m_arrow[5].m_coordinates[0] + m_arrow[7].m_coordinates[0]) * 0.5f;
            m_arrow[6].m_coordinates[1] = (m_arrow[5].m_coordinates[1] + m_arrow[7].m_coordinates[1]) * 0.5f;
            m_arrow[6].m_coordinates[2] = (m_arrow[5].m_coordinates[2] + m_arrow[7].m_coordinates[2]) * 0.5f;
            const float step = (m_arrow[7].m_coordinates[1] - m_arrow[3].m_coordinates[1]) * 0.25f;
            m_arrow[4].m_coordinates[0] = m_arrow[3].m_coordinates[0];
            m_arrow[4].m_coordinates[1] = m_arrow[3].m_coordinates[1] + step;
            m_arrow[4].m_coordinates[2] = m_arrow[3].m_coordinates[2];
            m_arrow[5].m_coordinates[0] = m_arrow[3].m_coordinates[0];
            m_arrow[5].m_coordinates[1] = m_arrow[3].m_coordinates[1] + 2.0f * step;
            m_arrow[5].m_coordinates[2] = m_arrow[3].m_coordinates[2];
            m_arrow[6].m_coordinates[0] = m_arrow[3].m_coordinates[0];
            m_arrow[6].m_coordinates[1] = m_arrow[3].m_coordinates[1] + 3.0f * step;
            m_arrow[6].m_coordinates[2] = m_arrow[3].m_coordinates[2];
            m_arrow[8].m_coordinates[0] = leftEnd.m_coordinates[0] + rightEnd.m_coordinates[0] * 10.0f;
            m_arrow[8].m_coordinates[1] = leftEnd.m_coordinates[1] + rightEnd.m_coordinates[1] * 10.0f;
            m_arrow[8].m_coordinates[2] = leftEnd.m_coordinates[2];
            m_arrow[9].m_coordinates[0] = leftSide.m_coordinates[0];
            m_arrow[9].m_coordinates[1] = leftSide.m_coordinates[1];
            m_arrow[9].m_coordinates[2] = leftSide.m_coordinates[2];
            m_arrow[10].m_coordinates[0] = leftSide.m_coordinates[0];
            m_arrow[8].m_coordinates[0] = (m_arrow[9].m_coordinates[0] + m_arrow[7].m_coordinates[0]) * 0.5f;
            m_arrow[8].m_coordinates[1] = (m_arrow[9].m_coordinates[1] + m_arrow[7].m_coordinates[1]) * 0.5f;
            m_arrow[8].m_coordinates[2] = (m_arrow[9].m_coordinates[2] + m_arrow[7].m_coordinates[2]) * 0.5f;
            m_leftExit.getPoints(&leftStart, &rightStart, &leftEnd, &rightEnd, &leftSide, &rightSide);
            intersectLines(x, y, t, m_arrow[10].m_coordinates[0], 0.0f, 0.0f, 1.0f, leftStart.m_coordinates[0],
                           leftStart.m_coordinates[1], rightStart.m_coordinates[0], rightStart.m_coordinates[1]);
            m_arrow[11].m_coordinates[0] = x;
            m_arrow[11].m_coordinates[1] = y;
            m_arrow[11].m_coordinates[2] = 0.0f;
            m_arrow[10].m_coordinates[0] = (m_arrow[9].m_coordinates[0] + m_arrow[11].m_coordinates[0]) * 0.5f;
            m_arrow[10].m_coordinates[1] = (m_arrow[9].m_coordinates[1] + m_arrow[11].m_coordinates[1]) * 0.5f;
            m_arrow[10].m_coordinates[2] = (m_arrow[9].m_coordinates[2] + m_arrow[11].m_coordinates[2]) * 0.5f;
            m_arrow[12].m_coordinates[0] = x + rightStart.m_coordinates[0] * 8.5;
            m_arrow[12].m_coordinates[1] = y + rightStart.m_coordinates[1] * 8.5;
            m_arrow[12].m_coordinates[2] = 0.0f;
        }
    }
    return isCalculated;
}
