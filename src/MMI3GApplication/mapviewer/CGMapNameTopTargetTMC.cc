/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CGMapNameC2Ev=0x0929fafc _ZN15CGMapNameTargetC1Ev=0x09346d24 _ZN21CGMapNameTopTargetTMCC1Ev=0x09299018 _ZN9CGMapNameD2Ev=0x0929fb34 _ZN21CGMapNameTopTargetTMCD1Ev=0x0929908c _ZN21CGMapNameTopTargetTMCD0Ev=0x092990d0 _ZTV21CGMapNameTopTargetTMC=0x09a00580 _ZdlPv=0x0807e414 */
#define MAPNAME_FILE "s_09a005e0"
#include "CGMapNameTopTargetTMC.h"

CGMapNameTopTargetTMC::CGMapNameTopTargetTMC() : m_zoom(0)
{
    m_id = 0;
    m_faceScale = 0;
    m_faceAnchor.m_x = 1;
    m_faceAnchor.m_y = 1;
    m_80 = 0;
    m_index = 0;
    m_style = 0;
}

CGMapNameTopTargetTMC::~CGMapNameTopTargetTMC()
{
    m_style = 0;
}

void CGMapNameTopTargetTMC::resetImages(CGMapNameDrawContext *context)
{
    if (m_target.isImage())
        m_target.m_image = 0;
    m_target.release(context);
}

void CGMapNameTopTargetTMC::displayBounds(SGMapNamePoint *from, SGMapNamePoint *to) const
{
    SGMapNamePoint size;
    SGMapNamePoint anchor;
    if (m_type <= TypeTmc && m_style && m_style->iconBounds(&size, &anchor, m_type == TypeTmcSmall)) {
        *from = m_position - anchor;
        *to = *from + size;
    }
    if (m_type == TypeTopTarget && m_style && m_style->targetBounds(&size, &anchor)) {
        *from = m_position - anchor;
        *to = *from + size;
    }
    if (m_type == TypeTmcMessage && m_style && m_style->messageBounds(&size, &anchor, m_id)) {
        *from = m_position - anchor;
        *to = *from + size;
    }
}

int CGMapNameTopTargetTMC::overlaps(CGMapNameContext *, const CGMapNameRect &rect)
{
    SGMapNamePoint from;
    SGMapNamePoint to;
    displayBounds(&from, &to);
    return rect.intersects(from, to);
}

void CGMapNameTopTargetTMC::set(CGMapNameContext *view, const SGMapTmcSource &source)
{
    m_index = source.m_index;
    m_id = source.m_id;
    m_style = source.m_style;
    m_position = m_geoPosition = source.m_position;
    view->toDisplay(m_position);
}

void CGMapNameTopTargetTMC::set(CGMapNameContext *view, const SGMapTopTargetSource &source, CGMapTmcStyle *style)
{
    m_type = TypeTopTarget;
    m_id = source.m_id;
    m_style = style;
    SGMapNamePoint position(source.m_position);
    m_position = m_geoPosition = position;
    view->toDisplay(m_position);
}

int CGMapNameTopTargetTMC::check(CGMapCollision *collision, int ignored, int isExact)
{
    SGMapNamePoint from;
    SGMapNamePoint to;
    displayBounds(&from, &to);
    return collision->check(from.m_x, from.m_y, to.m_x, to.m_y, (short)m_type, m_index, -1, ignored, isExact, 0);
}

void CGMapNameTopTargetTMC::addCollisions(CGMapCollision *collision)
{
    SGMapNamePoint from;
    SGMapNamePoint to;
    displayBounds(&from, &to);
    collision->begin(m_type, this, 1, -1, 0);
    collision->addRect(from.m_x, from.m_y, to.m_x, to.m_y);
    collision->end();
}

void CGMapNameTopTargetTMC::move(const SGMapNamePoint &offset)
{
    m_position += offset;
}

void CGMapNameTopTargetTMC::boundingRect(CGMapNameRect &rect, CGMapNameContext *view)
{
    SGMapNamePoint from;
    SGMapNamePoint to;
    if (!(view && m_target.isFace() && m_target.image() && projectFace(view, m_target.image(), &from, &to)))
        displayBounds(&from, &to);
    rect.setPosition(from);
    rect.setWidth(to.m_x - from.m_x + 1);
    rect.setHeight(to.m_y - from.m_y + 1);
}

int CGMapNameTopTargetTMC::isSameTmc(const SGMapTmcSource &source) const
{
    int result = 0;
    if (m_geoPosition == source.m_position && m_index == source.m_index && m_id == source.m_id)
        result = 1;
    return result;
}

int CGMapNameTopTargetTMC::isSame(const SGMapTmcMessageSource &source)
{
    int result = 0;
    if (source.m_type == (int)m_type) {
        switch (source.m_type) {
        case TypeTmcSmall:
        case TypeTmc:
            result = isSameTmc((const SGMapTmcSource &)source);
            break;
        case TypeTmcMessage:
            result = m_geoPosition.x() == source.m_position.m_x && m_geoPosition.y() == source.m_position.m_y && m_id == source.m_id;
            break;
        default:
            hbAssertFailed(775, mapNameFile);
        }
    }
    return result;
}

void CGMapNameTopTargetTMC::set(CGMapNameContext *view, const SGMapTmcMessageSource &source)
{
    m_id = source.m_id;
    m_index = source.m_index;
    CGMapTmcStyle *style = source.m_style;
    m_style = style;
    if (m_type == TypeTmcMessage) {
        if (style) {
            CGMapNameTarget &target = m_target;
            style->select();
            int isOwner = 0;
            if (!style->m_image || style->m_image->isStatic())
                isOwner = 1;
            target.setOwner(isOwner, 219);
        }
    }
    m_80 = source.m_priority;
    {
        SGMapNamePoint position(source.m_position);
        m_position = m_geoPosition = position;
    }
    view->toDisplay(m_position);
    m_flag3 = m_type == TypeTmcSmall;
    if (m_style) {
        SGMapNamePoint anchor;
        m_style->messageBounds(&anchor, &m_size, m_id);
    }
}
