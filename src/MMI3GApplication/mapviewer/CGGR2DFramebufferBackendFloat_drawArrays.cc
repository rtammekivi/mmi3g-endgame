/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN15CGGRPointBufferI10CGGRPointFE7reserveEi=0x0932d310 __fpscr_values=0x09a61230 */
extern const char backendFile[] __asm__("s_09a0f294");
#define POINTBUFFER_FILE backendFile
#include "CGGR2DFramebufferBackend.h"

extern template int CGGRPointBuffer<CGGRPointF>::reserve(int capacity);

enum { GL_LINE_LOOP = 2, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN };

template <class T> static inline void read(CGGRPointF &point, const T *vertex)
{
    point.set(vertex[0], vertex[1]);
}

void CGGR2DFramebufferBackendFloat::drawArrays(int mode, int first, int count)
{
    if (count > 1 && m_points.ensure(count)) {
        count--;
        switch (m_vertices.m_type) {
        case GL_FLOAT:
            switch (mode) {
            case GL_LINE_STRIP: {
                CGGRPointF *from = m_points.begin();
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first;
                read(*from, vertices);
                project(m_points[0]);
                CGGRPointF *to = m_points.begin() + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    project(*to);
                    drawSegment(*from++, *to++);
                } while (--count);
                break;
            }
            case GL_TRIANGLE_STRIP: {
                count--;
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                project(m_points[0]);
                project(m_points[1]);
                CGGRPointF *corner = m_points.begin();
                CGGRPointF *next = corner + 2;
                do {
                    vertices += m_vertices.m_stride;
                    read(*next, vertices);
                    project(*next);
                    m_raster.fillTriangle(corner[0], corner[1], *next++, m_clip);
                    corner++;
                } while (--count);
                break;
            }
            case GL_TRIANGLES: {
                count++;
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first;
                do {
                    CGGRPointF *corner = m_points.begin();
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner);
                    m_raster.fillTriangle(m_points[0], m_points[1], m_points[2], m_clip);
                    count -= 3;
                } while (count);
                break;
            }
            case GL_LINE_LOOP: {
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first * m_vertices.m_stride;
                CGGRPointF *from = m_points.begin();
                read(*from, vertices);
                project(m_points[0]);
                CGGRPointF *to = m_points.begin() + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    project(*to);
                    drawSegment(*from++, *to++);
                } while (--count);
                drawSegment(*from, m_points[0]);
                break;
            }
            }
            break;
        case GL_SHORT:
            switch (mode) {
            case GL_LINE_STRIP: {
                const unsigned short *vertices = static_cast<const unsigned short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                project(m_points[0]);
                CGGRPointF *from = m_points.begin();
                CGGRPointF *to = from + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    project(*to);
                    drawSegment(*from++, *to++);
                } while (--count);
                break;
            }
            case GL_TRIANGLE_STRIP: {
                count--;
                const unsigned short *vertices = static_cast<const unsigned short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                project(m_points[0]);
                project(m_points[1]);
                CGGRPointF *corner = m_points.begin();
                CGGRPointF *next = corner + 2;
                do {
                    vertices += m_vertices.m_stride;
                    read(*next, vertices);
                    project(*next);
                    m_raster.fillTriangle(corner[0], corner[1], *next++, m_clip);
                    corner++;
                } while (--count);
                break;
            }
            case GL_TRIANGLE_FAN: {
                count--;
                const unsigned short *vertices = static_cast<const unsigned short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                project(m_points[0]);
                project(m_points[1]);
                CGGRPointF *corner = m_points.begin() + 1;
                CGGRPointF *next = m_points.begin() + 2;
                do {
                    vertices += m_vertices.m_stride;
                    read(*next, vertices);
                    project(*next);
                    m_raster.fillTriangle(m_points[0], *corner++, *next++, m_clip);
                } while (--count);
                break;
            }
            case GL_TRIANGLES: {
                count++;
                const unsigned short *vertices = static_cast<const unsigned short *>(m_vertices.m_data) + first;
                do {
                    CGGRPointF *corner = m_points.begin();
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner);
                    m_raster.fillTriangle(m_points[0], m_points[1], m_points[2], m_clip);
                    count -= 3;
                } while (count);
                break;
            }
            case GL_LINE_LOOP: {
                const unsigned short *vertices = static_cast<const unsigned short *>(m_vertices.m_data) + first * m_vertices.m_stride;
                CGGRPointF *from = m_points.begin();
                read(*from, vertices);
                project(m_points[0]);
                CGGRPointF *to = m_points.begin() + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    project(*to);
                    drawSegment(*from++, *to++);
                } while (--count);
                drawSegment(*from, m_points[0]);
                break;
            }
            }
            break;
        default:
            hbAssertFail(302, backendFile);
        }
    }
}

void CGGR2DFramebufferBackendFloat::drawElements(int mode, int count, int type, const void *indices)
{
    if (type != GL_UNSIGNED_SHORT) {
        hbAssertFail(310, backendFile);
        return;
    }
    if (count > 1 && m_points.ensure(count)) {
        count--;
        switch (m_vertices.m_type) {
        case GL_SHORT:
            switch (mode) {
            case GL_LINE_STRIP: {
                const unsigned short *index = static_cast<const unsigned short *>(indices);
                const unsigned short *vertices = static_cast<const unsigned short *>(m_vertices.m_data) + *index++ * m_vertices.m_stride;
                read(m_points[0], vertices);
                project(m_points[0]);
                CGGRPointF *from = m_points.begin();
                CGGRPointF *to = from + 1;
                do {
                    vertices = static_cast<const unsigned short *>(m_vertices.m_data) + *index++ * m_vertices.m_stride;
                    read(*to, vertices);
                    project(*to);
                    drawSegment(*from++, *to++);
                } while (--count);
                break;
            }
            }
            break;
        }
    }
}
