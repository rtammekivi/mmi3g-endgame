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
    void append(const SGMapTrailPoint &point) { insert(count(), 1, &point); }
    void clear() { resize(0, SGMapTrailPoint()); }
};

class CGMapRoutePointList : public CGMapTrailPointList {
public:
    void clear() { resize(0, TGeometryPoint()); }
};

class CGMapStyleRoute : public CGMapStyle {
public:
    CGMapStyleRoute(CGMapPointContext *context);

public:
    void drawTemp(unsigned short shape, int style, const SGMapTrailPoint &end, SGMapTrailView &view, const SGMapTrailTilePtr &tile,
                  const SGMapTrailOrigin &origin) __asm__("FUN_0927be88");

private:
    TGeometryPoint toRelative(const SGMapTrailPoint &point, const SGMapTrailOrigin &origin) __asm__("FUN_0927bdbc");
    void append(const SGMapTrailPoint &point, CGMapRoutePointList &points, CGMapRouteElementList &elements, SGMapTrailOrigin origin)
        __asm__("FUN_0927c5d0");
    void drawPart(CGMapTrailDevice *device, const SGMapTrailTilePtr &tile, int &shape, int style, CGMapRoutePointList &points,
                  CGMapRouteElementList &elements) __asm__("FUN_0927c35c");

    int m_lineStyle;
};

#endif
