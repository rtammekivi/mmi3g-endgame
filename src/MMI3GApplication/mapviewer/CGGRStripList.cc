/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN13CGGRStripListC1Ev=0x092f3118 _ZN13CGGRStripListD1Ev=0x092f314c _ZN10SGGRExtentC1Ev=0x08d0b728 _ZN10SGGRExtentC1ERK12SGGRPositionS2_=0x08d0b784 */
#include "CGGRStripList.h"

CGGRStripList::CGGRStripList() : m_first(0), m_last(0), m_count(0)
{
    for (int i = 0; i < ChildCount; i++)
        m_children[i] = 0;
}

CGGRStripList::~CGGRStripList()
{
    for (int i = 0; i < ChildCount; i++)
        delete m_children[i];
    m_first = 0;
    m_last = 0;
}

void CGGRStripList::removeEmptyChildren()
{
    for (unsigned i = 0; i < ChildCount; i++) {
        if (m_children[i]->m_count == 0) {
            delete m_children[i];
            m_children[i] = 0;
        }
    }
}

void CGGRStripList::createChildren(const SGGRPosition &center)
{
    for (int i = 0; i < ChildCount; i++)
        m_children[i] = new CGGRStripList;
    m_children[0]->m_bounds = SGGRExtent(m_bounds.from(), center);
    m_children[1]->m_bounds = SGGRExtent(SGGRPosition(m_bounds.from().m_x, center.m_y), SGGRPosition(center.m_x, m_bounds.to().m_y));
    m_children[2]->m_bounds = SGGRExtent(SGGRPosition(center.m_x, m_bounds.from().m_y), SGGRPosition(m_bounds.to().m_x, center.m_y));
    m_children[3]->m_bounds = SGGRExtent(center, m_bounds.to());
}

int CGGRStripList::childOf(const CGGRStrip *strip, const SGGRPosition &center) const
{
    if (!strip)
        return 0;
    const SGGRExtent &bounds = strip->m_bounds;
    int child;
    if (bounds.to().m_y < center.m_y)
        child = 0;
    else if (bounds.m_from.m_y <= center.m_y)
        return -1;
    else
        child = 1;
    if (bounds.m_to.m_x <= center.m_x)
        return child;
    if (bounds.m_from.m_x <= center.m_x)
        return -1;
    return child | 2;
}

void CGGRStripList::distribute(const SGGRPosition &center)
{
    CGGRStrip *strip = m_first;
    m_first = 0;
    m_last = 0;
    while (strip) {
        CGGRStrip *next = strip->next();
        strip->setNext(0);
        int child = childOf(strip, center);
        if (child >= 0) {
            m_children[child]->add(strip);
        } else if (m_last) {
            m_last->setNext(strip);
            m_last = strip;
        } else {
            m_first = strip;
            m_last = strip;
        }
        strip = next;
    }
}

CGGRStripList *CGGRStripList::onlyChild() const
{
    CGGRStripList *child = 0;
    for (int i = 0; i < ChildCount; i++) {
        if (m_children[i]) {
            if (!child)
                child = m_children[i];
            else
                return 0;
        }
    }
    return child;
}

void CGGRStripList::clearChildren()
{
    for (int i = 0; i < ChildCount; i++)
        m_children[i] = 0;
}

void CGGRStripList::updateBounds()
{
    m_bounds.clear();
    for (CGGRStrip *strip = m_first; strip; strip = strip->next())
        m_bounds.unite(strip->bounds());
}

SGGRPosition operator*(const SGGRPosition &position, float factor)
{
    return SGGRPosition((int)(position.m_x * factor), (int)(position.m_y * factor));
}

SGGRPosition SGGRExtent::center() const
{
    return (m_from + m_to) * 0.5f;
}

void CGGRStripList::split(unsigned depth, unsigned minimumCount)
{
    if (depth && m_count > minimumCount) {
        SGGRPosition center = m_bounds.center();
        createChildren(center);
        distribute(center);
        removeEmptyChildren();
        m_bounds.clear();
        for (int i = 0; i < ChildCount; i++) {
            if (m_children[i]) {
                m_children[i]->split(depth - 1, minimumCount);
                skipOnlyChild(i);
                m_bounds.unite(m_children[i]->m_bounds);
            }
        }
        for (CGGRStrip *strip = m_first; strip; strip = strip->next())
            m_bounds.unite(strip->bounds());
    } else {
        updateBounds();
    }
}

void CGGRStripList::collect(const CGGRStripQuad *quad, unsigned char edges, float scale) const
{
    if (!quad->isVisible(m_bounds, edges))
        return;
    for (int i = 0; i < ChildCount; i++) {
        if (m_children[i])
            m_children[i]->collect(quad, edges, scale);
    }
    for (CGGRStrip *strip = m_first; strip; strip = strip->next()) {
        unsigned char stripEdges = edges;
        float size = strip->m_size;
        if ((size == 0.0f || !(scale > size)) && quad->isVisible(strip->bounds(), stripEdges) && strip->m_job)
            strip->m_job->add(strip);
    }
}
