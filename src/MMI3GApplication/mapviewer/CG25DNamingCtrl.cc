/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN12CGNamingRectC1ERKS_=0x08121ba0 __movstrSI12_i4=0x0804d180 */
#include "CG25DNamingCtrl.h"

void CGNamingPerspectiveCamera::projectVector(CGNamingVector &point) const
{
    m_transform.apply(point);
    double depth = m_matrix.at(0, 3) * point.m_x + m_matrix.at(1, 3) * point.m_y + m_matrix.at(3, 3);
    if (depth < 1.0)
        depth = 1.0;
    CGNamingPosition position = m_matrix * CGNamingPosition(point.m_x, point.m_y, 0.0f);
    position = position * (float)(1.0 / depth);
    const CGNamingSize &size = m_size;
    float centerX = size.m_width * 0.5f;
    float centerY = size.m_height * 0.5f;
    point.m_x = position.m_x * centerX + centerX;
    point.m_y = -position.m_y * centerY + centerY;
}

void CGNamingPerspectiveCamera::projectPoint(CGNamingPoint &point) const
{
    CGNamingVector position(point.m_x, point.m_y);
    projectVector(position);
    point.m_x = roundToInt(position.m_x);
    point.m_y = roundToInt(position.m_y);
}

void CGNamingPerspectiveCamera::projectPosition(CGNamingPoint &point) const
{
    CGNamingVector position(point.m_x * 72000.0f / 1e7f, point.m_y * 111111.11f / 1e7f);
    projectVector(position);
    point.m_x = roundToInt(position.m_x);
    point.m_y = roundToInt(position.m_y);
}

void CGNamingFlatCamera::projectPoint(CGNamingPoint &point) const
{
    CGNamingVector position(point.m_x, point.m_y);
    m_transform.apply(position);
    point.m_x = roundToInt(position.m_x);
    point.m_y = roundToInt(position.m_y);
}

void CGNamingFlatCamera::projectPosition(CGNamingPoint &point) const
{
    CGNamingVector position(point.m_x * 72000.0f / 1e7f, point.m_y * 111111.11f / 1e7f);
    m_transform.apply(position);
    point.m_x = roundToInt(position.m_x);
    point.m_y = roundToInt(position.m_y);
}

void CG25DNamingCtrl::cancel()
{
    m_context = 0;
    if (m_renderer) {
        m_renderer->disableNaming();
        m_renderer->resetNaming();
    }
}

void CG25DNamingCtrl::setCamera(const CGNamingTransform &transform, const CGNamingMatrix &matrix, const CGNamingSize &size)
{
    if (m_camera) {
        m_camera->setTransform(transform);
        m_camera->setMatrix(matrix);
        m_camera->setSize(size);
    }
}

static inline int larger(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

void CG25DNamingCtrl::extendTo(const CGNamingRect &area)
{
    CGNamingRect current(m_area);
    if (current != area.unite(current)) {
        const CGNamingExtent &size = area.m_size;
        int border = (larger(area.m_size.m_width, size.m_height) + 9) / 10;
        current.setWidth(area.m_size.m_width + 2 * border);
        current.setHeight(size.m_height + 2 * border);
        current.m_x = area.m_x;
        current.m_y = area.m_y;
        current.moveBy(CGNamingPoint(border, border));
        m_isChanged = 1;
        m_area = current;
    }
}
