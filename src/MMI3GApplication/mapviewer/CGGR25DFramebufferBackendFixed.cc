/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN22CGGRFramebufferBackendC2Ei=0x0933015c _ZN22CGGRFramebufferBackendD2Ev=0x093301bc _ZdlPv=0x0807e414 _ZTV30CGGR25DFramebufferBackendFixed=0x09a0f0a8 _ZN30CGGR25DFramebufferBackendFixed13s_lineDrawersE=0x09a0f160 _ZN30CGGR25DFramebufferBackendFixed19s_defaultLineDrawerE=0x09a0f194 _ZN30CGGR25DFramebufferBackendFixedC1Ev=0x0932a318 _ZN30CGGR25DFramebufferBackendFixedD1Ev=0x0932a2b0 _ZN30CGGR25DFramebufferBackendFixedD0Ev=0x0932a240 _ZN9CGMatrix4C2Ev=0x093c6644 _ZN9CGMatrix4C1Ev=0x093c6644 _ZN9CGMatrix4C1ERKS_=0x093c63b0 _ZN19CGGRPerspectiveClipC1Ev=0x09328cf8 _ZN15CGMapProjectionC1ERK16CGProjectionSizef=0x09334efc _ZN15CGMapProjectionD1Ev=0x09334d18 __divdi3_i4=0x0804ab70 memcpy=0x08049910 _ZN7CGColorC1Ej=0x08cf939e __fpscr_values=0x09a61230 */
extern const char backendFile[] __asm__("s_09a0f170");
#define POINTBUFFER_FILE backendFile
#include "CGGR25DFramebufferBackendFixed.h"

void setFramebufferViewport(CGGRFramebufferBackend *backend, int x, int y, int width, int height) __asm__("FUN_0933037a");
void drawGradient(CGGRRaster *raster, int left, int y, int width, const void *gradient, int mode) __asm__("FUN_09329f18");

void CGGR25DFramebufferBackendFixed::classify(CGGRPerspectiveVertex &vertex) const
{
    if (vertex.m_ground.m_y > m_clipRange.m_far) {
        vertex.m_verticalCode = Far;
    } else if (vertex.m_ground.m_y < m_clipRange.m_near) {
        vertex.m_verticalCode = Near;
    } else {
        vertex.m_verticalCode = 0;
        vertex.m_point.set(vertex.m_ground.m_x, vertex.m_ground.m_y);
    }
}

void CGGR25DFramebufferBackendFixed::disable(int capability)
{
    if (capability == GL_LINE_STIPPLE) {
        m_flags.clear(16);
        selectLineDrawer();
    }
}

void CGGR25DFramebufferBackendFixed::clearOption(int option)
{
    if (supports(option))
        m_flags.clear(option);
}

void CGGR25DFramebufferBackendFixed::updateTransform()
{
    m_transform.set(m_modelView.m_matrix);
}

void CGGR25DFramebufferBackendFixed::enable(int capability)
{
    if (capability == GL_LINE_STIPPLE) {
        m_flags.set(16);
        selectLineDrawer();
    }
}

void CGGR25DFramebufferBackendFixed::setOption(int option)
{
    if (supports(option))
        m_flags.set(option);
}

int CGGR25DFramebufferBackendFixed::updateInverse()
{
    if (m_inverted == m_projectionMatrix.m_matrix)
        return 0;
    m_inverse = m_projectionMatrix.m_matrix.inverse();
    m_inverted = m_projectionMatrix.m_matrix;
    return 1;
}

void CGGR25DFramebufferBackendFixed::loadIdentity()
{
    m_current->m_matrix.setDiagonal(1.0f);
    m_current->m_isChanged = 1;
}

void CGGR25DFramebufferBackendFixed::loadMatrix(const CGMatrix3 &matrix)
{
    m_current->m_matrix.set(matrix);
    m_current->m_isChanged = 1;
}

void CGGR25DFramebufferBackendFixed::matrixMode(int mode)
{
    switch (mode) {
    case GL_MODELVIEW:
        m_current = &m_modelView;
        break;
    case GL_PROJECTION:
        m_current = &m_projectionMatrix;
        break;
    default:
        hbAssertFail(557, backendFile);
    }
}

void CGGR25DFramebufferBackendFixed::multMatrix(const CGMatrix3 &matrix)
{
    CGMatrix4 factor;
    factor.set(matrix);
    m_current->m_matrix.multiply(factor);
    m_current->m_isChanged = 1;
}

void CGGR25DFramebufferBackendFixed::multMatrix(const CGMatrix4 &matrix)
{
    m_current->m_matrix.multiply(matrix);
    m_current->m_isChanged = 1;
}

void CGGR25DFramebufferBackendFixed::multMatrix(const float *values)
{
    if (!values) {
        hbAssertFail(581, backendFile);
        return;
    }
    CGMatrix4 matrix(m_current->m_matrix);
    for (unsigned row = 0; row < 4; row++) {
        for (unsigned column = 0; column < 4; column++) {
            const float *factors = values + 4 * column;
            m_current->m_matrix.set(matrix.at(row, 0) * factors[0] + matrix.at(row, 1) * factors[1]
                + matrix.at(row, 2) * factors[2] + matrix.at(row, 3) * factors[3], row, column);
        }
    }
    m_current->m_isChanged = 1;
}

void CGGR25DFramebufferBackendFixed::scale(float x, float y, float z)
{
    m_current->m_matrix = m_current->m_matrix * CGScaleMatrix(x, y, z);
    m_current->m_isChanged = 1;
}

void CGGR25DFramebufferBackendFixed::translate(float x, float y, float z)
{
    m_current->m_matrix = m_current->m_matrix * CGTranslationMatrix::create(CGProjectionVector(x, y, z));
    m_current->m_isChanged = 1;
}

int CGGR25DFramebufferBackendFixed::clipHorizontally(CGGRPerspectiveVertex &from, CGGRPerspectiveVertex &to) const
{
    int slope = 0;
    int fromCode = from.m_horizontalCode;
    int toCode = to.m_horizontalCode;
    if (fromCode & toCode)
        return 0;
    CGGRPoint first;
    first.copy(from.m_point);
    CGGRPoint last;
    last.copy(to.m_point);
    CGGRPoint p;
    p.m_x = 0;
    p.m_y = 0;
    if (first.m_x != last.m_x)
        slope = fixedQuotient(last.m_y - first.m_y, last.m_x - first.m_x);
    while (fromCode || toCode) {
        if (fromCode & toCode)
            return 0;
        int code = toCode;
        if (fromCode)
            code = fromCode;
        if (code & Left) {
            p.m_x = m_clipRange.m_left;
            p.m_y = first.m_y + fixedProduct(p.m_x - first.m_x, slope);
        } else if (code & Right) {
            p.m_x = m_clipRange.m_right;
            p.m_y = first.m_y + fixedProduct(p.m_x - first.m_x, slope);
        }
        if (code == fromCode) {
            first.set(p.m_x, p.m_y);
            fromCode = horizontalCode(p.m_x);
        } else {
            last.set(p.m_x, p.m_y);
            toCode = horizontalCode(p.m_x);
        }
    }
    from.m_point.copy(first);
    to.m_point.copy(last);
    return 1;
}

int CGGR25DFramebufferBackendFixed::verticalCode(const CGGRPoint &point) const
{
    return point.m_y > m_clipRange.m_far ? Far : point.m_y < m_clipRange.m_near ? Near : 0;
}

int CGGR25DFramebufferBackendFixed::clipVertically(CGGRPerspectiveVertex &from, CGGRPerspectiveVertex &to) const
{
    int fromCode = from.m_verticalCode;
    int toCode = to.m_verticalCode;
    int slope = 0;
    if (fromCode & toCode)
        return 0;
    CGGRPoint p;
    p.m_x = 0;
    p.m_y = 0;
    CGGRPoint first;
    first.copy(from.m_ground);
    CGGRPoint last;
    last.copy(to.m_ground);
    int isSloped = first.m_x != last.m_x;
    if (isSloped) {
        slope = fixedQuotient(last.m_y - first.m_y, last.m_x - first.m_x);
        if (!slope)
            isSloped = 0;
    }
    while (fromCode || toCode) {
        if (fromCode & toCode)
            return 0;
        int code = toCode;
        if (fromCode)
            code = fromCode;
        if (code & Far) {
            p.m_y = m_clipRange.m_far;
            if (isSloped)
                p.m_x = fixedQuotient(p.m_y - first.m_y, slope) + first.m_x;
            else
                p.m_x = first.m_x;
        } else if (code & Near) {
            p.m_y = m_clipRange.m_near;
            if (isSloped)
                p.m_x = fixedQuotient(p.m_y - first.m_y, slope) + first.m_x;
            else
                p.m_x = first.m_x;
        }
        if (code == fromCode) {
            first.set(p.m_x, p.m_y);
            fromCode = verticalCode(first);
        } else {
            last.set(p.m_x, p.m_y);
            toCode = verticalCode(last);
        }
    }
    from.m_point.copy(first);
    to.m_point.copy(last);
    return 1;
}

void CGGR25DFramebufferBackendFixed::drawLine(CGGRPerspectiveVertex &from, CGGRPerspectiveVertex &to)
{
    if ((from.m_verticalCode | to.m_verticalCode) == 0) {
        from.m_point.copy(from.m_ground);
        to.m_point.copy(to.m_ground);
        project(from);
        project(to);
        if (from.m_horizontalCode == 0 && to.m_horizontalCode == 0)
            drawVisibleLine(from.m_point, to.m_point);
        else if (clipHorizontally(from, to))
            drawVisibleLine(from.m_point, to.m_point);
    } else if (clipVertically(from, to)) {
        project(from);
        project(to);
        if (clipHorizontally(from, to))
            drawVisibleLine(from.m_point, to.m_point);
    }
}

int CGGR25DFramebufferBackendFixed::isInside(const CGGRPerspectiveVertex &vertex, unsigned plane) const
{
    switch (plane) {
    case Left:
        return !(vertex.m_horizontalCode & Left);
    case Far:
        return !(vertex.m_verticalCode & Far);
    case Right:
        return !(vertex.m_horizontalCode & Right);
    case Near:
        return !(vertex.m_verticalCode & Near);
    default:
        return 0;
    }
}

int CGGR25DFramebufferBackendFixed::intersect(const CGGRPerspectiveVertex &from, const CGGRPerspectiveVertex &to, unsigned plane, CGGRPerspectiveVertex &result) const
{
    if (isInside(from, plane) == isInside(to, plane))
        return 0;
    switch (plane) {
    case Left:
        result.m_point.m_x = m_clipRange.m_left;
        break;
    case Far:
        result.m_point.m_y = m_clipRange.m_far;
        break;
    case Right:
        result.m_point.m_x = m_clipRange.m_right;
        break;
    case Near:
        result.m_point.m_y = m_clipRange.m_near;
        break;
    }
    int slope = 0;
    int isSloped = from.m_point.m_x != to.m_point.m_x;
    if (isSloped) {
        slope = fixedQuotient(to.m_point.m_y - from.m_point.m_y, to.m_point.m_x - from.m_point.m_x);
        if (!slope)
            isSloped = 0;
    }
    if (plane & (Far | Near)) {
        if (isSloped)
            result.m_point.m_x = from.m_point.m_x + fixedQuotient(result.m_point.m_y - from.m_point.m_y, slope);
        else
            result.m_point.m_x = from.m_point.m_x;
    } else {
        result.m_point.m_y = from.m_point.m_y + fixedProduct(result.m_point.m_x - from.m_point.m_x, slope);
    }
    CGGRPoint point;
    point.copy(result.m_point);
    switch (plane) {
    case Left:
    case Right:
        result.m_horizontalCode = horizontalCode(point.m_x);
        break;
    case Far:
    case Near:
        result.m_verticalCode = verticalCode(point);
        break;
    }
    return 1;
}

unsigned CGGR25DFramebufferBackendFixed::clipPolygon(unsigned count, CGGRPerspectiveVertex *vertices, unsigned plane) const
{
    if (count <= 2)
        return 0;
    CGGRPerspectiveVertex crossing;
    CGGRPerspectiveVertex clipped[7];
    vertices[count] = vertices[0];
    unsigned i = 0;
    unsigned size = 0;
    while (i < count) {
        if (intersect(vertices[i], vertices[i + 1], plane, crossing))
            clipped[size++] = crossing;
        i++;
        if (isInside(vertices[i], plane))
            clipped[size++] = vertices[i];
    }
    for (unsigned i = size; i--;)
        vertices[i] = clipped[i];
    return size;
}

void CGGR25DFramebufferBackendFixed::setViewport(int x, int y, int width, int height)
{
    setFramebufferViewport(this, x, y, width, height);
    m_viewport.m_x = m_offset + toFixed(x);
    m_viewport.m_y = toFixed(y);
    m_viewport.m_width = toFixed(width);
    m_viewport.m_height = toFixed(height);
}

void CGGR25DFramebufferBackendFixed::drawSky(unsigned color, const void *gradient, int mode)
{
    int y = (short)((m_horizon + 0x7fff) >> 16);
    int width = m_clip.m_right - m_clip.m_left + 1;
    m_raster.setColor(color);
    drawGradient(&m_raster, m_clip.m_left, y - 1, width, gradient, mode);
}

void CGGR25DFramebufferBackendFixed::setProjection(const CGMapProjection &projection)
{
    if (!(m_projection.carOffset() == projection.carOffset())) {
        float offset = (float)projection.carOffset().x() - (projection.viewport().width() >> 1);
        m_offset = (int)(offset * 65536.0f);
        m_shift = (int)(offset / projection.viewport().width() * 2.0f * 65536.0f) & -8;
        m_isTableOutdated = 1;
    }
    m_projection = projection;
}

CGGR25DFramebufferBackendFixed::~CGGR25DFramebufferBackendFixed()
{
    m_current = &m_modelView;
}

int CGGRPerspectiveTable::resize(unsigned size)
{
    CGGRPerspectiveRow *rows = (CGGRPerspectiveRow *)hbRealloc(m_rows, size * sizeof(CGGRPerspectiveRow));
    if (!rows) {
        hbAssertFail(146, backendFile);
        return 0;
    }
    m_size = size;
    m_rows = rows;
    return 1;
}
