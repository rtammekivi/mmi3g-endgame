/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc __sdivsi3_i4=0x08048e3c */
#include "CGLineStipple.h"

float squareRoot(float value) __asm__("FUN_08049788");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void glVertexPointer(int size, unsigned type, int stride, const void *pointer) __asm__("FUN_0804b5b8");
void glDrawArrays(unsigned mode, int first, int amount) __asm__("FUN_08049e50");
void glDisable(unsigned capability) __asm__("FUN_08049ff4");
void glBlendFunc(unsigned source, unsigned destination) __asm__("FUN_0804d084");
void glHint(unsigned target, unsigned mode) __asm__("FUN_08048e90");
void glColor4f(float red, float green, float blue, float alpha) __asm__("FUN_0804cf18");

enum {
    GL_LINE_LOOP = 2,
    GL_LINE_STRIP = 3,
    GL_TRIANGLE_FAN = 6,
    GL_SRC_ALPHA = 0x302,
    GL_ONE_MINUS_SRC_ALPHA = 0x303,
    GL_LINE_SMOOTH_HINT = 0xc52,
    GL_TEXTURE_2D = 0xde1,
    GL_NICEST = 0x1102,
    GL_FLOAT = 0x1406
};

extern const char s_file[] __asm__("s_093e1c08");

void offsetLine(const CG3dVertex *vertices, unsigned short amount, CG3dVertex *result, float offset,
                const CG3dPolyline *line) __asm__("FUN_080c4d80");

void offsetLine(const CG3dVertex *vertices, unsigned short amount, CG3dVertex *result, float offset,
                const CG3dPolyline *line)
{
    if ((vertices != 0 && result != 0) != 0) {
        for (unsigned short i = 0; i < amount; i++) {
            float x = vertices[i + 1].m_coordinates[0] - vertices[i].m_coordinates[0];
            float y = vertices[i + 1].m_coordinates[1] - vertices[i].m_coordinates[1];
            if ((line != 0 && i == 0) != 0) {
                x = line->direction(0);
                y = line->direction(1);
            }
            if (i == amount - 1) {
                if (line) {
                    x = line->direction(3);
                    y = line->direction(4);
                } else {
                    x = vertices[i].m_coordinates[0] - vertices[i - 1].m_coordinates[0];
                    y = vertices[i].m_coordinates[1] - vertices[i - 1].m_coordinates[1];
                }
            } else if (i > 0) {
                x += vertices[i].m_coordinates[0] - vertices[i - 1].m_coordinates[0];
                y += vertices[i].m_coordinates[1] - vertices[i - 1].m_coordinates[1];
            }
            const float length = squareRoot(x * x + y * y);
            if (length != 0.0f) {
                x /= length;
                y /= length;
                result[i].m_coordinates[0] = vertices[i].m_coordinates[0] - y * offset;
                result[i].m_coordinates[1] = vertices[i].m_coordinates[1] + x * offset;
                result[i].m_coordinates[2] = vertices[i].m_coordinates[2];
            } else {
                result[i].m_coordinates[0] = result[i - 1].m_coordinates[0];
                result[i].m_coordinates[1] = result[i - 1].m_coordinates[1];
                result[i].m_coordinates[2] = result[i - 1].m_coordinates[2];
            }
        }
    }
}

void CG3dPolyline::setCurves(const CG3dVertex *points, unsigned short amount)
{
    int curves = amount - 3;
    if (curves & 1)
        hbAssertFailed(288, s_file);
    if (points && m_vertices) {
        m_directions[0] = points[1].m_coordinates[0] - points[0].m_coordinates[0];
        m_directions[1] = points[1].m_coordinates[1] - points[0].m_coordinates[1];
        m_directions[2] = points[1].m_coordinates[2] - points[0].m_coordinates[2];
        float length = squareRoot(m_directions[0] * m_directions[0] + m_directions[1] * m_directions[1]);
        if (length != 0.0f) {
            m_directions[0] /= length;
            m_directions[1] /= length;
            m_directions[2] /= length;
        }
        m_directions[3] = points[amount - 1].m_coordinates[0] - points[amount - 2].m_coordinates[0];
        m_directions[4] = points[amount - 1].m_coordinates[1] - points[amount - 2].m_coordinates[1];
        m_directions[5] = points[amount - 1].m_coordinates[2] - points[amount - 2].m_coordinates[2];
        length = squareRoot(m_directions[3] * m_directions[3] + m_directions[4] * m_directions[4]);
        if (length != 0.0f) {
            m_directions[3] /= length;
            m_directions[4] /= length;
            m_directions[5] /= length;
        }
        const unsigned short curveAmount = curves / 2 + 1;
        unsigned short i = 0;
        unsigned short first = 0;
        unsigned short last = (m_amount - 1) / curveAmount;
        while (i < curveAmount) {
            setCurve(points, first, last - first + 1);
            i++;
            first = last;
            if (i == curveAmount - 1)
                last = m_amount - 1;
            else
                last = (i + 1) * m_amount / curveAmount;
            points += 2;
        }
    }
}

void drawStippledSegment(const CG3dVertex *vertices, CGLineStipple *stipple)
{
    if (!vertices)
        return;
    float x = vertices[1].m_coordinates[0] - vertices[0].m_coordinates[0];
    float y = vertices[1].m_coordinates[1] - vertices[0].m_coordinates[1];
    float z = vertices[1].m_coordinates[2] - vertices[0].m_coordinates[2];
    float length = squareRoot(x * x + y * y);
    x /= length;
    y /= length;
    z /= length;
    CG3dVertex point = {{0.0f}};
    point = vertices[0];
    float width = stipple->m_length * 0.5f;
    while (length > 0.0f) {
        const float run = stipple->m_run;
        if (length <= run) {
            if (stipple->isSet()) {
                float quad[4][3] = {{0.0f}};
                quad[0][0] = point.m_coordinates[0] - y * width;
                quad[0][1] = point.m_coordinates[1] + x * width;
                quad[0][2] = point.m_coordinates[2];
                quad[1][0] = vertices[1].m_coordinates[0] - y * width;
                quad[1][1] = vertices[1].m_coordinates[1] + x * width;
                quad[1][2] = vertices[1].m_coordinates[2];
                quad[2][0] = vertices[1].m_coordinates[0] + y * width;
                quad[2][1] = vertices[1].m_coordinates[1] - x * width;
                quad[2][2] = vertices[1].m_coordinates[2];
                quad[3][0] = point.m_coordinates[0] + y * width;
                quad[3][1] = point.m_coordinates[1] - x * width;
                quad[3][2] = point.m_coordinates[2];
                glVertexPointer(3, GL_FLOAT, 0, quad);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                glVertexPointer(3, GL_FLOAT, 0, quad);
                glDrawArrays(GL_LINE_LOOP, 0, 4);
            }
            stipple->advance(length);
            length = 0.0f;
        } else {
            if (stipple->isSet()) {
                const float nextX = point.m_coordinates[0] + x * run;
                const float nextY = point.m_coordinates[1] + y * run;
                const float nextZ = point.m_coordinates[2] + z * run;
                float quad[4][3] = {{0.0f}};
                quad[0][0] = point.m_coordinates[0] - y * width;
                quad[0][1] = point.m_coordinates[1] + x * width;
                quad[0][2] = point.m_coordinates[2];
                quad[1][0] = nextX - y * width;
                quad[1][1] = nextY + x * width;
                quad[1][2] = nextZ;
                quad[2][0] = nextX + y * width;
                quad[2][1] = nextY - x * width;
                quad[2][2] = nextZ;
                quad[3][0] = point.m_coordinates[0] + y * width;
                quad[3][1] = point.m_coordinates[1] - x * width;
                quad[3][2] = point.m_coordinates[2];
                glVertexPointer(3, GL_FLOAT, 0, quad);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                glVertexPointer(3, GL_FLOAT, 0, quad);
                glDrawArrays(GL_LINE_LOOP, 0, 4);
                point.m_coordinates[0] = nextX;
                point.m_coordinates[1] = nextY;
                point.m_coordinates[2] = nextZ;
            } else {
                point.m_coordinates[0] += x * run;
                point.m_coordinates[1] += y * run;
                point.m_coordinates[2] += z * run;
            }
            stipple->advance(run);
            length -= run;
        }
    }
}

void drawPolyline(const CG3dVertex *vertices, unsigned short amount, const CGLineColor *color, CGLineStipple *const stipple,
                  float width, float offset, const CG3dPolyline *line)
{
    if ((color != 0 && vertices != 0) == 0)
        return;
    if (amount > 100)
        return;
    {
        glDisable(GL_TEXTURE_2D);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
        glColor4f(color->m_red, color->m_green, color->m_blue, color->m_alpha);
        CG3dVertex left[100];
        if (width != 0.0f) {
            if (stipple->m_pattern == 0xffffffff) {
                CG3dVertex right[100];
                const float half = width * 0.5f;
                offsetLine(vertices, amount, left, offset - half, line);
                offsetLine(vertices, amount, right, offset + half, line);
                if (stipple->m_isStarted) {
                    CG3dVertex quad[4] = {{{0.0f}}};
                    quad[0] = stipple->m_rightEnd;
                    quad[1] = right[0];
                    quad[2] = left[0];
                    quad[3] = stipple->m_right;
                    glVertexPointer(3, GL_FLOAT, 0, quad);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                }
                for (unsigned short i = 0; i < amount - 1; i++) {
                    CG3dVertex quad[4] = {{{0.0f}}};
                    const int index = i;
                    quad[0] = right[index];
                    quad[1] = right[index + 1];
                    quad[2] = left[index + 1];
                    quad[3] = left[index];
                    glVertexPointer(3, GL_FLOAT, 0, quad);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                }
                stipple->m_isStarted = 1;
                stipple->m_left = left[0];
                stipple->m_leftEnd = right[0];
                stipple->m_rightEnd = right[amount - 1];
                stipple->m_right = left[amount - 1];
                glVertexPointer(3, GL_FLOAT, 0, left);
                glDrawArrays(GL_LINE_STRIP, 0, amount);
                glVertexPointer(3, GL_FLOAT, 0, right);
                glDrawArrays(GL_LINE_STRIP, 0, amount);
            } else {
                const CG3dVertex *points = vertices;
                if (offset != 0.0f) {
                    offsetLine(vertices, amount, left, offset, line);
                    points = left;
                }
                for (unsigned short i = 0; i < amount - 1; i++)
                    drawStippledSegment(&points[i], stipple);
                stipple->m_isStarted = 0;
            }
        } else {
            offsetLine(vertices, amount, left, offset, line);
            glColor4f(color->m_red, color->m_green, color->m_blue, 1.0f);
            glVertexPointer(3, GL_FLOAT, 0, left);
            glDrawArrays(GL_LINE_STRIP, 0, amount);
            stipple->m_isStarted = 0;
        }
    }
}
