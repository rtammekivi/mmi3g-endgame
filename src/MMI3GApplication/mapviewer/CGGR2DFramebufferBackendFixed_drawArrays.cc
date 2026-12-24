/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN15CGGRPointBufferI9CGGRPointE7reserveEi=0x0932d310 __fpscr_values=0x09a61230 */
extern const char backendFile[] __asm__("s_09a0f390");
#define POINTBUFFER_FILE backendFile
#include "CGGR2DFramebufferBackend.h"

extern template int CGGRPointBuffer<CGGRPoint>::reserve(int capacity);

enum { GL_LINE_LOOP = 2, GL_LINE_STRIP, GL_TRIANGLES, GL_TRIANGLE_STRIP, GL_TRIANGLE_FAN };

static inline void read(CGGRPoint &point, const float *vertex)
{
    reinterpret_cast<CGGRPointF &>(point).set(vertex[0], vertex[1]);
}

static inline void read(CGGRPoint &point, const int *vertex)
{
    point.set(vertex[0], vertex[1]);
}

static inline void read(CGGRPoint &point, const short *vertex)
{
    point.set(vertex[0] << 16, vertex[1] << 16);
}

void CGGR2DFramebufferBackendFixed::drawArrays(int mode, int first, int count)
{
    if (count > 1 && m_points.ensure(count)) {
        count--;
        switch (m_vertices.m_type) {
        case GL_FLOAT:
            switch (mode) {
            case GL_LINE_STRIP: {
                CGGRPoint *from = m_points.begin();
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first;
                read(*from, vertices);
                projectFloat(m_points[0]);
                CGGRPoint *to = m_points.begin() + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    projectFloat(*to);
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
                projectFloat(m_points[0]);
                projectFloat(m_points[1]);
                CGGRPoint *corner = m_points.begin();
                CGGRPoint *next = corner + 2;
                do {
                    vertices += m_vertices.m_stride;
                    read(*next, vertices);
                    projectFloat(*next);
                    m_raster.fillTriangle(corner[0], corner[1], *next++, m_clip);
                    corner++;
                } while (--count);
                break;
            }
            case GL_TRIANGLES: {
                count++;
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first;
                do {
                    CGGRPoint *corner = m_points.begin();
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    projectFloat(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    projectFloat(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    projectFloat(*corner++);
                    m_raster.fillTriangle(m_points[0], m_points[1], m_points[2], m_clip);
                    count -= 3;
                } while (count);
                break;
            }
            case GL_LINE_LOOP: {
                CGGRPoint *from = m_points.begin();
                const float *vertices = static_cast<const float *>(m_vertices.m_data) + first * m_vertices.m_stride;
                read(*from, vertices);
                projectFloat(m_points[0]);
                CGGRPoint *to = m_points.begin() + 1;
                do {
                    vertices += m_vertices.m_stride;
                    read(*to, vertices);
                    projectFloat(*to);
                    drawSegment(*from++, *to++);
                } while (--count);
                drawSegment(*from, m_points[0]);
                break;
            }
            }
            break;
        case GL_FIXED:
            switch (mode) {
            case GL_LINE_STRIP: {
                CGGRPoint *from = m_points.begin();
                const int *vertices = static_cast<const int *>(m_vertices.m_data) + first;
                read(*from, vertices);
                project(m_points[0]);
                CGGRPoint *to = m_points.begin() + 1;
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
                const int *vertices = static_cast<const int *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                project(m_points[0]);
                project(m_points[1]);
                CGGRPoint *corner = m_points.begin();
                CGGRPoint *next = corner + 2;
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
                const int *vertices = static_cast<const int *>(m_vertices.m_data) + first;
                do {
                    CGGRPoint *corner = m_points.begin();
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    m_raster.fillTriangle(m_points[0], m_points[1], m_points[2], m_clip);
                    count -= 3;
                } while (count);
                break;
            }
            case GL_LINE_LOOP: {
                CGGRPoint *from = m_points.begin();
                const int *vertices = static_cast<const int *>(m_vertices.m_data) + first * m_vertices.m_stride;
                read(*from, vertices);
                project(m_points[0]);
                CGGRPoint *to = m_points.begin() + 1;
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
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                project(m_points[0]);
                CGGRPoint *from = m_points.begin();
                CGGRPoint *to = from + 1;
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
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                project(m_points[0]);
                project(m_points[1]);
                CGGRPoint *corner = m_points.begin();
                CGGRPoint *next = corner + 2;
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
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first;
                read(m_points[0], vertices);
                vertices += m_vertices.m_stride;
                read(m_points[1], vertices);
                project(m_points[0]);
                project(m_points[1]);
                CGGRPoint *corner = m_points.begin() + 1;
                CGGRPoint *next = m_points.begin() + 2;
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
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first;
                do {
                    CGGRPoint *corner = m_points.begin();
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    read(*corner, vertices);
                    vertices += m_vertices.m_stride;
                    project(*corner++);
                    m_raster.fillTriangle(m_points[0], m_points[1], m_points[2], m_clip);
                    count -= 3;
                } while (count);
                break;
            }
            case GL_LINE_LOOP: {
                CGGRPoint *from = m_points.begin();
                const short *vertices = static_cast<const short *>(m_vertices.m_data) + first * m_vertices.m_stride;
                read(*from, vertices);
                project(m_points[0]);
                CGGRPoint *to = m_points.begin() + 1;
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
        }
    }
}
