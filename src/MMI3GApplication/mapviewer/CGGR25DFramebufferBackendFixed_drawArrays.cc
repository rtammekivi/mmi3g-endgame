/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN15CGGRPointBufferI21CGGRPerspectiveVertexE7reserveEi=0x0932b1d0 __fpscr_values=0x09a61230 */
extern const char backendFile[] __asm__("s_09a0f170");
#define POINTBUFFER_FILE backendFile
#include "CGGR25DFramebufferBackendFixed.h"

int absolute(int value) __asm__("FUN_0804cdac");

enum { GL_LINE_LOOP = 2, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN };

extern template int CGGRPointBuffer<CGGRPerspectiveVertex>::reserve(int capacity);

static inline void read(CGGRPerspectiveVertex &point, const float *vertex)
{
    point.setGround(CGGRFixedTransform::toFixed(vertex[0]), CGGRFixedTransform::toFixed(vertex[1]));
}

static inline void read(CGGRPerspectiveVertex &point, const int *vertex)
{
    point.setGround(vertex[0], vertex[1]);
}

static inline void read(CGGRPerspectiveVertex &point, const short *vertex)
{
    point.setGround(vertex[0] << 16, vertex[1] << 16);
}

void CGGR25DFramebufferBackendFixed::drawArrays(int mode, int first, int count)
{
    if (m_projectionMatrix.m_isChanged || m_isTableOutdated) {
        if (updateInverse() || m_isTableOutdated)
            updateTable();
        m_projectionMatrix.m_isChanged = 0;
        m_isTableOutdated = 0;
    }
    if (m_modelView.m_isChanged) {
        updateTransform();
        m_modelView.m_isChanged = 0;
    }
    if (count > 1 && m_points.ensure(count)) {
        count--;
        switch (m_vertices.m_type) {
        case GL_FIXED:
            switch (mode) {
            case GL_LINE_STRIP: {
                const int *vertices = static_cast<const int *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                unsigned used = 1;
                transformPoint(m_points[0]);
                do {
                    vertices += m_vertices.m_stride;
                    read(m_points[used], vertices);
                    transformPoint(m_points[used]);
                    if (absolute(m_points[used - 1].m_ground.m_x - m_points[used].m_ground.m_x) > m_depth
                        || absolute(m_points[used - 1].m_ground.m_y - m_points[used].m_ground.m_y) > m_depth)
                        used++;
                    else if (count == 1)
                        used++;
                } while (--count);
                if (used > 1) {
                    used--;
                    CGGRPerspectiveVertex *from = m_points.begin();
                    CGGRPerspectiveVertex *to = from + 1;
                    do
                        drawLine(*from++, *to++);
                    while (--used);
                }
                break;
            }
            case GL_TRIANGLE_STRIP: {
                count--;
                const int *vertices = static_cast<const int *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                transformPoint(m_points[0]);
                transformPoint(m_points[1]);
                CGGRPerspectiveVertex *corner = m_points.begin();
                CGGRPerspectiveVertex *next = corner + 2;
                do {
                    vertices += m_vertices.m_stride;
                    read(*next, vertices);
                    fillTriangle(corner[0], corner[1], *next++);
                    corner++;
                } while (--count);
                break;
            }
            case GL_TRIANGLES: {
                count++;
                const int *vertices = static_cast<const int *>(m_vertices.m_data) + first;
                do {
                    CGGRPerspectiveVertex *corner = m_points.begin();
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    transformPoint(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    transformPoint(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    fillTriangle(m_points[0], m_points[1], m_points[2]);
                    count -= 3;
                } while (count);
                break;
            }
            case GL_LINE_LOOP: {
                CGGRPerspectiveVertex *from = m_points.begin();
                const int *vertices = static_cast<const int *>(m_vertices.m_data) + first * m_vertices.m_stride;
                CGGRPerspectiveVertex start(CGGRPerspectiveVertex::Uninitialized);
                read(start, vertices);
                CGGRPerspectiveVertex end(CGGRPerspectiveVertex::Uninitialized);
                read(end, vertices + m_vertices.m_stride * count);
                read(*from, vertices);
                transformPoint(m_points[0]);
                CGGRPerspectiveVertex *to = m_points.begin() + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    transformPoint(*to);
                    drawLine(*from++, *to++);
                } while (--count);
                transformPoint(start);
                transformPoint(end);
                drawLine(start, end);
                break;
            }
            }
            break;
        case GL_FLOAT:
            switch (mode) {
            case GL_LINE_STRIP: {
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                unsigned used = 1;
                transformPoint(m_points[0]);
                do {
                    vertices += m_vertices.m_stride;
                    read(m_points[used], vertices);
                    transformPoint(m_points[used]);
                    if (absolute(m_points[used - 1].m_ground.m_x - m_points[used].m_ground.m_x) > m_depth
                        || absolute(m_points[used - 1].m_ground.m_y - m_points[used].m_ground.m_y) > m_depth)
                        used++;
                    else if (count == 1)
                        used++;
                } while (--count);
                if (used > 1) {
                    used--;
                    CGGRPerspectiveVertex *from = m_points.begin();
                    CGGRPerspectiveVertex *to = from + 1;
                    do
                        drawLine(*from++, *to++);
                    while (--used);
                }
                break;
            }
            case GL_TRIANGLE_STRIP: {
                count--;
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                transformPoint(m_points[0]);
                transformPoint(m_points[1]);
                CGGRPerspectiveVertex *corner = m_points.begin();
                CGGRPerspectiveVertex *next = corner + 2;
                do {
                    vertices += m_vertices.m_stride;
                    read(*next, vertices);
                    fillTriangle(corner[0], corner[1], *next++);
                    corner++;
                } while (--count);
                break;
            }
            case GL_TRIANGLES: {
                count++;
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first;
                do {
                    CGGRPerspectiveVertex *corner = m_points.begin();
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    transformPoint(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    transformPoint(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    fillTriangle(m_points[0], m_points[1], m_points[2]);
                    count -= 3;
                } while (count);
                break;
            }
            case GL_LINE_LOOP: {
                CGGRPerspectiveVertex *from = m_points.begin();
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first * m_vertices.m_stride;
                CGGRPerspectiveVertex start(CGGRPerspectiveVertex::Uninitialized);
                read(start, vertices);
                CGGRPerspectiveVertex end(CGGRPerspectiveVertex::Uninitialized);
                read(end, vertices + m_vertices.m_stride * count);
                read(*from, vertices);
                transformPoint(m_points[0]);
                CGGRPerspectiveVertex *to = m_points.begin() + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    transformPoint(*to);
                    drawLine(*from++, *to++);
                } while (--count);
                transformPoint(start);
                transformPoint(end);
                drawLine(start, end);
                break;
            }
            }
            break;
        case GL_SHORT:
            switch (mode) {
            case GL_LINE_STRIP: {
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                transformPoint(m_points[0]);
                CGGRPerspectiveVertex *from = m_points.begin();
                CGGRPerspectiveVertex *to = from + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    transformPoint(*to);
                    drawLine(*from++, *to++);
                } while (--count);
                break;
            }
            case GL_TRIANGLE_STRIP: {
                count--;
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                transformPoint(m_points[0]);
                transformPoint(m_points[1]);
                CGGRPerspectiveVertex *corner = m_points.begin();
                CGGRPerspectiveVertex *next = corner + 2;
                do {
                    vertices += m_vertices.m_stride;
                    read(*next, vertices);
                    fillTriangle(corner[0], corner[1], *next++);
                    corner++;
                } while (--count);
                break;
            }
            case GL_TRIANGLE_FAN: {
                count--;
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                transformPoint(m_points[0]);
                transformPoint(m_points[1]);
                CGGRPerspectiveVertex *corner = m_points.begin() + 1;
                CGGRPerspectiveVertex *next = m_points.begin() + 2;
                do {
                    vertices += m_vertices.m_stride;
                    read(*next, vertices);
                    fillTriangle(m_points[0], *corner++, *next++);
                } while (--count);
                break;
            }
            case GL_TRIANGLES: {
                count++;
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first;
                do {
                    CGGRPerspectiveVertex *corner = m_points.begin();
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    transformPoint(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    transformPoint(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    fillTriangle(m_points[0], m_points[1], m_points[2]);
                    count -= 3;
                } while (count);
                break;
            }
            }
            break;
        }
    }
}
