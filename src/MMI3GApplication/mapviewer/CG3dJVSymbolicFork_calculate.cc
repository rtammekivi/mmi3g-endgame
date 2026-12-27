/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#define CG3DJVSYMBOLICFORK_FLAT_ARROW
#include "CG3dJVSymbolicFork.h"
#include "CGManeuverTile.h"
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

extern const char s_problemsInIZData[] __asm__("s_093e1e48");
extern const CHBTraceInfo traceCalculate __asm__("d_09a6c708");

int intersectLines(float &x, float &y, float &t, float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2,
                   float dy2) __asm__("FUN_080c4ed4");

int CG3dJVSymbolicFork::calculate(const CGManeuverTile *tile, int street, int isReversed,
                                  const CGMapSymbolicJVStyleDB *const style, int isLeft, int isSplit)
{
    CHBTrace trace(&traceCalculate);
    if (street < 0)
        return 0;
    const unsigned amount = tile->laneAmount(street, isReversed);
    int leftDirection = isReversed ^ 1;
    int left = tile->nextStreet(street, &leftDirection);
    int rightDirection = leftDirection;
    int right = tile->nextStreet(left, &rightDirection);
    if (isLeft ? right == street + 1 : left == street + 1) {
        if (!tile->m_id)
            trace.error(s_problemsInIZData);
        const int direction = rightDirection;
        rightDirection = leftDirection;
        leftDirection = direction;
        const int next = left;
        left = right;
        right = next;
    }
    m_isDouble = isLeft;
    m_leftAmount = tile->laneAmount(right, rightDirection);
    m_rightAmount = tile->laneAmount(left, leftDirection);
    m_amount = m_isDouble ? m_leftAmount : m_rightAmount;
    const unsigned char removed = amount > m_amount ? amount - m_amount : 1;
    m_leftExit.setSideStreets(style, removed, m_isDouble ? m_rightAmount : m_leftAmount, removed);
    const int before = m_leftExit.sideStreetsBefore();
    float offset = before * style->laneWidth() * 0.5f;
    if (m_isDouble)
        offset = -offset;
    m_points[0].m_coordinates[0] = offset;
    m_points[0].m_coordinates[1] = 100.0f;
    m_points[0].m_coordinates[2] = 0.0f;
    m_points[1].m_coordinates[0] = offset;
    m_points[1].m_coordinates[1] = -200.0f;
    m_points[1].m_coordinates[2] = 0.0f;
    CG3dVertex start = {{0.0f}};
    const float amountWidth = m_amount * style->laneWidth();
    const float half = m_isDouble ? 0.5f * amountWidth : -0.5f * amountWidth;
    offset += half;
    start.m_coordinates[0] = offset;
    m_selection.m_isSet = 0;
    int isFound = 0;
    if (isSplit) {
        if (tile->m_maneuverAmount == 2 && !tile->symbol(tile->maneuver(1))->m_type)
            isFound = m_selection.find(tile, tile->streetOf(1));
        if (!isFound)
            isFound = m_selection.find(tile, tile->streetOf(0) + 1);
    }
    CG3dVertex leftEnd;
    CG3dVertex rightEnd;
    const int isCalculated = m_leftExit.calculate(isLeft, style, isSplit && *&isFound ? &m_selection : 0, &start, &leftEnd,
                                                  &rightEnd, 0, 0);
    if (isSplit) if (isLeft) if (!m_selection.m_isSet) {
        const int first = tile->streetOf(1);
        const int second = first + 1;
        int direction = tile->street(first).isLink() ^ 1;
        int next = tile->nextStreet(first, &direction);
        if (next == second)
            next = tile->nextStreet(next, &direction);
        if (tile->isStreet(first) && tile->isStreet(second) && tile->isStreet(next))
            m_rightExit.calculate(isLeft, style, 0, &leftEnd, 0, 0, 0, 0);
    }
    if (before > 0) {
        offset = (m_amount - before - 1) * (style->laneWidth() * 0.5f);
        float sign = 1.0f;
        if (!m_isDouble)
            sign = -1.0f;
        offset *= sign;
        m_arrowAmount = 4;
        CG3dVertex leftStart;
        CG3dVertex leftSide;
        CG3dVertex rightSide;
        CG3dVertex rightStart;
        m_leftExit.getPoints(&leftStart, &rightStart, &leftEnd, &rightEnd, &leftSide, &rightSide);
        float x;
        float y;
        float t;
        intersectLines(x, y, t, offset, 0.0f, 0.0f, 1.0f, leftStart.m_coordinates[0], leftStart.m_coordinates[1],
                       rightStart.m_coordinates[0], rightStart.m_coordinates[1]);
        leftEnd.m_coordinates[1] += 3.0f;
        leftSide.m_coordinates[1] -= 3.0f;
        m_arrow[0][0] = x;
        m_arrow[0][1] = y + 5.0f;
        m_arrow[0][2] = 0.0f;
        m_arrow[1][0] = x;
        m_arrow[1][1] = y;
        m_arrow[1][2] = 0.0f;
        m_arrow[3][0] = leftStart.m_coordinates[0];
        m_arrow[3][1] = leftStart.m_coordinates[1];
        m_arrow[3][2] = leftStart.m_coordinates[2];
        m_arrow[2][0] = (m_arrow[1][0] + m_arrow[3][0]) * 0.5f;
        m_arrow[2][1] = (m_arrow[1][1] + m_arrow[3][1]) * 0.5f;
        m_arrow[2][2] = (m_arrow[1][2] + m_arrow[3][2]) * 0.5f;
        m_arrow[7][0] = leftEnd.m_coordinates[0];
        m_arrow[7][1] = leftEnd.m_coordinates[1];
        m_arrow[7][2] = leftEnd.m_coordinates[2];
        m_arrow[6][0] = (m_arrow[5][0] + m_arrow[7][0]) * 0.5f;
        m_arrow[6][1] = (m_arrow[5][1] + m_arrow[7][1]) * 0.5f;
        m_arrow[6][2] = (m_arrow[5][2] + m_arrow[7][2]) * 0.5f;
        const float step = (m_arrow[7][1] - m_arrow[3][1]) * 0.25f;
        m_arrow[4][0] = m_arrow[3][0];
        m_arrow[4][1] = m_arrow[3][1] + step;
        m_arrow[4][2] = m_arrow[3][2];
        m_arrow[5][0] = m_arrow[3][0];
        m_arrow[5][1] = m_arrow[3][1] + 2.0f * step;
        m_arrow[5][2] = m_arrow[3][2];
        m_arrow[6][0] = m_arrow[3][0];
        m_arrow[6][1] = m_arrow[3][1] + 3.0f * step;
        m_arrow[6][2] = m_arrow[3][2];
        m_arrow[8][0] = leftEnd.m_coordinates[0] + rightEnd.m_coordinates[0] * 7.0f;
        m_arrow[8][1] = leftEnd.m_coordinates[1] + rightEnd.m_coordinates[1] * 7.0f;
        m_arrow[8][2] = leftEnd.m_coordinates[2];
        if (!m_isSecond) {
            m_arrowAmount = 5;
            m_arrow[9][0] = leftSide.m_coordinates[0];
            m_arrow[9][1] = leftSide.m_coordinates[1];
            m_arrow[9][2] = leftSide.m_coordinates[2];
            m_arrow[10][0] = leftSide.m_coordinates[0];
            m_arrow[10][1] = leftSide.m_coordinates[1] - 10.0f;
            m_arrow[10][2] = leftSide.m_coordinates[2];
            m_arrow[8][0] = (m_arrow[9][0] + m_arrow[7][0]) * 0.5f;
            m_arrow[8][1] = (m_arrow[9][1] + m_arrow[7][1]) * 0.5f;
            m_arrow[8][2] = (m_arrow[9][2] + m_arrow[7][2]) * 0.5f;
            if (m_rightExit.isCalculated())
                m_arrow[10][1] -= 50.0f;
            if (isSplit) {
                const float x = m_arrow[10][0];
                m_arrowAmount = 6;
                m_arrow[12][0] = x;
                m_arrow[12][1] = (rightSide.m_coordinates[1] + m_arrow[10][1]) * 0.5f;
                m_arrow[12][2] = m_arrow[10][2];
                m_arrow[11][0] = (m_arrow[12][0] + m_arrow[10][0]) * 0.5f;
                m_arrow[11][1] = (m_arrow[12][1] + m_arrow[10][1]) * 0.5f;
                m_arrow[11][2] = (m_arrow[12][2] + m_arrow[10][2]) * 0.5f;
            }
        } else if (m_rightExit.isCalculated()) {
            m_arrow[8][1] -= 50.0f;
        }
    } else {
        m_arrowAmount = 2;
        offset = (m_amount - 1) * (style->laneWidth() * 0.5f);
        float sign = 1.0f;
        if (!m_isDouble)
            sign = -1.0f;
        CG3dVertex leftStart;
        CG3dVertex rightStart;
        m_leftExit.getPoints(&leftStart, &rightStart, &leftEnd, &rightEnd, 0, 0);
        m_arrow[0][0] = sign * offset;
        m_arrow[0][1] = 15.0f;
        m_arrow[0][2] = 0.0f;
        if (rightStart.m_coordinates[0] != 0.0f) {
            offset *= sign;
            const float distance = rightStart.m_coordinates[1] * ((leftStart.m_coordinates[0] - offset) / rightStart.m_coordinates[0]);
            m_arrow[1][0] = offset;
            m_arrow[1][1] = m_arrow[0][1] + distance;
            m_arrow[1][2] = 0.0f;
            float length = m_arrow[1][1] - m_arrow[0][1];
            if (length < 0.0f)
                length = -length;
            m_arrow[2][0] = (m_arrow[1][0] + leftStart.m_coordinates[0]) * 0.5f;
            m_arrow[2][1] = (m_arrow[1][1] + leftStart.m_coordinates[1]) * 0.5f;
            m_arrow[2][2] = 0.0f;
            m_arrow[3][0] = leftStart.m_coordinates[0];
            m_arrow[3][1] = leftStart.m_coordinates[1];
            m_arrow[3][2] = 0.0f;
            m_arrow[4][0] = leftStart.m_coordinates[0] + rightEnd.m_coordinates[0] * length;
            m_arrow[4][1] = leftStart.m_coordinates[1] + rightEnd.m_coordinates[1] * length;
            m_arrow[4][2] = 0.0f;
        }
    }
    return isCalculated;
}
