/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 */
#define MAPNAME_FILE "s_099fe8b0"
#include "CGMapNameHit.h"
#include "CGMapNameManager.h"
#include "CGMapNameIconWithText.h"
#include "CGMapNameLine.h"
#include "CGMapNameTopTargetTMC.h"

class CGMapNameStreetSign : public CGMapName {
public:
    virtual int indexOf(const SGMapNamePoint &from, const SGMapNamePoint &to);
    virtual int sign19();
    virtual void sign20();
    virtual int sign21();
    virtual int sign22();
    virtual int sign23();
    virtual void sign24();
    virtual int sign25();
    virtual int describe(CGMapNameHit *hit, const SGMapNamePoint &point, int index);
};

class CGMapProjection {
public:
    virtual void projection0();
    virtual void projection1();
    virtual void toBuffer(SGMapNamePoint &point);
};

class CGMapViewSurface {
public:
    int m_0[103];
    CGMapNameDrawContext *m_device;
};

extern const CHBTraceInfo traceFindInfoForArea __asm__("d_09d85a78");
extern const char s_099fee48[] __asm__("d_099fee48");
extern const char s_099fee4c[] __asm__("s_099fee4c");

void CGMapNameManager::collectArea(CGMapProjection *projection, CGMapNameContext *view, CGMapObjectSelection &selection, const SGMapNamePoint &position,
                                   const SGMapNameSize &size, CGMapViewSurface &surface, unsigned kinds, int style)
{
    CHBTrace trace(&traceFindInfoForArea);
    trace.info(s_099fee4c, m_language);
    SGMapNamePoint origin(&position);
    projection->toBuffer(origin);
    SGMapNamePoint center(origin.x() + size.width() / 2, origin.y() + size.height() / 2);
    selection.m_0[0] = position.m_x;
    selection.m_0[1] = position.m_y;
    CGMapNameRect area(origin, size);
    SGMapNamePoint from(area.m_origin);
    SGMapNamePoint to(area.m_origin.x() + area.m_size.width(), area.m_origin.y() + area.m_size.height());
    if (hasKind(kinds, 6)) {
        for (CGMapName *name = m_names[6].m_first; name; name = name->m_next) {
            CGMapNameRect rect;
            name->boundingRect(rect, view);
            rect.intersect(area);
            if (rect.m_size.isEmpty() <= 0)
                name->collectNames(&selection, center, surface.m_device, (CGMapNameIds *)m_collection);
        }
    }
    if (hasKind(kinds, 0)) {
        for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[0].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next) {
            CGMapNameRect rect;
            name->boundingRect(rect, view);
            rect.intersect(area);
            if (rect.m_size.isEmpty() <= 0)
                name->addHit(&selection, center, 0);
        }
    }
    if (hasKind(kinds, 1)) {
        for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[1].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next) {
            CGMapNameRect rect;
            name->boundingRect(rect, view);
            rect.intersect(area);
            if (rect.m_size.isEmpty() <= 0)
                name->addHit(&selection, center, 0);
        }
    }
    if (hasKind(kinds, 9)) {
        for (CGMapNameTopTargetTMC *name = (CGMapNameTopTargetTMC *)m_names[9].m_first; name; name = (CGMapNameTopTargetTMC *)name->m_next) {
            CGMapNameRect rect;
            name->boundingRect(rect, view);
            rect.intersect(area);
            if (rect.m_size.isEmpty() <= 0)
                name->addHit(&selection, center, 0);
        }
    }
    if (hasKind(kinds, 4)) {
        for (CGMapNameIconWithText *name = (CGMapNameIconWithText *)m_names[4].m_first; name; name = (CGMapNameIconWithText *)name->m_next) {
            CGMapNameRect rect;
            name->boundingRect(rect, view);
            rect.intersect(area);
            if (rect.m_size.isEmpty() <= 0)
                name->addResult(view, &selection, center);
        }
    }
    if (hasKind(kinds, 2)) {
        CGMapNameStreetSign *name = (CGMapNameStreetSign *)m_names[2].m_first;
        CGMapNameHit hit(s_099fee48);
        while (name) {
            int index = name->indexOf(from, to);
            if (index >= 0 && name->describe(&hit, center, index))
                selection.m_hits.insert(selection.m_hits.count(), 1, &hit);
            name = (CGMapNameStreetSign *)name->m_next;
        }
    }
    if (hasKind(kinds, 3)) {
        CGMapNameLine *name = (CGMapNameLine *)m_names[3].m_first;
        CGMapNameHit hit(s_099fee48);
        while (name) {
            int index = name->elementAt(from, to);
            if (index >= 0 && name->describe((CGMapPoiInfo *)&hit, center, index))
                selection.m_hits.insert(selection.m_hits.count(), 1, &hit);
            name = (CGMapNameLine *)name->m_next;
        }
    }
}
