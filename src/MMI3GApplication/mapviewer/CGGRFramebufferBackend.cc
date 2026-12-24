/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN15CGGRFramebufferC2Eii=0x09332770 _ZTV22CGGRFramebufferBackend=0x09a0f3b4 _ZN10CGGRRasterC1Ev=0x0933e36c _ZN12CGGRClipRectC1Ev=0x09328cf8 _ZN16CGGRBackendFlagsC1Ej=0x093327dc _ZN22CGGRFramebufferBackendC2Ei=0x0933015c _ZN14CGLineIteratorC1EiiiiPK12CGGRClipRecti=0x093c3384 _ZN14CGLineIteratorD1Ev=0x093c315a __fpscr_values=0x09a61230 */
#include "CGGRFramebufferBackend.h"

CGGRFramebufferBackend::CGGRFramebufferBackend(int features) : CGGRFramebuffer(features, 0), m_84(0), m_flags(0)
{
}

void CGGRFramebufferBackend::setLineWidth(float width)
{
    m_raster.setLineWidth((int)width);
}

void CGGRFramebufferBackend::vertexPointer(int size, int type, int stride, const void *data)
{
    m_vertices.m_size = size;
    m_vertices.m_type = type;
    m_vertices.m_stride = stride ? type == GL_SHORT ? stride >> 1 : stride >> 2 : 2;
    m_vertices.m_data = data;
}

void CGGRFramebufferBackend::lineStipple(unsigned pattern, const CGColor &first, const CGColor &second)
{
    m_raster.setStipple(pattern, first, second);
}

static inline int fixedToInt(int value)
{
    return (short)((value + 0x7fff) >> 16);
}

void CGGRFramebufferBackend::drawLine(const CGGRPoint &from, const CGGRPoint &to)
{
    CGLineIterator line(fixedToInt(from.m_x), fixedToInt(from.m_y), fixedToInt(to.m_x), fixedToInt(to.m_y), &m_clip, 0);
    if (!line.isVisible())
        return;
    do
        m_raster.plot(line.m_position.m_x, line.m_position.m_y);
    while (line.next());
}

void CGGRFramebufferBackend::drawStippledLine(const CGGRPoint &from, const CGGRPoint &to)
{
    CGLineIterator line(fixedToInt(from.m_x), fixedToInt(from.m_y), fixedToInt(to.m_x), fixedToInt(to.m_y), &m_clip, 0);
    if (!line.isVisible())
        return;
    do
        m_raster.plotStippled(line.m_position.m_x, line.m_position.m_y);
    while (line.next());
}

void CGGRFramebufferBackend::drawLine(const CGGRPointF &from, const CGGRPointF &to)
{
    CGLineIterator line((int)(from.m_x + 0.5f), (int)(from.m_y + 0.5f), (int)(to.m_x + 0.5f), (int)(to.m_y + 0.5f), &m_clip, 0);
    if (!line.isVisible())
        return;
    do
        m_raster.plot(line.m_position.m_x, line.m_position.m_y);
    while (line.next());
}

void CGGRFramebufferBackend::drawStippledLine(const CGGRPointF &from, const CGGRPointF &to)
{
    CGLineIterator line((int)(from.m_x + 0.5f), (int)(from.m_y + 0.5f), (int)(to.m_x + 0.5f), (int)(to.m_y + 0.5f), &m_clip, 0);
    if (!line.isVisible())
        return;
    do
        m_raster.plotStippled(line.m_position.m_x, line.m_position.m_y);
    while (line.next());
}
