/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc _ZN13CGLineStippleC1Ejf=0x080c492c _ZN10CG3dBoundsC1Ev=0x080cd118 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CG3dJVSymbolicFork2.h"
#include "CGMapJVRenderer.h"

extern "C" {
void glEnable(unsigned capability) __asm__("FUN_0804c1f8");
void glDisable(unsigned capability) __asm__("FUN_08049ff4");
void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");
void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
void glTexCoordPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_08048c44");
void glDrawArrays(unsigned mode, int first, int amount) __asm__("FUN_08049e50");
void glBindTexture(unsigned target, unsigned texture) __asm__("FUN_0804c1a4");
void glEnableClientState(unsigned array) __asm__("FUN_080499d4");
void glTexEnvf(int target, int name, float value) __asm__("FUN_0804c054");
}
void setTextureParameter(int target, int name, int value) __asm__("FUN_08cf9290");

enum {
    GL_TRIANGLE_STRIP = 5,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_TEXTURE_2D = 0xde1,
    GL_NICEST = 0x1102,
    GL_FLOAT = 0x1406,
    GL_REPLACE = 0x1e01,
    GL_TEXTURE_ENV_MODE = 0x2200,
    GL_TEXTURE_ENV = 0x2300,
    GL_LINEAR = 0x2601,
    GL_TEXTURE_MAG_FILTER = 0x2800,
    GL_TEXTURE_MIN_FILTER = 0x2801,
    GL_TEXTURE_WRAP_S = 0x2802,
    GL_TEXTURE_WRAP_T = 0x2803,
    GL_REPEAT = 0x2901,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

enum { CurveAmount = 15, CornerAmount = 3, PointAmount = 90, TextureAmount = 30 };

static const unsigned SolidLine = 0xffffffff;
static const unsigned DashedLine = 0xfc00fc00;

static inline void setColor(const CGLineColor *color)
{
    if (color)
        glColor4f(color->m_red, color->m_green, color->m_blue, color->m_alpha);
}

#define minimum(a, b) ((b) < (a) ? (b) : (a))

void CG3dJVSymbolicFork2::draw(const CGMapSymbolicJVStyleDB *const style, const void *options)
{
    if (!m_amount)
        return;
    glDisable(GL_TEXTURE_2D);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    const CGLineColor *color = &style->lineColor();
    setColor(color);
    CGLineStipple center(SolidLine, style->laneWidth() * m_amount);
    CGLineStipple left(SolidLine, style->laneWidth() * m_leftAmount);
    CGLineStipple right(SolidLine, style->laneWidth() * m_rightAmount);
    CGLineStipple border(SolidLine, style->laneWidth() * style->stippleWidth());
    center.setColor(color);
    left.setColor(color);
    border.setColor(&style->stippleColor());
    border.m_length = style->stippleWidth();
    right.setColor(color);
    int i;
    for (i = LaneAmount - 1; i >= 0; i--) {
        m_lanes[i].restart();
        m_lanes[i].setColor(&style->stippleColor());
        m_lanes[i].setLength(style->stippleWidth());
        m_lanes[i].setPattern(DashedLine);
    }
    const float leftCorner = (m_leftAmount * style->laneWidth() - m_amount * style->laneWidth()) * 0.5f;
    float leftCorners[CornerAmount][3] = {{0.0f}};
    leftCorners[1][1] = -20.0f;
    leftCorners[2][1] = -100.0f;
    leftCorners[0][0] = leftCorner;
    leftCorners[1][0] = leftCorner;
    leftCorners[2][0] = leftCorner - 25.0f;
    const float rightCorner = (m_amount * style->laneWidth() - m_rightAmount * style->laneWidth()) * 0.5f;
    float rightCorners[CornerAmount][3] = {{0.0f}};
    rightCorners[1][1] = -20.0f;
    rightCorners[2][1] = -100.0f;
    rightCorners[0][0] = rightCorner;
    rightCorners[1][0] = rightCorner;
    rightCorners[2][0] = rightCorner + 25.0f;
    CG3dVertex leftCurve[CurveAmount];
    CG3dPolyline leftLine(leftCurve, CurveAmount);
    CG3dVertex rightCurve[CurveAmount];
    CG3dPolyline rightLine(rightCurve, CurveAmount);
    if (m_leftAmount)
        leftLine.setCurves(reinterpret_cast<CG3dVertex *>(leftCorners), CornerAmount);
    if (m_rightAmount)
        rightLine.setCurves(reinterpret_cast<CG3dVertex *>(rightCorners), CornerAmount);
    const float borderWidth = style->borderWidth();
    CGLineColor tunnel;
    style->getTunnelColor(&tunnel);
    CGLineColor shade;
    style->getTunnelShadeColor(&shade);
    glDisable(GL_TEXTURE_2D);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    CGLineStipple road(SolidLine, style->laneWidth() * m_amount + 2.0f * borderWidth);
    road.setColor(color);
    float points[PointAmount];
    float texture[TextureAmount][2];
    float offset;
    if (options) {
        if (style->tunnelTexture()) {
            glBindTexture(GL_TEXTURE_2D, style->tunnelTexture());
            glEnableClientState(GL_TEXTURE_COORD_ARRAY);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            setTextureParameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
            glEnable(GL_TEXTURE_2D);
        }
        offset = style->laneWidth() * m_leftAmount * 0.5f + borderWidth;
        float rightOffset = style->laneWidth() * m_rightAmount * 0.5f + borderWidth;
        i = 0;
        int isCrossed = 0;
        int first = 0;
        float crossing[2][3] = {{0.0f}};
        CG3dBounds leftBounds;
        CG3dBounds rightBounds;
        for (; !isCrossed && first < leftLine.amount() - 1; first++) {
            leftLine.getVertex(first, reinterpret_cast<CG3dVertex *>(&points[0]));
            leftLine.getVertex(first + 1, reinterpret_cast<CG3dVertex *>(&points[3]));
            rightLine.getVertex(first, reinterpret_cast<CG3dVertex *>(&points[6]));
            rightLine.getVertex(first + 1, reinterpret_cast<CG3dVertex *>(&points[9]));
            points[0] += offset;
            points[3] += offset;
            points[6] -= rightOffset;
            points[9] -= rightOffset;
            CG3dPoint2 point;
            point.set(points[0], points[1]);
            leftBounds.extend(point);
            point.set(points[3], points[4]);
            leftBounds.extend(point);
            point.set(points[6], points[7]);
            rightBounds.extend(point);
            point.set(points[9], points[10]);
            rightBounds.extend(point);
            if (leftBounds.intersects(rightBounds)) {
                const float dx = points[9] - points[6];
                const float dy = points[10] - points[7];
                const float position = ((points[0] - points[6]) * dy
                                        + (points[7] - points[1]) * dx)
                    / ((points[4] - points[1]) * dx
                       - (points[3] - points[0]) * dy);
                crossing[0][0] = points[6] + position * dx;
                crossing[0][1] = points[7] + position * dy;
                crossing[0][2] = style->tunnelHeight();
                crossing[1][0] = crossing[0][0];
                crossing[1][1] = crossing[0][1];
                crossing[1][2] = 0.0f;
                isCrossed = 1;
            }
            leftBounds.clear();
            rightBounds.clear();
        }
        for (i = 0; i < rightLine.amount(); i++) {
            rightLine.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i]));
            rightLine.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i + 3]));
            points[6 * i] -= rightOffset;
            points[6 * i + 3] -= rightOffset;
            points[6 * i + 2] = style->tunnelHeight();
            texture[2 * i][0] = static_cast<float>(i) / rightLine.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / rightLine.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        int start = 0;
        if (!isCrossed) {
            first = 0;
        } else {
            first--;
            start = 6 * first;
            for (int j = 0; j < 6; j++)
                points[start + j] = crossing[0][j];
        }
        glColor4f(shade.m_red, shade.m_green, shade.m_blue, shade.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, &points[start]);
        glTexCoordPointer(2, GL_FLOAT, 0, texture);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, (i - first) * 2);
        glDisable(GL_TEXTURE_2D);
        offset = style->laneWidth() * m_leftAmount * 0.5f + borderWidth;
        for (i = 0; i < leftLine.amount(); i++) {
            int index = i;
            index *= 6;
            float *const point = &points[6 * i];
            leftLine.getVertex(i, reinterpret_cast<CG3dVertex *>(point));
            leftLine.getVertex(i, reinterpret_cast<CG3dVertex *>(point + 3));
            point[0] -= offset;
            point[3] += offset;
            points[index + 2] = style->tunnelHeight();
            points[index + 5] = style->tunnelHeight();
            texture[2 * i][0] = static_cast<float>(i) / leftLine.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / leftLine.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        glColor4f(tunnel.m_red, tunnel.m_green, tunnel.m_blue, tunnel.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, (i - first) * 2);
        offset = style->laneWidth() * m_leftAmount * 0.5f + borderWidth;
        glEnable(GL_TEXTURE_2D);
        glColor4f(shade.m_red, shade.m_green, shade.m_blue, shade.m_alpha);
        for (i = 0; i < leftLine.amount(); i++) {
            leftLine.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i]));
            leftLine.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i + 3]));
            points[6 * i] += offset;
            points[6 * i + 3] += offset;
            points[6 * i + 2] = style->tunnelHeight();
            texture[2 * i][0] = static_cast<float>(i) / leftLine.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / leftLine.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        if (first) {
            for (int j = 0; j < 6; j++)
                points[start + j] = crossing[0][j];
        }
        glVertexPointer(3, GL_FLOAT, 0, &points[start]);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, (i - first) * 2);
        glDisable(GL_TEXTURE_2D);
        offset = style->laneWidth() * m_rightAmount * 0.5f + borderWidth;
        for (i = 0; i < rightLine.amount(); i++) {
            int index = i;
            index *= 6;
            float *const point = &points[6 * i];
            rightLine.getVertex(i, reinterpret_cast<CG3dVertex *>(point));
            rightLine.getVertex(i, reinterpret_cast<CG3dVertex *>(point + 3));
            point[0] -= offset;
            point[3] += offset;
            points[index + 2] = style->tunnelHeight();
            points[index + 5] = style->tunnelHeight();
            texture[2 * i][0] = static_cast<float>(i) / rightLine.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / rightLine.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        glColor4f(tunnel.m_red, tunnel.m_green, tunnel.m_blue, tunnel.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, rightLine.amount() * 2);
        offset = style->laneWidth() * m_amount * 0.5f + borderWidth;
        for (i = 0; i < m_line.amount(); i++) {
            int index = i;
            index *= 6;
            float *const point = &points[6 * i];
            m_line.getVertex(i, reinterpret_cast<CG3dVertex *>(point));
            m_line.getVertex(i, reinterpret_cast<CG3dVertex *>(point + 3));
            point[0] -= offset;
            point[3] += offset;
            points[index + 2] = style->tunnelHeight();
            points[index + 5] = style->tunnelHeight();
            texture[2 * i][0] = static_cast<float>(i) / m_line.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / m_line.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        glColor4f(tunnel.m_red, tunnel.m_green, tunnel.m_blue, tunnel.m_alpha);
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, m_line.amount() * 2);
    }
    if (m_amount) {
        CGLineStipple stipple(SolidLine, style->laneWidth() * m_amount + 2.0f * borderWidth);
        stipple.setColor(color);
        m_line.draw(0.0f, &stipple);
    }
    if (m_leftAmount) {
        CGLineStipple stipple(SolidLine, style->laneWidth() * m_leftAmount + 2.0f * borderWidth);
        stipple.setColor(color);
        leftLine.draw(0.0f, &stipple);
    }
    if (m_rightAmount) {
        CGLineStipple stipple(SolidLine, style->laneWidth() * m_rightAmount + 2.0f * borderWidth);
        stipple.setColor(color);
        rightLine.draw(0.0f, &stipple);
    }
    const float centerLength = center.m_length;
    const float leftLength = left.m_length;
    const float rightLength = right.length();
    left.m_length += style->stippleWidth();
    left.setColor(&style->stippleColor());
    right.m_length += style->stippleWidth();
    right.setColor(&style->stippleColor());
    center.m_length += style->stippleWidth();
    center.setColor(&style->stippleColor());
    if (m_amount)
        drawLanes(&m_line, &center, 0, 0, 0, 1);
    if (m_leftAmount)
        drawLanes(&leftLine, &left, 0, 0, 0, 1);
    if (m_rightAmount)
        drawLanes(&rightLine, &right, 0, 0, 0, 1);
    left.restart();
    right.restart();
    center.restart();
    float width = 2.0f * style->stippleWidth();
    left.m_length = left.m_length - width;
    left.setColor(color);
    width = 2.0f * style->stippleWidth();
    right.m_length = right.m_length - width;
    right.setColor(color);
    width = 2.0f * style->stippleWidth();
    center.m_length = center.m_length - width;
    center.setColor(color);
    if (m_leftAmount)
        drawLanes(&leftLine, &left, 0, 0, 0, 1);
    if (m_rightAmount)
        drawLanes(&rightLine, &right, 0, 0, 0, 1);
    if (m_amount)
        drawLanes(&m_line, &center, 0, 0, 0, 1);
    center.m_length = centerLength;
    left.m_length = leftLength;
    right.m_length = rightLength;
    unsigned short lanes = LaneAmount;
    if (m_leftAmount) {
        const unsigned short count = minimum(lanes, m_leftAmount - 1);
        drawLanes(&leftLine, &left, m_lanes, count, 0, 0);
    }
    if (m_rightAmount && m_leftAmount < lanes) {
        const unsigned short count = minimum(lanes - m_leftAmount, m_rightAmount - 1);
        drawLanes(&rightLine, &right, &m_lanes[m_leftAmount], count, 0, 0);
    }
    const unsigned short count = minimum(lanes, m_amount - 1);
    drawLanes(&m_line, &center, m_lanes, count, 0, 0);
    if (options) {
        if (style->tunnelTexture()) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, style->tunnelTexture());
            glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        }
        glColor4f(shade.m_red, shade.m_green, shade.m_blue, shade.m_alpha);
        offset = style->laneWidth() * m_leftAmount * 0.5f + borderWidth;
        for (i = leftLine.amount() - 1; i >= 0; i--) {
            leftLine.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i]));
            leftLine.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i + 3]));
            points[6 * i] -= offset;
            points[6 * i + 3] -= offset;
            points[6 * i + 2] = style->tunnelHeight();
            texture[2 * i][0] = static_cast<float>(i) / leftLine.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / leftLine.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 10);
        i = rightLine.amount() - 1;
        offset = style->laneWidth() * m_rightAmount * 0.5f + borderWidth;
        for (; i >= 0; i--) {
            rightLine.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i]));
            rightLine.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i + 3]));
            points[6 * i] += offset;
            points[6 * i + 3] += offset;
            points[6 * i + 2] = style->tunnelHeight();
            points[6 * i + 5] = 0.0f;
            texture[2 * i][0] = static_cast<float>(i) / rightLine.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / rightLine.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 10);
        offset = style->laneWidth() * m_amount * 0.5f + borderWidth;
        for (i = 0; i < m_line.amount(); i++) {
            m_line.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i]));
            m_line.getVertex(i, reinterpret_cast<CG3dVertex *>(&points[6 * i + 3]));
            points[6 * i] += offset;
            points[6 * i + 3] += offset;
            points[6 * i + 2] = style->tunnelHeight();
            points[6 * i + 5] = 0.0f;
            texture[2 * i][0] = static_cast<float>(i) / m_line.amount();
            texture[2 * i][1] = 0.0f;
            texture[2 * i + 1][0] = static_cast<float>(i) / m_line.amount();
            texture[2 * i + 1][1] = 1.0f;
        }
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, m_line.amount() * 2);
        for (i = 0; i < m_line.amount(); i++) {
            points[6 * i] -= 2.0f * offset;
            points[6 * i + 3] -= 2.0f * offset;
        }
        glVertexPointer(3, GL_FLOAT, 0, points);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, m_line.amount() * 2);
    }
}
