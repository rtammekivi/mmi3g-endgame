#ifndef CGMAPSTYLEROUTE_H
#define CGMAPSTYLEROUTE_H

#pragma interface
#include "CGMapStyleTrail.h"
#include "CGMapStyleTrailDrawing.h"

template <> void CHBList<SGMapTrailPoint>::insert(int index, int count, const SGMapTrailPoint *values);
template <> void CHBList<SGMapTrailPoint>::resize(int count, const SGMapTrailPoint &value);
template <> SGMapTrailPoint &CHBList<SGMapTrailPoint>::operator[](int index);

class CGMapRouteElementList : public CHBList<SGMapTrailPoint> {
public:
    CGMapRouteElementList() {}
    CGMapRouteElementList(int capacity) : CHBList<SGMapTrailPoint>(capacity) {}
    void append(const SGMapTrailPoint &point) { insert(count(), 1, &point); }
    void clear() { resize(0, SGMapTrailPoint()); }
};

class CGMapRoutePointList : public CGMapTrailPointList {
public:
    CGMapRoutePointList() {}
    CGMapRoutePointList(int capacity) : CGMapTrailPointList(capacity) {}
    void clear() { resize(0, TGeometryPoint()); }
};

struct SGMapRouteRange {
    int m_0;
    int m_4;
    int m_8;
    int m_isReversed;
    int m_firstElement;
    int m_firstPoint;
    int m_lastElement;
    int m_lastPoint;
    SGMapTrailPoint m_start;
    SGMapTrailPoint m_end;
};

class CGMapStyleRoute : public CGMapStyle {
public:
    CGMapStyleRoute(CGMapPointContext *context);

public:
    void drawTemp(unsigned short shape, int style, const SGMapTrailPoint &end, SGMapTrailView &view, const SGMapTrailTilePtr &tile,
                  const SGMapTrailOrigin &origin) __asm__("FUN_0927be88");
    void drawForTempTile(const SGMapTrailTilePtr &tile, SGMapTrailView &view, int &shape, int style, const SGMapRouteRange &range,
                         const SGMapTrailOrigin &origin) __asm__("FUN_0927c624");

private:
    TGeometryPoint toRelative(const SGMapTrailPoint &point, const SGMapTrailOrigin &origin) __asm__("FUN_0927bdbc");
    void append(const SGMapTrailPoint &point, CGMapRoutePointList &points, CGMapRouteElementList &elements, SGMapTrailOrigin origin)
        __asm__("FUN_0927c5d0");
    void drawPart(CGMapTrailDevice *device, const SGMapTrailTilePtr &tile, int &shape, int style, CGMapRoutePointList &points,
                  CGMapRouteElementList &elements, SGMapTrailOrigin origin) __asm__("FUN_0927c35c");

    int m_lineStyle;
};

#endif
