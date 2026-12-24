/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __tls=0x0804a908 SyncMutexLock_r=0x0804aeb8 SyncMutexUnlock_r=0x0804a8d0 __fpscr_values=0x09a61230 _ZN18CGTmcEventCodeListC1Ev=0x0806244c _ZN18CGTmcEventCodeListD1Ev=0x080624a4 _ZN19CGTmcEventPointListC1Ev=0x08d12aa8 _ZN19CGTmcEventPointListD1Ev=0x08d12e04 _ZN13CGTmcLineListC1Ei=0x0933311c _ZN13CGTmcLineListD1Ev=0x09333070 _ZN9CGTmcLineC1Ev=0x09333100 _ZN9CGTmcLineD1Ev=0x09333058 _ZN11CGTmcBoundsC1Ev=0x08d0b728 _ZN16CGDrawObjectListC1Ev=0x092d2da8 _ZN16CGDrawObjectListD1Ev=0x08d33c3c ceilf=0x0804c594 */
#include "CGTmcRenderer.h"
#include "CGTmcRoad.h"
#include "CGDrawJob.h"
#include "CHBTrace.h"

enum { Trace_Debug = 64 };
enum { ChangeRoads = 0x96 };
enum { MarkerObject = 1 };

struct CGTmcBounds {
    CGTmcBounds();
    void extend(const CGDrawPoint &point) __asm__("FUN_08d0ba20");
    void grow(int margin) __asm__("FUN_092d5320");
    const CGTmcPoint &from() const { return m_from; }
    const CGTmcPoint &to() const { return m_to; }
    int isEmpty() const { return from().m_x >= to().m_x || from().m_y >= to().m_y; }

    CGTmcPoint m_from;
    CGTmcPoint m_to;
};

struct CGTmcLineWidth {
    int m_width;
    int m_borderWidth;
    int m_8[6];
};

struct CGTmcLineWidths {
    int largest() const
    {
        return m_lines[0].m_borderWidth > m_lines[1].m_borderWidth ? m_lines[0].m_borderWidth
            : m_lines[2].m_borderWidth >= m_lines[1].m_borderWidth ? m_lines[2].m_borderWidth
                                                                   : m_lines[1].m_borderWidth;
    }

    CGTmcLineWidth m_lines[3];
};

class CGTmcLineStyle {
public:
    int largestBorderWidth() const __asm__("FUN_092d212c");
    const CGTmcLineWidths &widths() const __asm__("FUN_092d1cc0");
};

struct CGTmcStreetStyle {
    int m_0[3];
    const CGTmcLineStyle *m_line;
};

class CGTmcMarkerStyle {
public:
    const CGTmcLineStyle *texture(int isLeft, int length) __asm__("FUN_092794e4");
};

class CGTmcRoadStyle {
public:
    virtual ~CGTmcRoadStyle();
    virtual int style2() const;
    virtual int isVisible() const;
    int size(CGDrawPoint &size, CGTmcPoint &anchor) const __asm__("FUN_09275fb0");
};

struct CGTmcLinePoints {
    CGTmcPoint &at(int index) __asm__("FUN_09256cc8");
    void reserve(int n) __asm__("FUN_09256e54");
    void insert(int index, int n, const CGTmcPoint *points) __asm__("FUN_09256f60");
    void append(const CGTmcPoint &point) { insert(m_count, 1, &point); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTmcPoint *m_data;
    CGTmcPoint m_default;
};

struct CGTmcLine {
    CGTmcLine();
    ~CGTmcLine();

    const CGTmcLineStyle *m_style;
    CGTmcLinePoints m_points;
};

struct CGTmcLineList {
    CGTmcLineList(int capacity);
    ~CGTmcLineList();
    CGTmcLine &at(int index) __asm__("FUN_093330c8");
    void resize(int n, const CGTmcLine &fill) __asm__("FUN_09333744");
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CGTmcLine *m_data;
    int m_default[6];
};

const CGTmcStreetStyle *findStreetStyle(const CGDrawStreetStyles *styles, const CGTmcRoadKey &key) __asm__("FUN_09268db4");
void subdivideLine(CGTmcLinePoints &points, int length) __asm__("FUN_09257094");
void addPolyline(CGDrawObject *object, const CGTmcLinePoints &points, const CGTmcLineStyle *style, unsigned priority)
    __asm__("FUN_092d0c6c");
CGTmcPoint &subtractPoint(CGTmcPoint &point, const CGTmcPoint &other) __asm__("FUN_092d52e0");
CGTmcPoint operator*(const CGTmcPoint &point, float factor) __asm__("FUN_092f34bc");
float ceilf(float value) __asm__("FUN_0804c594");

extern const CHBTraceInfo traceDraw __asm__("d_09d8a820");
extern const char s_flags[] __asm__("s_09a0f5d0");
extern const char s_cleared[] __asm__("s_09a0f5dc");
extern const char rendererFile[] __asm__("s_09a0f5ac");

void CGTmcRenderer::draw(CGDrawJobOwner *owner)
{
    CHBTrace trace(&traceDraw);
    if (owner) {
        m_source = owner->m_tmcSource;
        if (!m_styles)
            m_styles = reinterpret_cast<const CGTmcStyles *>(owner->m_styles);
        CGSyncMutexLock lock(&m_roadMutex);
        if (trace.isEnabled(Trace_Debug))
            trace.debug(s_flags, owner->m_changes);
        if (owner->m_changes & ChangeRoads) {
            m_roads.clear();
            if (trace.isEnabled(Trace_Debug))
                trace.debug(s_cleared);
        }
        if (m_roads.count() && m_source && m_source->isEnabled()) {
            if (m_hasNewRoads) {
                m_hasNewRoads = 0;
                CGTmcLineList lines(m_roads.count());
                float scale = owner->scale();
                CGTmcBounds box;
                int margin = 0;
                for (int i = 0; i < m_roads.count(); i++) {
                    const CGTmcRoad &road = m_roads.at(i);
                    int width = findStreetStyle(&owner->m_styles->m_streets, road.m_key)->m_line->widths().largest();
                    if (road.m_events.count() > 0) {
                        const unsigned short *events = &road.m_events.at(0);
                        CGTmcMarkerStyle *marker = reinterpret_cast<const CGTmcStyles *>(owner->m_styles)->findMarker(
                            events, road.m_events.count(), road.m_start, road.m_end);
                        int isLeft = road.m_side < 0;
                        const CGTmcLineStyle *style = marker ? marker->texture(isLeft, static_cast<signed char>(width)) : 0;
                        const unsigned short *lineEvents = &road.m_events.at(0);
                        const CGTmcRoadStyle *roadStyle = reinterpret_cast<const CGTmcStyles *>(owner->m_styles)->findStyle(
                            lineEvents, road.m_events.count(), road.m_start, road.m_end);
                        if (style) {
                            lines.resize(lines.count() + 1, CGTmcLine());
                            lines.at(lines.count() - 1).m_points.reserve(m_roads.at(i).m_points.count());
                            lines.at(lines.count() - 1).m_style = style;
                            for (int k = 0; k < m_roads.at(i).m_points.count(); k++) {
                                lines.at(lines.count() - 1).m_points.append(
                                    CGTmcPoint(road.m_points.at(k).m_x, road.m_points.at(k).m_y));
                                box.extend(CGDrawPoint(road.m_points.at(k).m_x, road.m_points.at(k).m_y));
                            }
                            if (scale > 0.0f) {
                                int distance = static_cast<int>(ceilf((width * 0.5f + style->largestBorderWidth()) * scale));
                                if (margin < distance)
                                    margin = distance;
                                subdivideLine(lines.at(lines.count() - 1).m_points, distance / 2);
                            }
                        } else if (roadStyle && roadStyle->isVisible()) {
                            for (int k = 0; k < road.m_points.count(); k++)
                                box.extend(CGDrawPoint(road.m_points.at(k).m_x, road.m_points.at(k).m_y));
                            CGTmcPoint anchor;
                            CGDrawPoint size(0, 0);
                            roadStyle->size(size, anchor);
                            if (margin < size.m_x)
                                margin = size.m_x;
                            if (margin < size.m_y)
                                margin = size.m_y;
                        }
                    }
                }
                box.grow(scale > 0.0f ? margin + static_cast<int>(scale * 10.0f) : margin + 10);
                CGDrawVector position(box.from().m_x, box.from().m_y);
                CGTmcPoint origin(box.from().m_x, box.from().m_y);
                CGDrawObject *previous;
                if (!box.isEmpty()) {
                    CGDrawObject *object = owner->m_pool->begin(scale, 0.0f, position, reinterpret_cast<const CGDrawBox &>(box), 0, 0, 3);
                    object->setVisible(1);
                    if (scale > 0.0f) {
                        float factor = 1.0f / scale;
                        for (int i = 0; i < lines.count(); i++) {
                            CGTmcLinePoints &points = lines.at(i).m_points;
                            if (points.count() > 1) {
                                for (int k = 0; k < points.count(); k++) {
                                    subtractPoint(points.at(k), origin);
                                    points.at(k) = points.at(k) * factor;
                                }
                                if (!lines.at(i).m_style) {
                                    hbAssertFailed(314, rendererFile);
                                } else {
                                    const CGTmcLineStyle *style = lines.at(i).m_style;
                                    addPolyline(object, points, style, 0x7fffffff);
                                }
                            }
                        }
                    }
                    owner->m_pool->end();
                    if (owner->m_pool->canPreload()) {
                        CGDrawObjectList visible;
                        visible.insert(visible.m_count, 1, &object);
                        owner->m_pool->filterVisible(reinterpret_cast<CGDrawRequestList &>(visible), owner, 1);
                    }
                    previous = owner->objectMap()->put(MarkerObject, object);
                } else {
                    previous = owner->objectMap()->take(MarkerObject);
                }
                if (previous)
                    owner->m_pool->release(previous);
            }
        } else {
            CGDrawObject *previous = owner->objectMap()->take(MarkerObject);
            if (previous)
                owner->m_pool->release(previous);
        }
    }
}
