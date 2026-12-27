/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN13CGLineStippleC1Ev=0x080c488c _ZN13CGLineStippleC1Ejf=0x080c492c */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork.h"
#include "CGMapJVRenderer.h"

extern "C" {
void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
void glDrawArrays(unsigned mode, int first, int amount) __asm__("FUN_08049e50");
}

enum { GL_LINE_STRIP = 3, GL_TRIANGLE_STRIP = 5, GL_TRIANGLE_FAN = 6, GL_FLOAT = 0x1406 };

enum {
    PointAmount = 100,
    LastCurvePoint = 35,
    CornerPoint = 28,
    ShortAmount = 2,
    MiddleAmount = 10,
    LongAmount = 12,
    ShortCorners = 3,
    MiddleCorners = 7,
    LongCorners = 11
};

static const unsigned SolidLine = 0xffffffff;
static const unsigned EndLine = 0xf0f0f0f0;
static const unsigned DashedLine = 0xfc00fc00;

static inline void setColor(const CGLineColor *color)
{
    if (color)
        glColor4f(color->m_red, color->m_green, color->m_blue, color->m_alpha);
}

void CG3dJVSymbolicDoubleExit::drawStreet(const CGMapSymbolicJVStyleDB *const style, const int isBorder, const void *const options)
{
    float points[PointAmount][3];
    setColor(&style->lineColor());
    CG3dPolyline &curve = isBorder ? m_rightCurveLine : m_leftCurveLine;
    CG3dPolyline &edge = isBorder ? m_rightEdgeLine : m_leftEdgeLine;
    CG3dPolyline &left = isBorder ? m_frontLine : m_leftSideLine;
    CG3dPolyline &right = isBorder ? m_backLine : m_rightSideLine;
    if (!isBorder) {
        const float side = m_ba0 ? 1.0f : -1.0f;
        curve.getVertex(0, reinterpret_cast<CG3dVertex *>(points[0]));
        curve.getVertex(0, reinterpret_cast<CG3dVertex *>(points[1]));
        points[1][0] -= side * style->laneWidth() * 0.5f;
        edge.getVertex(0, reinterpret_cast<CG3dVertex *>(points[2]));
        edge.getVertex(0, reinterpret_cast<CG3dVertex *>(points[3]));
        points[3][0] = points[1][0];
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }
    if (m_isSecond) {
        unsigned short i;
        curve.getVertex(0, reinterpret_cast<CG3dVertex *>(points[0]));
        for (i = 0; i < edge.amount(); i++)
            edge.getVertex(i, reinterpret_cast<CG3dVertex *>(points[i + 1]));
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_FAN, 0, i + 1);
        curve.getVertex(0, reinterpret_cast<CG3dVertex *>(points[0]));
        curve.getVertex(1, reinterpret_cast<CG3dVertex *>(points[1]));
        edge.getVertex(edge.amount() - 1, reinterpret_cast<CG3dVertex *>(points[2]));
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 3);
        if (isBorder == 1) {
            glVertexPointer(3, GL_FLOAT, 0, curve.vertices());
            glDrawArrays(GL_LINE_STRIP, 0, curve.amount());
            glVertexPointer(3, GL_FLOAT, 0, edge.vertices());
            glDrawArrays(GL_LINE_STRIP, 0, edge.amount());
        }
    } else if (m_sideStreetsBefore && m_sideStreetsAmount) {
        curve.getVertex(0, reinterpret_cast<CG3dVertex *>(points[0]));
        unsigned short i = 0;
        const unsigned corner = edge.amount() / 7 * 5;
        for (; i <= corner; i++)
            edge.getVertex(i, reinterpret_cast<CG3dVertex *>(points[i + 1]));
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_FAN, 0, i + 1);
        edge.getVertex(corner, reinterpret_cast<CG3dVertex *>(points[0]));
        for (i = 0; i <= curve.amount(); i++)
            curve.getVertex(i, reinterpret_cast<CG3dVertex *>(points[i + 1]));
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_FAN, 0, i + 1);
        curve.getVertex(curve.amount() - 1, reinterpret_cast<CG3dVertex *>(points[0]));
        for (i = corner; i <= edge.amount(); i++)
            edge.getVertex(i, reinterpret_cast<CG3dVertex *>(points[i - corner + 1]));
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_FAN, 0, i - corner + 1);
        if (isBorder == 1) {
            glVertexPointer(3, GL_FLOAT, 0, curve.vertices());
            glDrawArrays(GL_LINE_STRIP, 0, curve.amount());
            glVertexPointer(3, GL_FLOAT, 0, edge.vertices());
            glDrawArrays(GL_LINE_STRIP, 0, edge.amount());
        }
    } else {
        curve.getVertex(0, reinterpret_cast<CG3dVertex *>(points[0]));
        unsigned corner = CornerPoint;
        unsigned short i = 0;
        unsigned short j = 0;
        for (; i <= corner; i++)
            edge.getVertex(i, reinterpret_cast<CG3dVertex *>(points[i + 1]));
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_FAN, 0, CornerPoint + 2);
        i = CornerPoint;
        CG3dVertex *point = reinterpret_cast<CG3dVertex *>(points);
        for (; j <= LastCurvePoint; i++, j++) {
            curve.getVertex(j, point);
            edge.getVertex(i, point + 1);
            point += 2;
        }
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 2 * (LastCurvePoint + 1));
        if (isBorder == 1) {
            glVertexPointer(3, GL_FLOAT, 0, curve.vertices());
            glDrawArrays(GL_LINE_STRIP, 0, curve.amount());
            glVertexPointer(3, GL_FLOAT, 0, edge.vertices());
            glDrawArrays(GL_LINE_STRIP, 0, edge.amount());
        }
    }
    if (left.isCurved() && right.isCurved()) {
        left.getVertex(0, reinterpret_cast<CG3dVertex *>(points[0]));
        left.getVertex(1, reinterpret_cast<CG3dVertex *>(points[1]));
        right.getVertex(0, reinterpret_cast<CG3dVertex *>(points[3]));
        right.getVertex(1, reinterpret_cast<CG3dVertex *>(points[2]));
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    }
    if (!isBorder) {
        CGLineStipple solid(SolidLine, style->stippleWidth());
        solid.setColor(&style->stippleColor());
        curve.draw(0.0f, &solid);
        solid.restart();
        edge.draw(0.0f, &solid);
        if (left.isCurved() && right.isCurved()) {
            CGLineStipple side(SolidLine, style->stippleWidth());
            side.setColor(&style->stippleColor());
            left.draw(0.0f, &side);
            side.restart();
            right.draw(0.0f, &side);
        }
        if (m_sideStreetsBefore && m_sideStreetsAmount) {
            CGLineStipple end;
            end.setLength(style->stippleWidth());
            end.setPattern(EndLine);
            end.setColor(&style->stippleColor());
            m_endLine.draw(0.0f, &end);
            float length = m_lengthBefore;
            if (length < 0.0f)
                length = -length;
            const float stippleWidth = style->stippleWidth();
            if (m_isSecond) {
                int lane = m_sideStreetsAmount;
                float y = m_corners[0].m_coordinates[1] + stippleWidth * 0.5f;
                float laneWidth = style->laneWidth();
                for (lane = lane - m_sideStreetsBefore - 1; lane >= 0; lane--) {
                    y += m_widthAfter;
                    CG3dVertex curved[ShortAmount];
                    CG3dPolyline line(curved, ShortAmount);
                    float corners[ShortCorners][3] = {{0.0f}};
                    corners[0][0] = m_corners[0].m_coordinates[0] + m_lengthBefore * laneWidth * 4.0f * 8.0f;
                    corners[0][1] = y + m_lengthAfter * laneWidth * 4.0f * 8.0f;
                    corners[0][2] = m_corners[0].m_coordinates[2];
                    corners[1][0] = m_corners[0].m_coordinates[0];
                    corners[1][1] = y;
                    corners[1][2] = m_corners[0].m_coordinates[2];
                    corners[2][0] = m_corners[0].m_coordinates[0];
                    corners[2][1] = y;
                    corners[2][2] = m_corners[0].m_coordinates[2];
                    line.setCurves(reinterpret_cast<CG3dVertex *>(corners), ShortCorners);
                    CGLineStipple stipple;
                    stipple.setLength(style->stippleWidth());
                    stipple.setPattern(DashedLine);
                    stipple.setColor(&style->stippleColor());
                    line.draw(0.0f, &stipple);
                }
                laneWidth = style->laneWidth();
                for (unsigned lane = 1; lane < m_sideStreetsBefore; lane++) {
                    const float x = m_corners[0].m_coordinates[0] + lane * (m_ba0 ? laneWidth : -laneWidth);
                    y = m_corners[0].m_coordinates[1] + (m_sideStreetsAmount + lane - m_sideStreetsBefore) * m_widthAfter
                        + lane * laneWidth * m_lengthAfter / length;
                    CG3dVertex curved[MiddleAmount];
                    CG3dPolyline line(curved, MiddleAmount);
                    float corners[MiddleCorners][3] = {{0.0f}};
                    corners[0][0] = x;
                    corners[0][1] = m_widthBefore;
                    corners[0][2] = m_corners[0].m_coordinates[2];
                    corners[1][0] = x;
                    corners[1][1] = m_widthBefore - 1.0f;
                    corners[1][2] = m_corners[0].m_coordinates[2];
                    corners[2][0] = x;
                    corners[2][1] = y + laneWidth;
                    corners[2][2] = m_corners[0].m_coordinates[2];
                    corners[3][0] = x;
                    corners[3][1] = y;
                    corners[3][2] = m_corners[0].m_coordinates[2];
                    corners[4][0] = x + m_lengthBefore * laneWidth;
                    corners[4][1] = y + m_lengthAfter * laneWidth;
                    corners[4][2] = m_corners[0].m_coordinates[2];
                    corners[5][0] = m_corners[2].m_coordinates[0];
                    corners[5][1] = m_corners[2].m_coordinates[1]
                        + (m_sideStreetsAmount + lane - m_sideStreetsBefore) * m_widthAfter;
                    corners[5][2] = m_corners[2].m_coordinates[2];
                    corners[6][0] = m_corners[2].m_coordinates[0];
                    corners[6][1] = m_corners[2].m_coordinates[1]
                        + (m_sideStreetsAmount + lane - m_sideStreetsBefore) * m_widthAfter;
                    corners[6][2] = m_corners[2].m_coordinates[2];
                    line.setCurves(reinterpret_cast<CG3dVertex *>(corners), MiddleCorners);
                    CGLineStipple stipple;
                    stipple.setLength(style->stippleWidth());
                    stipple.setPattern(DashedLine);
                    stipple.setColor(&style->stippleColor());
                    line.draw(0.0f, &stipple);
                }
            } else {
                const float laneWidth = style->laneWidth();
                const float side = m_ba0 ? 1.0f : -1.0f;
                int lane = 1;
                CG3dVertex last;
                edge.getVertex(edge.amount() - 1, &last);
                for (; lane < m_sideStreetsAmount; lane++) {
                    const int street = lane - (m_sideStreetsAmount - m_sideStreetsBefore);
                    const float x = m_corners[0].m_coordinates[0] + side * street * laneWidth;
                    const float y = m_corners[0].m_coordinates[1]
                        + (m_sideStreetsAmount + street - m_sideStreetsBefore) * m_widthAfter
                        + street * laneWidth * m_lengthAfter / length;
                    CG3dVertex curved[LongAmount];
                    CG3dPolyline line(curved, LongAmount);
                    float corners[LongCorners][3] = {{0.0f}};
                    corners[0][0] = m_corners[2].m_coordinates[0] + lane * laneWidth * side;
                    corners[0][1] = last.m_coordinates[1];
                    corners[0][2] = m_corners[2].m_coordinates[2];
                    corners[1][0] = corners[0][0];
                    corners[1][1] = m_corners[2].m_coordinates[1] - 30.0f;
                    corners[1][2] = m_corners[2].m_coordinates[2];
                    corners[2][0] = m_corners[2].m_coordinates[0]
                        + (m_corners[5].m_coordinates[0] - m_corners[2].m_coordinates[0]) / m_sideStreetsAmount * lane;
                    corners[2][1] = m_corners[2].m_coordinates[1]
                        + (m_corners[5].m_coordinates[1] - m_corners[2].m_coordinates[1]) / m_sideStreetsAmount * lane;
                    corners[2][2] = m_corners[2].m_coordinates[2]
                        + (m_corners[5].m_coordinates[2] - m_corners[2].m_coordinates[2]) / m_sideStreetsAmount * lane;
                    corners[3][0] = m_corners[1].m_coordinates[0]
                        + (m_corners[4].m_coordinates[0] - m_corners[1].m_coordinates[0]) / m_sideStreetsAmount * lane;
                    corners[3][1] = m_corners[1].m_coordinates[1]
                        + (m_corners[4].m_coordinates[1] - m_corners[1].m_coordinates[1]) / m_sideStreetsAmount * lane;
                    corners[3][2] = m_corners[1].m_coordinates[2]
                        + (m_corners[4].m_coordinates[2] - m_corners[1].m_coordinates[2]) / m_sideStreetsAmount * lane;
                    corners[4][0] = m_corners[0].m_coordinates[0]
                        + (m_corners[3].m_coordinates[0] - m_corners[0].m_coordinates[0]) / m_sideStreetsAmount * lane;
                    corners[4][1] = m_corners[0].m_coordinates[1]
                        + (m_corners[3].m_coordinates[1] - m_corners[0].m_coordinates[1]) / m_sideStreetsAmount * lane;
                    corners[4][2] = m_corners[0].m_coordinates[2]
                        + (m_corners[3].m_coordinates[2] - m_corners[0].m_coordinates[2]) / m_sideStreetsAmount * lane;
                    corners[5][0] = m_corners[0].m_coordinates[0];
                    corners[5][1] = m_corners[0].m_coordinates[1] + m_widthAfter * lane;
                    corners[5][2] = m_corners[0].m_coordinates[2];
                    corners[6][0] = m_corners[0].m_coordinates[0];
                    corners[6][1] = m_corners[0].m_coordinates[1] + m_widthAfter * lane;
                    corners[6][2] = m_corners[0].m_coordinates[2];
                    corners[7][0] = x;
                    corners[7][1] = y;
                    corners[7][2] = m_corners[0].m_coordinates[2];
                    corners[8][0] = x;
                    corners[8][1] = y + laneWidth;
                    corners[8][2] = m_corners[0].m_coordinates[2];
                    corners[9][0] = x;
                    corners[9][1] = m_widthBefore - 1.0f;
                    corners[9][2] = m_corners[0].m_coordinates[2];
                    corners[10][0] = x;
                    corners[10][1] = m_widthBefore;
                    corners[10][2] = m_corners[0].m_coordinates[2];
                    if (left.isCurved() && right.isCurved() && m_selection.m_isSet && lane < m_selection.m_nextType)
                        corners[0][1] = left.vertices()[1].m_coordinates[1];
                    corners[1][1] = (corners[0][1] + corners[2][1]) * 0.5f;
                    if (lane <= m_sideStreetsAmount - m_sideStreetsBefore) {
                        line.setCurves(reinterpret_cast<CG3dVertex *>(corners), MiddleCorners);
                    } else {
                        const float dx = (corners[3][0] - corners[7][0]) * 0.25f;
                        const float dy = (corners[3][1] - corners[7][1]) * 0.25f;
                        const float dz = (corners[3][2] - corners[7][2]) * 0.25f;
                        corners[6][0] = corners[7][0] + dx;
                        corners[6][1] = corners[7][1] + dy;
                        corners[6][2] = corners[7][2] + dz;
                        corners[5][0] = corners[7][0] + 2.0f * dx;
                        corners[5][1] = corners[7][1] + 2.0f * dy;
                        corners[5][2] = corners[7][2] + 2.0f * dz;
                        corners[4][0] = corners[7][0] + 3.0f * dx;
                        corners[4][1] = corners[7][1] + 3.0f * dy;
                        corners[4][2] = corners[7][2] + 3.0f * dz;
                        line.setCurves(reinterpret_cast<CG3dVertex *>(corners), LongCorners);
                    }
                    CGLineStipple stipple;
                    stipple.setLength(style->stippleWidth());
                    stipple.setPattern(DashedLine);
                    stipple.setColor(&style->stippleColor());
                    line.draw(0.0f, &stipple);
                }
            }
        }
    }
    if (m_tunnel) {
        if (isBorder)
            m_tunnel->draw(style, options);
        else
            m_tunnel->drawFill(style, options);
    }
}
