/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKj=0x080784cc _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN16CGMapNameHitListD1Ev=0x081117ac _ZN19CGNamingTileDataPtrC1Ev=0x0925a5d0 _ZN19CGNamingTileDataPtrD1Ev=0x0925a654 memcpy=0x08049910 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameManager.h"
#include "CGMapNameIconWithText.h"
#include "CGMapNameLine.h"
#include "CGMapNameTopTargetTMC.h"
#include "CGMapNamingTileCollection.h"

class CGMapNameStreetSign : public CGMapName {
public:
    virtual int indexOf(const SGMapNamePoint &from, const SGMapNamePoint &to);
    virtual int sign19();
    virtual void sign20();
    virtual int sign21();
    virtual int sign22();
    virtual int sign23();
    virtual void sign24();
    virtual int collectNames(const SGMapNamePoint &point, int radius, CGMapObjectSelection *hits);
};

class CGMapProjection {
public:
    virtual void projection0();
    virtual void projection1();
    virtual void toBuffer(SGMapNamePoint &point);
};

class CGMapNameElementStyle {
public:
    virtual void style0();
    virtual void style1();
    virtual int isShown();
    virtual int isVisible();
    int lineWidth() const __asm__("FUN_09269a46");
};

class CGMapStyleStreetHandler {
public:
    CGMapNameElementStyle *style(const SGMapNameShapeInfo &info) __asm__("FUN_09268db4");
};

class CGMapStyleHandler {
public:
    int m_0[337];
    CGMapStyleStreetHandler m_streets;
};

class CGMapFaceDrawContext : public CGMapNameDrawContext {
public:
    virtual void face64();
    virtual void face65();
    virtual void face66();
    virtual void face67();
    virtual void face68();
    virtual void collectFaces(CGMapObjectSelection &selection, const SGMapNamePoint &position, int size, unsigned kinds);
};

struct CGMapViewSettings {
    int m_0[10065];
    int m_isPerspective;
};

class CGMapViewSurface {
public:
    int isPerspective() const { return m_settings->m_isPerspective; }

    int m_0[103];
    CGMapFaceDrawContext *m_device;
    int m_416[27];
    CGMapViewSettings *m_settings;
};

extern const CHBTraceInfo traceFindInfoForCircle __asm__("d_09d85a6c");
extern const char s_099fee48[] __asm__("d_099fee48");
extern const char s_099ff3bc[] __asm__("s_099ff3bc");

const unsigned *splitSignText(const unsigned *text, unsigned short *prefix) __asm__("FUN_0927b482");
unsigned distanceToSegment(int startX, int startY, int endX, int endY, int x, int y) __asm__("FUN_08d20d60");
unsigned readObjectText(const CGNamingTileDataPtr &tile, unsigned short object, unsigned size, unsigned *to, int isUtf8, int isShort, SGMapNamingItem *item,
                        CGMapStyleHandler *styles, int type) __asm__("FUN_092a1ac0");

static inline const SGMapNamePoint &positionOf(const SGMapNameShapePoint &point)
{
    return (const SGMapNamePoint &)point;
}

void CGMapNameManager::insertCircle(CGMapProjection *const projection, CGMapSelectionListener *listener, CGMapNameContext *view, int request,
                                    const SGMapNamePoint &position, const SGMapNamePoint &geoPosition, int diameter, CGMapViewSurface *const surface,
                                    unsigned kinds, int areNamesNeeded)
{
    CHBTrace trace(&traceFindInfoForCircle);
    trace.info(s_099ff3bc, position.x(), position.y(), diameter, kinds, areNamesNeeded);
    CGMapObjectSelection selection;
    SGMapNamePoint center(&position);
    projection->toBuffer(center);
    selection.m_0[0] = position.m_x;
    selection.m_0[1] = position.m_y;
    int radius = diameter / 2;
    selection.m_hits.insert(0, CGMapNameHit(s_099fee48));
    selection.m_poiIndex = 0;
    if (hasInt(kinds, 6)) {
        for (CGMapNameIcon *name = (CGMapNameIcon *)m_names[6].m_first; name; name = (CGMapNameIcon *)name->m_next)
            name->collect((CGMapNameContext *)projection, !surface->isPerspective() ? center : geoPosition, surface->isPerspective() ? view : 0, diameter, &selection,
                          surface->m_device, (CGMapNameIds *)m_collection);
        surface->m_device->collectFaces(selection, SGMapNamePoint(selection.m_0[0], selection.m_0[1]), diameter, kinds);
    }
    for (CGMapNameIcon *name = (CGMapNameIcon *)m_names[12].m_first; name; name = (CGMapNameIcon *)name->m_next)
        name->collect((CGMapNameContext *)projection, !surface->isPerspective() ? center : geoPosition, surface->isPerspective() ? view : 0, diameter, &selection,
                      surface->m_device, (CGMapNameIds *)m_collection);
    if (hasInt(kinds, 9)) {
        for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[9].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next)
            name->collect((CGMapNameContext *)projection, surface->isPerspective() ? view : 0, !surface->isPerspective() ? center : geoPosition, diameter, &selection);
    }
    if (hasInt(kinds, 0)) {
        for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[0].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next)
            name->collect((CGMapNameContext *)projection, surface->isPerspective() ? view : 0, !surface->isPerspective() ? center : geoPosition, diameter, &selection);
    }
    if (hasInt(kinds, 1)) {
        for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[1].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next)
            name->collect((CGMapNameContext *)projection, surface->isPerspective() ? view : 0, !surface->isPerspective() ? center : geoPosition, diameter, &selection);
    }
    if (hasInt(kinds, 4)) {
        for (CGMapNameIconWithText *name = (CGMapNameIconWithText *)m_names[4].m_first; name; name = (CGMapNameIconWithText *)name->m_next)
            name->collectText(view, center, diameter, &selection);
    }
    if (hasInt(kinds, 2)) {
        for (CGMapNameStreetSign *name = (CGMapNameStreetSign *)m_names[2].m_first; name; name = (CGMapNameStreetSign *)name->m_next)
            name->collectNames(center, diameter, &selection);
    }
    if (hasInt(kinds, 3)) {
        for (CGMapNameLine *name = (CGMapNameLine *)m_names[3].m_first; name; name = (CGMapNameLine *)name->m_next)
            name->collectHits(center, diameter, &selection);
    }
    if (hasKind(kinds, 3)) {
        CGNamingTileDataPtr data;
        for (int i = m_tiles->count() - 1; i >= 0; i--) {
            const CGMapNameRect &bounds = m_tiles->bounds(i);
            if (bounds.m_origin.x() <= position.x() + radius && bounds.m_origin.x() + bounds.m_size.width() >= position.x() - radius && bounds.m_origin.y() <= position.y() + radius
                && bounds.m_origin.y() + bounds.m_size.height() >= position.y() - radius) {
                data = m_tiles->data(i);
                if (data.isValid()) {
                    int element = data.geometry()->firstElement(2);
                    int last = data.geometry()->lastElement(2);
                    for (; element <= last; element++) {
                        unsigned short shape = element;
                        unsigned short type;
                        SGMapNameShapeLimits limits;
                        data.geometry()->limits(shape, limits);
                        if (position.x() >= limits.m_left - radius && position.x() <= limits.m_right + radius && position.y() >= limits.m_top - radius
                            && position.y() <= limits.m_bottom + radius) {
                            SGMapNameShapeInfo info;
                            data.describe(shape, info);
                            type = info.m_type;
                            if (type == 1) {
                                CGMapNameElementStyle *style = m_styles->m_streets.style(info);
                                if (style->isVisible()) {
                                    unsigned halfWidth = (unsigned)style->lineWidth() >> 1;
                                    short count = data.geometry()->pointCount(shape);
                                    if (count > 1) {
                                        SGMapNameShapePoint points[2];
                                        SGMapNamePoint line[2];
                                        int j = 1;
                                        unsigned distance = 0xffffffff;
                                        readPoints(data.geometry(), shape, 0, 0, 1, &points[0]);
                                        line[0] = positionOf(points[0]);
                                        projection->toBuffer(line[0]);
                                        while (j < count && distance > radius + halfWidth) {
                                            SGMapNameShapePoint *to = &points[1];
                                            if ((unsigned short)readPoints(data.geometry(), shape, (unsigned short)j, 0, 1, to)) {
                                                SGMapNamePoint &next = line[1];
                                                next.m_x = points[1].m_x;
                                                next.m_y = points[1].m_y;
                                                projection->toBuffer(next);
                                                distance = distanceToSegment(line[0].x(), line[0].y(), next.x(), next.y(), center.x(), center.y());
                                                line[0] = next;
                                                points[0] = points[1];
                                            }
                                            j++;
                                        }
                                        if (distance <= radius + halfWidth) {
                                            unsigned k;
                                            for (k = 0; k < data.geometry()->nameCount(); k++) {
                                                unsigned text[100];
                                                SGMapNamingItem item;
                                                if (data.name(k, 0, 0, 0, &item) && item.m_element == element) {
                                                    readObjectText(data, k, 100, text, m_tiles->flags(i), m_1588, &item, m_styles, 3);
                                                    if (text[0]) {
                                                        unsigned short prefix;
                                                        CGMapNameHit hit(s_099fee48);
                                                        hit.m_name = CHBString(splitSignText(text, &prefix));
                                                        hit.m_type = 1;
                                                        hit.m_id = prefix;
                                                        selection.m_hits.insert(selection.m_hits.count(), 1, &hit);
                                                    }
                                                    break;
                                                }
                                            }
                                            if (k >= data.geometry()->nameCount()) {
                                                CGMapNameHit hit(s_099fee48);
                                                hit.m_type = 1;
                                                selection.m_hits.insert(selection.m_hits.count(), 1, &hit);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    selection.m_kind = 1;
    if (hasInt(kinds, 5))
        collectShapes(projection, (CGMapNameContext *)surface, selection, diameter, center, position);
    if (areNamesNeeded)
        selectArea(selection, listener, request);
    else
        respond(selection, listener, request);
}
