/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14SGGRLineBoundsC1Ev=0x08d0b728 */
#include "CGGRTemporaryLine.h"

static inline int maximum(int a, int b)
{
    if (a > b)
        return a;
    return b;
}

int CGGRTemporaryLine::border() const
{
    int border = 0;
    if (m_style)
        border = m_style->largestBorderWidth();
    if (m_passedStyle)
        border = maximum(border, m_passedStyle->largestBorderWidth());
    return border;
}

void CGGRTemporaryLine::setPriority(int priority, const CGGRTransform &transform, CGGRInvalidArea *area)
{
    CGGRLine *line = m_line;
    if (line) {
        m_priority = priority;
        int count = line->count();
        const SGGRLinePoint *points = line->points();
        SGGRLineBounds bounds;
        for (int i = 0; i < count; i++)
            bounds.include(transform * points[i]);
        area->add(bounds, border());
    }
}

void CGGRTemporaryLine::setPosition(const SGGRPosition &position, int index, const CGGRTransform &transform, CGGRInvalidArea *area)
{
    CGGRLine *line = m_line;
    if (!line)
        return;
    int next = index + 1;
    int previous = m_position + 1;
    if (next < 0 || next >= (int)line->count()) {
        hbAssertFailed(231, fileCGGRTemporaryLineContainer);
        return;
    }
    SGGRLinePoint *points = line->points();
    SGGRLineBounds bounds;
    SGGRLinePoint &old = points[m_position];
    if (next != previous || !(position == points[next])) {
        if (previous > 0 && previous < (int)line->count() - 1)
            bounds.include(transform * points[previous]);
        if (next > 0 && next < (int)line->count() - 1)
            bounds.include(transform * position);
    }
    if (next > previous) {
        for (int i = previous + 1; i <= next; i++) {
            if (i < 0 || i - 1 >= (int)line->count())
                hbAssertFailed(257, fileCGGRTemporaryLineContainer);
            points[i - 1] = points[i];
            bounds.include(transform * points[i]);
        }
    } else if (next < previous) {
        for (int i = previous - 1; i >= next; i--) {
            if (i < 0 || i + 1 >= (int)line->count())
                hbAssertFailed(268, fileCGGRTemporaryLineContainer);
            points[i + 1] = points[i];
            bounds.include(transform * points[i]);
        }
    }
    points[next].set(position);
    m_position = index;
    area->add(bounds, border());
}

void CGGRTemporaryLine::setPassedStyle(CGGRLineStyle *style, const CGGRTransform &transform, CGGRInvalidArea *area)
{
    CGGRLine *line = m_line;
    if (!line)
        return;
    int border = 0;
    if (m_passedStyle)
        border = m_passedStyle->largestBorderWidth();
    if (style)
        border = maximum(border, style->largestBorderWidth());
    m_passedStyle = style;
    if (m_position < 0)
        return;
    SGGRLineBounds bounds;
    int count = m_position + 2;
    if (count >= (int)line->count())
        count = line->count() - 1;
    const SGGRLinePoint *points = line->points();
    for (int i = 0; i < count; i++)
        bounds.include(transform * points[i]);
    area->add(bounds, border);
}

void CGGRTemporaryLine::setStyle(CGGRLineStyle *style, const CGGRTransform &transform, CGGRInvalidArea *area)
{
    CGGRLine *line = m_line;
    if (!line)
        return;
    int border = 0;
    if (m_style)
        border = m_style->largestBorderWidth();
    if (style)
        border = maximum(border, style->largestBorderWidth());
    m_style = style;
    int first = m_position;
    if (first < 0)
        first = 0;
    first++;
    int count = line->count();
    const SGGRLinePoint *points = line->points();
    SGGRLineBounds bounds;
    for (int i = first; i < count; i++)
        bounds.include(transform * points[i]);
    area->add(bounds, border);
}
