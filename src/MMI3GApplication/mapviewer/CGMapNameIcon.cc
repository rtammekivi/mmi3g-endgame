/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CGMapNameC2Ev=0x0929fafc _ZN9CGMapNameD2Ev=0x0929fb34 _ZN15CGMapNameTargetC1Ev=0x09346d24 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN13CGMapNameIconC1Ev=0x0929d79c _ZN13CGMapNameIconC2Ev=0x0929d838 _ZN13CGMapNameIconD2Ev=0x0929d8d4 _ZN13CGMapNameIconD1Ev=0x0929d930 _ZN13CGMapNameIconD0Ev=0x0929d98c _ZTV13CGMapNameIcon=0x09a00bac _ZdlPv=0x0807e414 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#define MAPNAME_FILE "s_09a00c24"
#include "CGMapNameIcon.h"
#include "CHBTrace.h"

extern const CHBTraceInfo tracePlace __asm__("d_09d85e7c");
extern const CHBTraceInfo traceUpdate __asm__("d_09d85e88");
extern const char textNotFound[] __asm__("s_09a00c6c");
extern const char textFound[] __asm__("s_09a00c78");
extern const char textGeoPosition[] __asm__("s_09a00c94");

CGMapNameIcon::CGMapNameIcon()
    : m_state(StateNone), m_priority(0), m_kind(TypeUnknown), m_layer(-1), m_element(0), m_tile(0), m_globalLow(0), m_globalHigh(0), m_drawMode(2),
      m_style(0), m_zoom(0), m_faceScale(0), m_faceAnchor(1, 1)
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

void CGMapNameIcon::addCollisions(CGMapCollision *collision)
{
    if (m_size.isUnset())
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

int CGMapNameIcon::check(CGMapCollision *collision, int ignored, int isExact)
{
    SGMapNamePoint from;
    SGMapNamePoint to;
    displayBounds(&from, &to);
    return collision->check(from.x(), from.y(), to.x(), to.y(), (short)m_kind, m_priority, -1, ignored, isExact, id());
}

int CGMapNameIcon::collect(CGMapNameContext *view, const SGMapNamePoint &point, CGMapNameContext *faceView, int radius,
                           CGMapObjectSelection *const hits, CGMapNameDrawContext *const context, CGMapNameIds *ids)
{
    int isFound = 0;
    if (faceView) {
        CGMapNameRect rect;
        boundingRect(rect, faceView);
        if (isNearRect(rect.m_origin.x(), rect.m_origin.y(), rect.m_origin.x() + rect.m_size.width(),
                       rect.m_origin.y() + rect.m_size.height(), point, radius))
            isFound = collectNames(hits, point, context, ids);
    } else {
        SGMapNamePoint from;
        SGMapNamePoint to;
        if (m_target.isFace()) {
            SGMapNamePoint position;
            position = m_geoPosition;
            view->toDisplay(position);
            SGMapNamePoint corner = position - m_anchor;
            from = corner;
            to = corner;
            to.m_x += m_size.m_width;
            to.m_y += m_size.m_height;
        } else {
            displayBounds(&from, &to);
        }
        if (isNearRect(from.x(), from.y(), to.x(), to.y(), point, radius))
            isFound = collectNames(hits, point, context, ids);
    }
    return isFound;
}

int CGMapNameIcon::place(CGMapNameContext *view, int, int, int mode, int isForced)
{
    CHBTrace trace(&tracePlace);
    m_drawMode = mode;
    updateBounds(&m_size, &m_anchor);
    if (!isForced && check(view->m_collision, 0, 0) == CGMapCollision::ResultOccupied) {
        trace.info(textNotFound);
        return 0;
    }
    if (mode == 1)
        projectScale(view, &m_faceScale, &m_faceAnchor.m_x, &m_faceAnchor.m_y, &m_position);
    m_zoom = view->m_zoom;
    trace.info(textFound, m_position.x(), m_position.y());
    return 1;
}

int CGMapNameIcon::update(CGMapNameContext *view, const SGMapNameSource *source, int changes, CGMapNameDrawContext *context,
                          int mode)
{
    CHBTrace trace(&traceUpdate);
    trace.info(textGeoPosition, m_geoPosition.x(), m_geoPosition.y());
    m_position = m_geoPosition;
    view->toDisplay(m_position);
    bool isFree = true;
    if (m_state != StateDrawn)
        isFree = check(view->m_collision, 0, 0) != CGMapCollision::ResultOccupied;
    if (!isFree)
        return 0;
    m_drawMode = mode;
    if (source) {
        m_element = source->m_element;
        m_tile = source->m_tile;
    }
    if (mode == 1 && m_target.image() && (changes & 6)) {
        CGMapStylePOI *style = m_style;
        if (style) {
            if (!style->isVisibleAt(m_zoom))
                release(context);
        }
    }
    updateBounds(&m_size, &m_anchor);
    m_zoom = view->m_zoom;
    trace.info(textFound, m_position.x(), m_position.y());
    return 1;
}

void CGMapNameIcon::screenRect(CGMapNameRect *rect, CGMapNameDrawContext *context)
{
    SGMapNamePoint position(&m_position);
    SGMapNamePoint from;
    SGMapNamePoint to;
    displayBounds(&from, &to);
    context->toScreen(&position);
    position -= m_anchor;
    rect->m_origin = position;
    rect->setWidth(to.x() - from.x() + 1);
    rect->setHeight(to.y() - from.y() + 1);
}

void CGMapNameIcon::displayBounds(SGMapNamePoint *from, SGMapNamePoint *to)
{
    *from = m_position - m_anchor;
    to->m_x = from->m_x + m_size.m_width;
    to->m_y = from->m_y + m_size.m_height;
}

void CGMapNameIcon::set(CGMapNameContext *view, const SGMapNameSource &source)
{
    init(view, source.m_position, source.m_globalLow, source.m_globalHigh, source.m_element, source.priority(), source.tile(),
         source.m_style);
    m_layer = source.m_layer;
    m_state = source.m_state;
}

int CGMapNameIcon::isElement(unsigned long long tile, const unsigned short element)
{
    return tile == m_tile && element == m_element;
}
