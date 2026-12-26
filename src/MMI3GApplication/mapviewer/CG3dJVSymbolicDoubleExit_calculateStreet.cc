/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _FSin=0x0804a10c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGMapJVRenderer.h"

extern "C" {
float _FSin(float value, unsigned quadrant);
float squareRoot(float value) __asm__("FUN_08049788");
}

static const float ExitAngle = 0.61086524f;

static inline float cosine(float angle)
{
    return _FSin(angle, 1);
}

static inline float sine(float angle)
{
    return _FSin(angle, 0);
}

static inline float borderOffset(const CGMapSymbolicJVStyleDB *style, int isRamp)
{
    return isRamp ? style->borderWidth() : -style->borderWidth();
}

static inline const CG3dVertex *vertexOf(const float (*points)[3])
{
    return reinterpret_cast<const CG3dVertex *>(points);
}

int CG3dJVSymbolicDoubleExit::calculateStreet(int isRamp, const CGMapSymbolicJVStyleDB *const style,
                                              const CG3dVertex *start, float *before, float *after, int isBorder,
                                              int side, float *lanes)
{
    CG3dPolyline &curve = isBorder ? m_rightCurveLine : m_leftCurveLine;
    CG3dPolyline &edge = isBorder ? m_rightEdgeLine : m_leftEdgeLine;
    CG3dPolyline &left = isBorder ? m_frontLine : m_leftSideLine;
    CG3dPolyline &right = isBorder ? m_backLine : m_rightSideLine;
    int isCalculated = 0;
    m_ba0 = isRamp;
    if (start && curve.vertices() && edge.vertices()) {
        float origin[3] = {0.0f};
        origin[0] = start->m_coordinates[0];
        origin[1] = start->m_coordinates[1];
        origin[2] = start->m_coordinates[2];
        const float laneWidth = style->laneWidth();
        const float direction = isRamp ? 1.0f : -1.0f;
        if (m_isSecond) {
            if (m_sideStreetsBefore && m_sideStreetsAmount) {
                const float cosAngle = cosine(ExitAngle);
                float sinAngle = sine(ExitAngle);
                const float beforeWidth = m_sideStreetsBefore * laneWidth;
                const float restWidth = (m_sideStreetsBefore - m_side) * laneWidth * direction;
                const float sideWidth = m_side * laneWidth * direction;
                const float gap = laneWidth + laneWidth;
                m_lengthBefore = direction * cosAngle;
                m_lengthAfter = -sinAngle;
                if (sinAngle == 0.0f)
                    sinAngle = 1.0f;
                const float length = cosAngle * laneWidth / sinAngle;
                m_widthAfter = squareRoot(length * length + laneWidth * laneWidth);
                const float width = m_sideStreetsAmount * m_widthAfter;
                if (side)
                    origin[1] -= width * 0.5f + gap + gap;
                const float end = origin[1] + width * 0.5f + gap;
                const float inner = end - laneWidth;
                const float bend = m_lengthAfter * beforeWidth / sinAngle + (origin[1] + width * 0.5f);
                const float outer = laneWidth + bend;
                m_widthBefore = end;
                float corners[11][3] = {{0.0f}};
                corners[0][0] = origin[0] + restWidth;
                corners[0][1] = origin[1] + width * 0.5f + gap + gap;
                corners[0][2] = origin[2];
                corners[1][0] = origin[0] + restWidth;
                corners[1][1] = origin[1] + width * 0.5f + gap + laneWidth;
                corners[1][2] = origin[2];
                corners[2][0] = origin[0] + restWidth + sideWidth * 0.5f;
                corners[2][1] = origin[1] + width * 0.5f + gap + laneWidth * 0.5f;
                corners[2][2] = origin[2];
                corners[3][0] = origin[0] + direction * beforeWidth;
                corners[3][1] = end;
                corners[3][2] = origin[2];
                corners[4][0] = origin[0] + direction * beforeWidth;
                corners[4][1] = inner;
                corners[4][2] = origin[2];
                corners[5][0] = origin[0] + direction * beforeWidth;
                corners[5][1] = inner;
                corners[5][2] = origin[2];
                corners[6][0] = origin[0] + direction * beforeWidth;
                corners[6][1] = outer;
                corners[6][2] = origin[2];
                corners[7][0] = origin[0] + direction * beforeWidth;
                corners[7][1] = bend;
                corners[7][2] = origin[2];
                corners[8][0] = origin[0] + direction * beforeWidth + laneWidth * m_lengthBefore;
                corners[8][1] = origin[1] + width * 0.5f + beforeWidth * m_lengthAfter / sinAngle
                    + laneWidth * m_lengthAfter;
                corners[8][2] = origin[2];
                corners[9][0] = origin[0] + direction * beforeWidth + m_lengthBefore * 10.0f;
                corners[9][1] = origin[1] + width * 0.5f + beforeWidth * m_lengthAfter / sinAngle
                    + m_lengthAfter * 10.0f;
                corners[9][2] = origin[2];
                corners[10][0] = origin[0] + direction * beforeWidth + laneWidth * m_lengthBefore * 4.0f * 8.0f;
                corners[10][1] = origin[1] + width * 0.5f + beforeWidth * m_lengthAfter / sinAngle
                    + laneWidth * m_lengthAfter * 4.0f * 8.0f;
                corners[10][2] = origin[2];
                const float offset = borderOffset(style, isRamp);
                if (isBorder) {
                    corners[0][0] += offset;
                    corners[1][0] += offset;
                    corners[2][0] += offset;
                    corners[3][0] += offset;
                    corners[4][0] += offset;
                    corners[5][0] += offset;
                    corners[6][0] += offset;
                    corners[7][0] += offset;
                    corners[8][0] += offset;
                    corners[9][0] += offset;
                    corners[10][0] += offset;
                }
                float ends[3][3] = {{0.0f}};
                ends[0][0] = origin[0];
                ends[0][1] = corners[0][1];
                ends[0][2] = corners[0][2];
                ends[1][0] = origin[0];
                ends[1][1] = origin[1] - width * 0.5f;
                ends[1][2] = corners[0][2];
                ends[2][0] = origin[0];
                ends[2][1] = origin[1] - width * 0.5f;
                ends[2][2] = corners[0][2];
                edge.setCurves(vertexOf(corners), 11);
                m_endLine.setCurves(vertexOf(ends), 3);
                const unsigned short amount = edge.amount();
                const CG3dVertex *last = &edge.vertices()[amount - 1];
                curve.setAmount(2);
                curve.vertices()[0].m_coordinates[0] = origin[0];
                curve.vertices()[0].m_coordinates[1] = origin[1] - width * 0.5f;
                curve.vertices()[0].m_coordinates[2] = origin[2];
                curve.vertices()[1].m_coordinates[0] = last->m_coordinates[0];
                curve.vertices()[1].m_coordinates[1] = last->m_coordinates[1] - width;
                curve.vertices()[1].m_coordinates[2] = last->m_coordinates[2];
                m_corners[2].m_coordinates[0] = curve.vertices()[1].m_coordinates[0];
                m_corners[2].m_coordinates[1] = curve.vertices()[1].m_coordinates[1];
                m_corners[2].m_coordinates[2] = curve.vertices()[1].m_coordinates[2];
                m_corners[0].m_coordinates[0] = curve.vertices()[0].m_coordinates[0];
                m_corners[0].m_coordinates[1] = curve.vertices()[0].m_coordinates[1];
                m_corners[0].m_coordinates[2] = curve.vertices()[0].m_coordinates[2];
                if (isBorder) {
                    curve.vertices()[0].m_coordinates[0] -= offset;
                    curve.vertices()[1].m_coordinates[0] -= offset;
                }
                m_rightStart.m_coordinates[0] = m_lengthBefore;
                m_rightStart.m_coordinates[1] = m_lengthAfter;
                m_rightStart.m_coordinates[2] = 0.0f;
                m_rightEnd.m_coordinates[2] = 0.0f;
                m_rightEnd.m_coordinates[0] = m_lengthBefore;
                m_rightEnd.m_coordinates[1] = m_lengthAfter;
                CG3dVertex &leftStart = m_leftStart;
                const CG3dVertex &corner = m_corners[0];
                const float streetsBefore = m_sideStreetsBefore;
                const float shift = m_ba0 ? laneWidth * streetsBefore * 0.5f : -laneWidth * streetsBefore * 0.5f;
                leftStart.m_coordinates[0] = corner.m_coordinates[0] + shift;
                m_leftStart.m_coordinates[1] = m_widthBefore;
                m_leftStart.m_coordinates[2] = m_corners[0].m_coordinates[2];
                m_leftEnd.m_coordinates[0] = m_leftStart.m_coordinates[0];
                m_leftEnd.m_coordinates[1] = m_corners[0].m_coordinates[1] + m_sideStreetsAmount * m_widthAfter * 0.5f
                    + direction * m_sideStreetsBefore * laneWidth * m_lengthAfter / m_lengthBefore * 0.5f
                    + (m_leftEnd.m_coordinates[0] - m_corners[0].m_coordinates[0]) * m_lengthAfter / m_lengthBefore;
                m_leftEnd.m_coordinates[2] = m_leftStart.m_coordinates[2];
            } else {
                const float cosAngle = cosine(ExitAngle);
                const float sinAngle = sine(ExitAngle);
                const float length = sinAngle == 0.0f ? 1.0f : laneWidth / sinAngle;
                const float half = length * 0.5f;
                const float x = direction * sinAngle;
                const float y = -cosAngle;
                if (side)
                    origin[1] -= half + half;
                float corners[5][3] = {{0.0f}};
                corners[0][0] = origin[0];
                corners[0][1] = origin[1] + half + half;
                corners[0][2] = origin[2];
                corners[1][0] = origin[0];
                corners[1][1] = origin[1] + half;
                corners[1][2] = origin[2];
                corners[2][0] = origin[0] + x * half;
                corners[2][1] = origin[1] + half + half * y;
                corners[2][2] = origin[2];
                corners[3][0] = origin[0] + x * half * 4.0f;
                corners[3][1] = origin[1] + half + half * y * 4.0f;
                corners[3][2] = origin[2];
                corners[4][0] = origin[0] + x * half * 16.0f;
                corners[4][1] = origin[1] + half + half * y * 16.0f;
                corners[4][2] = origin[2];
                const float offset = borderOffset(style, isRamp);
                if (isBorder) {
                    corners[0][0] += offset;
                    corners[1][0] += offset;
                    corners[2][0] += offset;
                    corners[3][0] += offset;
                    corners[4][0] += offset;
                }
                edge.removeLast();
                edge.setCurves(vertexOf(corners), 5);
                edge.addLast();
                CG3dVertex *const last = edge.vertex(edge.amount()) - 1;
                last->m_coordinates[0] = corners[4][0] + x * laneWidth * 8.0f;
                last->m_coordinates[1] = corners[4][1] + y * laneWidth * 8.0f;
                last->m_coordinates[2] = origin[2];
                curve.setAmount(2);
                curve.vertices()[0].m_coordinates[0] = origin[0];
                curve.vertices()[0].m_coordinates[1] = origin[1] - length * 0.5f;
                curve.vertices()[0].m_coordinates[2] = origin[2];
                curve.vertices()[1].m_coordinates[0] = origin[0] + x * laneWidth * 4.0f * 8.0f;
                curve.vertices()[1].m_coordinates[1] = origin[1] + y * laneWidth * 4.0f * 8.0f - length * 0.5f;
                curve.vertices()[1].m_coordinates[2] = origin[2];
                if (isBorder) {
                    curve.vertices()[0].m_coordinates[0] -= offset;
                    curve.vertices()[1].m_coordinates[0] -= offset;
                }
                m_rightEnd.m_coordinates[0] = x;
                m_rightEnd.m_coordinates[1] = y;
                m_rightStart.m_coordinates[0] = x;
                m_rightStart.m_coordinates[1] = y;
                m_rightStart.m_coordinates[2] = 0.0f;
                m_rightEnd.m_coordinates[2] = 0.0f;
                m_leftStart.m_coordinates[0] = origin[0] + m_rightStart.m_coordinates[0] * laneWidth;
                m_leftStart.m_coordinates[1] = origin[1] + m_rightStart.m_coordinates[1] * laneWidth;
                m_leftStart.m_coordinates[2] = origin[2];
            }
        } else if (m_sideStreetsBefore && m_sideStreetsAmount) {
            const float cosAngle = cosine(ExitAngle);
            float sinAngle = sine(ExitAngle);
            const float beforeWidth = m_sideStreetsBefore * laneWidth;
            const float gap = laneWidth + laneWidth;
            if (sinAngle == 0.0f)
                sinAngle = 1.0f;
            const float length = laneWidth * cosAngle / sinAngle;
            m_widthAfter = squareRoot(length * length + laneWidth * laneWidth);
            const float amount = m_sideStreetsAmount;
            const float width = m_widthAfter * amount;
            float distance = style->exitDistance();
            if (distance == 0.0f)
                distance = laneWidth;
            m_lengthBefore = direction * cosAngle;
            m_lengthAfter = -sinAngle;
            const float top = width * 0.5f + origin[1] + gap;
            const float inner = top - laneWidth;
            const float leftX = origin[0] + direction * beforeWidth;
            const float leftY = beforeWidth * m_lengthAfter / sinAngle + (width * 0.5f + origin[1]);
            const float leftTop = laneWidth + leftY;
            const float nearX = origin[0] + direction * distance;
            const float nearY = direction * distance * m_lengthAfter / m_lengthBefore + origin[1] - width * 0.5f;
            const float farX = nearX + laneWidth * amount * direction;
            const float middleX = (leftX + farX) * 0.5f;
            const float middleY = (leftY + nearY) * 0.5f;
            const float firstX = (leftX + middleX) * 0.5f;
            const float firstY = (middleY + leftY) * 0.5f;
            const float lastX = (farX + middleX) * 0.5f;
            const float lastY = (middleY + nearY) * 0.5f;
            m_widthBefore = top;
            float corners[15][3] = {{0.0f}};
            corners[0][0] = origin[0];
            corners[0][1] = origin[1] + width * 0.5f + gap + gap;
            corners[0][2] = origin[2];
            corners[1][0] = origin[0];
            corners[1][1] = origin[1] + width * 0.5f + gap + laneWidth;
            corners[1][2] = origin[2];
            corners[2][0] = origin[0] + direction * beforeWidth * 0.5f;
            corners[2][1] = origin[1] + width * 0.5f + gap + laneWidth * 0.5f;
            corners[2][2] = origin[2];
            corners[3][0] = origin[0] + direction * beforeWidth;
            corners[3][1] = top;
            corners[3][2] = origin[2];
            corners[4][0] = origin[0] + direction * beforeWidth;
            corners[4][1] = inner;
            corners[4][2] = origin[2];
            corners[5][0] = origin[0] + direction * beforeWidth;
            corners[5][1] = inner;
            corners[5][2] = origin[2];
            corners[6][0] = origin[0] + direction * beforeWidth;
            corners[6][1] = leftTop;
            corners[6][2] = origin[2];
            corners[7][0] = leftX;
            corners[7][1] = leftY;
            corners[7][2] = origin[2];
            corners[8][0] = firstX;
            corners[8][1] = firstY;
            corners[8][2] = origin[2];
            corners[9][0] = middleX;
            corners[9][1] = middleY;
            corners[9][2] = origin[2];
            corners[10][0] = lastX;
            corners[10][1] = lastY;
            corners[10][2] = origin[2];
            corners[11][0] = farX;
            corners[11][1] = nearY;
            corners[11][2] = origin[2];
            corners[12][0] = farX;
            corners[12][1] = nearY - laneWidth;
            corners[12][2] = origin[2];
            corners[13][0] = farX;
            corners[13][1] = nearY - 50.0f;
            corners[13][2] = origin[2];
            corners[14][0] = farX;
            corners[14][1] = nearY - 130.0f;
            corners[14][2] = origin[2];
            float bends[5][3] = {{0.0f}};
            bends[0][0] = origin[0];
            bends[0][1] = origin[1] - width * 0.5f;
            bends[0][2] = origin[2];
            bends[1][0] = nearX;
            bends[1][1] = nearY;
            bends[1][2] = origin[2];
            bends[2][0] = nearX;
            bends[2][1] = nearY - laneWidth;
            bends[2][2] = origin[2];
            bends[3][0] = nearX;
            bends[3][1] = nearY - 50.0f;
            bends[3][2] = origin[2];
            bends[4][0] = nearX;
            bends[4][1] = nearY - 130.0f;
            bends[4][2] = origin[2];
            m_corners[0].m_coordinates[0] = bends[0][0];
            m_corners[0].m_coordinates[1] = bends[0][1];
            m_corners[0].m_coordinates[2] = bends[0][2];
            m_corners[1].m_coordinates[0] = bends[1][0];
            m_corners[1].m_coordinates[1] = bends[1][1];
            m_corners[1].m_coordinates[2] = bends[1][2];
            m_corners[2].m_coordinates[0] = bends[2][0];
            m_corners[2].m_coordinates[1] = bends[2][1];
            m_corners[2].m_coordinates[2] = bends[2][2];
            m_corners[3].m_coordinates[0] = corners[10][0];
            m_corners[3].m_coordinates[1] = corners[10][1];
            m_corners[3].m_coordinates[2] = corners[10][2];
            m_corners[4].m_coordinates[0] = corners[11][0];
            m_corners[4].m_coordinates[1] = corners[11][1];
            m_corners[4].m_coordinates[2] = corners[11][2];
            m_corners[5].m_coordinates[0] = corners[12][0];
            m_corners[5].m_coordinates[1] = corners[12][1];
            m_corners[5].m_coordinates[2] = corners[12][2];
            if (before) {
                *before++ = corners[12][0];
                *before++ = corners[12][1] - gap;
                *before = corners[12][2];
            }
            const float offset = borderOffset(style, isRamp);
            if (isBorder) {
                corners[0][0] += offset;
                corners[1][0] += offset;
                corners[2][0] += offset;
                corners[3][0] += offset;
                corners[4][0] += offset;
                corners[5][0] += offset;
                corners[6][0] += offset;
                corners[7][0] += offset;
                corners[8][0] += offset;
                corners[9][0] += offset;
                corners[10][0] += offset;
                corners[11][0] += offset;
                corners[12][0] += offset;
                corners[13][0] += offset;
                corners[14][0] += offset;
                bends[0][1] -= style->borderWidth();
                bends[1][1] -= style->borderWidth();
                bends[1][0] -= offset;
                bends[2][0] -= offset;
                bends[3][0] -= offset;
                bends[4][0] -= offset;
            }
            float ends[3][3] = {{0.0f}};
            ends[0][0] = corners[0][0];
            ends[0][1] = corners[0][1];
            ends[0][2] = corners[0][2];
            ends[1][0] = corners[0][0];
            ends[1][1] = origin[1] - width * 0.5f;
            ends[1][2] = corners[0][2];
            ends[2][0] = corners[0][0];
            ends[2][1] = origin[1] - width * 0.5f;
            ends[2][2] = corners[0][2];
            m_endLine.setCurves(vertexOf(ends), 3);
            edge.setCurves(vertexOf(corners), m_selection.m_isSet ? 13 : 15);
            curve.setCurves(vertexOf(bends), m_selection.m_isSet ? 3 : 5);
            left.setCurved(0);
            right.setCurved(0);
            if (m_selection.m_isSet) {
                if (m_selection.m_streetType < m_sideStreetsAmount)
                    m_selection.m_streetType = m_sideStreetsAmount;
                float lines[3][3];
                lines[0][0] = lines[1][0] = lines[2][0] = curve.vertex(curve.amount() - 1)->m_coordinates[0];
                lines[0][2] = lines[1][2] = lines[2][2] = curve.vertex(curve.amount() - 1)->m_coordinates[2];
                lines[0][1] = curve.vertex(curve.amount() - 1)->m_coordinates[1];
                if (!lanes) {
                    lines[1][1] = lines[0][1] - 40.0f;
                    lines[2][1] = lines[0][1] - 80.0f;
                } else {
                    lines[1][1] = lines[0][1] - 10.0f;
                    lines[2][1] = lines[0][1] - 15.0f;
                    *lanes++ = lines[2][0];
                    *lanes++ = lines[2][1];
                    *lanes = lines[2][2];
                }
                lines[2][1] -= 100.0f;
                left.setCurves(vertexOf(lines), 3);
                lines[0][0] = lines[1][0] = lines[2][0] = lines[0][0]
                    + (laneWidth + (isBorder ? style->borderWidth() : 0.0f)) * direction * m_selection.m_nextType;
                right.setCurves(vertexOf(lines), 3);
                if (m_tunnel) {
                    m_tunnel->setSideStreets(style, m_selection.m_streetType - m_selection.m_nextType,
                                             m_selection.m_sideType, m_selection.m_streetType - m_sideStreetsAmount);
                    m_tunnel->calculate(m_ba0, style, 0, vertexOf(lines), 0, 0, 1, 0);
                    m_tunnel->getLeftStart(&m_rightSide);
                }
            }
            m_rightStart.m_coordinates[0] = m_lengthBefore;
            m_rightStart.m_coordinates[1] = m_lengthAfter;
            m_rightStart.m_coordinates[2] = 0.0f;
            m_rightEnd.m_coordinates[2] = 0.0f;
            m_rightEnd.m_coordinates[0] = direction * sinAngle;
            m_rightEnd.m_coordinates[1] = -cosAngle;
            CG3dVertex &leftStart = m_leftStart;
            const CG3dVertex &corner = m_corners[0];
            const float streetsBefore = m_sideStreetsBefore;
            const float shift = m_ba0 ? laneWidth * streetsBefore * 0.5f : -laneWidth * streetsBefore * 0.5f;
            leftStart.m_coordinates[0] = corner.m_coordinates[0] + shift;
            m_leftStart.m_coordinates[1] = m_widthBefore;
            m_leftStart.m_coordinates[2] = m_corners[0].m_coordinates[2];
            m_leftEnd.m_coordinates[0] = m_leftStart.m_coordinates[0];
            m_leftEnd.m_coordinates[1] = m_corners[0].m_coordinates[1] + m_sideStreetsAmount * m_widthAfter * 0.5f
                + m_sideStreetsBefore * direction * laneWidth * m_lengthAfter / m_lengthBefore * 0.5f;
            m_leftEnd.m_coordinates[2] = m_leftStart.m_coordinates[2];
            if (m_selection.m_isSet)
                m_leftSide.m_coordinates[0] = bends[1][0] + direction * m_selection.m_nextType * laneWidth * 0.5f;
            else
                m_leftSide.m_coordinates[0] = (bends[1][0] + corners[11][0]) * 0.5f;
            m_leftSide.m_coordinates[1] = (bends[1][1] + corners[11][1]) * 0.5f;
            m_leftSide.m_coordinates[2] = (bends[1][2] + corners[11][2]) * 0.5f;
        } else {
            float farY = -100.0f;
            const float middle = origin[0];
            const float x = 3.0f * laneWidth * 0.5f * direction + middle;
            const float half = laneWidth * 0.5f;
            const float y = origin[1] + half;
            const float gap = laneWidth + laneWidth;
            float corners[3][3] = {{0.0f}};
            corners[0][0] = origin[0];
            corners[0][1] = origin[1] - half;
            corners[0][2] = origin[2];
            corners[1][0] = origin[0] + direction * half;
            corners[1][1] = origin[1] - half;
            corners[1][2] = origin[2];
            corners[2][0] = origin[0] + direction * half;
            corners[2][1] = origin[1] - (laneWidth + 0.0);
            corners[2][2] = origin[2];
            if (isBorder) {
                const float offset = isRamp ? -style->borderWidth() : style->borderWidth();
                corners[0][0] += offset;
                corners[0][1] -= style->borderWidth();
                corners[1][0] += offset;
                corners[1][1] -= style->borderWidth();
                corners[2][0] += offset;
            }
            curve.removeLast();
            curve.setCurves(vertexOf(corners), 3);
            curve.addLast();
            curve.setVertex(curve.amount() - 1, curve.vertex(curve.amount() - 2));
            curve.vertices()[curve.amount() - 1].m_coordinates[1] = farY;
            float bends[5][3] = {{0.0f}};
            bends[0][0] = middle;
            bends[0][1] = gap + y;
            bends[0][2] = origin[2];
            bends[1][0] = middle;
            bends[1][1] = laneWidth + y;
            bends[1][2] = origin[2];
            bends[2][0] = (middle + x) * 0.5f;
            bends[2][1] = y;
            bends[2][2] = origin[2];
            bends[3][0] = x;
            bends[3][1] = y - laneWidth;
            bends[3][2] = origin[2];
            bends[4][0] = x;
            bends[4][1] = y - gap;
            bends[4][2] = origin[2];
            if (isBorder) {
                const float offset = borderOffset(style, isRamp);
                bends[0][0] += offset;
                bends[1][0] += offset;
                bends[1][1] += offset * 0.7;
                bends[2][0] += style->borderWidth();
                bends[2][1] += offset * 0.7;
                bends[3][0] += offset;
                bends[3][1] += offset * 0.7;
                bends[4][0] += offset;
            }
            edge.removeLast();
            edge.setCurves(vertexOf(bends), 5);
            edge.addLast();
            edge.setVertex(edge.amount() - 1, edge.vertex(edge.amount() - 2));
            edge.vertices()[edge.amount() - 1].m_coordinates[1] = farY;
            m_rightStart.m_coordinates[0] = m_ba0 ? 1.0f : -1.0f;
            m_rightStart.m_coordinates[1] = -0.8f;
            m_rightStart.m_coordinates[2] = 0.0f;
            m_rightEnd.m_coordinates[0] = 0.0f;
            m_rightEnd.m_coordinates[1] = -1.0f;
            m_rightEnd.m_coordinates[2] = 0.0f;
            m_leftStart.m_coordinates[0] = origin[0] + m_rightStart.m_coordinates[0] * laneWidth;
            m_leftStart.m_coordinates[1] = origin[1] + m_rightStart.m_coordinates[1] * laneWidth;
            m_leftStart.m_coordinates[2] = origin[2] + m_rightStart.m_coordinates[2];
            m_rightStart.m_coordinates[0] = m_rightStart.m_coordinates[0] / 1.281;
            m_rightStart.m_coordinates[1] = m_rightStart.m_coordinates[1] / 1.281;
            if ((after && before) != 0) {
                *after++ = m_rightEnd.m_coordinates[0];
                *after++ = m_rightEnd.m_coordinates[1];
                *after = m_rightEnd.m_coordinates[2];
                const CG3dVertex *last = edge.vertex(edge.amount()) - 2;
                *before++ = last->m_coordinates[0];
                *before++ = last->m_coordinates[1];
                *before = last->m_coordinates[2];
            }
        }
        isCalculated = 1;
    }
    return isCalculated;
}
