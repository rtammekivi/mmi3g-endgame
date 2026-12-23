/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-guess-branch-probability */
/* asmtree-syms: _ZN9CGMapNameC2Ev=0x0929fafc _ZN9CGMapNameD2Ev=0x0929fb34 _ZN15CGMapNameTargetC1Ev=0x09346d24 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN13CGMapNameIconC1Ev=0x0929d79c _ZN13CGMapNameIconC2Ev=0x0929d838 _ZN13CGMapNameIconD2Ev=0x0929d8d4 _ZN13CGMapNameIconD1Ev=0x0929d930 _ZN13CGMapNameIconD0Ev=0x0929d98c _ZTV13CGMapNameIcon=0x09a00bac _ZdlPv=0x0807e414 */
#define MAPNAME_FILE "s_09a00c24"
#include "CGMapNameIcon.h"

CGMapNameIcon::CGMapNameIcon()
    : m_state(StateNone), m_priority(0), m_kind(TypeUnknown), m_layer(-1), m_element(0), m_tile(0), m_globalLow(0), m_globalHigh(0), m_drawMode(2),
      m_style(0), m_108(0), m_faceScale(0), m_faceAnchor(1, 1)
{
}

CGMapNameIcon::~CGMapNameIcon()
{
    if (m_target.image())
        hbAssertFailed(66, mapNameFile);
    m_style = 0;
}

void CGMapNameIcon::resetImages(CGMapNameDrawContext *context)
{
    m_target.forgetImage();
    m_target.release(context);
}

void CGMapNameIcon::removeFrom(CGMapCollision *collision, void *names)
{
    if (!m_tile && !m_element)
        collision->removeGlobal(m_globalLow, m_globalHigh, m_type, names, &m_geoPosition);
    else
        collision->removeName(m_tile, m_element, m_type, names);
}

int CGMapNameIcon::releaseImages(CGMapNameContext *view, int, CGMapNameDrawContext *context, void *, int mode)
{
    int isKept = 0;
    m_drawMode = mode;
    if (mode == CGMapNameTarget::KindImage) {
        if (m_target.image()) {
            isKept = 1;
            if (context->isImageUnused(m_target.image())) {
                m_target.release(context);
                isKept = 0;
            }
        }
    } else if (mode == CGMapNameTarget::KindFace) {
        if (m_target.image() && m_style) {
            if (view->bufferRect().contains(m_geoPosition)) {
                isKept = 1;
            } else {
                m_target.release(context);
                m_style->releaseTexture(context, container() != 0);
            }
        }
    }
    return isKept;
}

void CGMapNameIcon::addCollisions(CGMapCollision *collision)
{
    if (m_size.isEmpty())
        updateBounds(&m_size, &m_anchor);
    SGMapNamePoint from;
    SGMapNamePoint to;
    displayBounds(&from, &to);
    collision->begin(m_kind, this, 1, m_priority, 0);
    collision->addRect(from.m_x, from.m_y, to.m_x, to.m_y);
    collision->end();
}

void CGMapNameIcon::move(const SGMapNamePoint &offset)
{
    m_position += offset;
}

void CGMapNameIcon::location(SGMapNameLocation &location)
{
    location.m_element = m_element;
    location.m_tile = m_tile;
    location.m_position = m_geoPosition;
    location.m_type = static_cast<const CGMapNameIcon *>(this)->container() ? 6 : 0;
}

int CGMapNameIcon::overlaps(CGMapNameContext *context, const CGMapNameRect &rect)
{
    CGMapNameRect bounds;
    boundingRect(bounds, context);
    bounds = bounds.intersected(rect);
    return bounds.m_size.m_width > 0 && bounds.m_size.m_height > 0;
}

void CGMapNameIcon::boundingRect(CGMapNameRect &rect, CGMapNameContext *view)
{
    SGMapNamePoint from;
    SGMapNamePoint to;
    if (!view || !m_target.isFace() || !m_target.image()
        || !projectFace(view, m_target.image(), &from, &to))
        displayBounds(&from, &to);
    rect.m_origin = from;
    rect.setWidth(to.m_x - from.m_x + 1);
    rect.setHeight(to.m_y - from.m_y + 1);
}
