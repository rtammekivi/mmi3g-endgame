/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN16CGMapTrailMarkerC1Ev=0x08d31374 _ZN16CGMapTrailMarkerC1Eiii=0x08d3138c _ZN7CHBListI16CGMapTrailMarkerE6resizeEiRKS0_=0x08d383e4 _ZN7CHBListI16CGMapTrailMarkerE7reserveEi=0x08d38344 _ZN7CHBListI16CGMapTrailMarkerE6insertEiiPKS0_=0x08d38464 _ZN7CHBListI11CGMapObjectEC1Ev=0x08d36f84 _ZN7CHBListI11CGMapObjectED1Ev=0x08d36fa4 _ZN7CHBListI11CGMapObjectEixEi=0x08d36ff8 _ZNK7CHBListIdEixEi=0x08d35678 */
#include "CGMapView.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char mapViewFile[] __asm__("s_09833bcc");
extern const char noStyle[] __asm__("s_09833d64");
extern const char readFailed[] __asm__("s_09833d7c");
extern const char readLastFailed[] __asm__("s_09833d98");
extern const char firstFormat[] __asm__("s_09833db8");
extern const char lastFormat[] __asm__("s_09833dd4");
extern const CHBTraceInfo trailMarkersTrace __asm__("d_09d0d2ac");

struct CGMapShapePoint {
    int m_x;
    int m_y;
    int m_reserved[2];
};

class CGMapGeometry {
public:
    enum { Line = 2 };

    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3();
    virtual void reserved4(); virtual void reserved5(); virtual void reserved6(); virtual void reserved7();
    virtual void reserved8(); virtual void reserved9(); virtual void reserved10(); virtual void reserved11();
    virtual void reserved12(); virtual void reserved13(); virtual void reserved14();
    virtual unsigned shapeCount(int kind) const;
    virtual int findShape(int kind) const;
    virtual void reserved17(); virtual void reserved18(); virtual void reserved19(); virtual void reserved20();
    virtual void reserved21(); virtual void reserved22(); virtual void reserved23(); virtual void reserved24();
    virtual void reserved25(); virtual void reserved26(); virtual void reserved27(); virtual void reserved28();
    virtual void reserved29(); virtual void reserved30();
    virtual int pointCount(unsigned short shape) const;
};

int readPoints(const CGMapGeometry *geometry, unsigned short shape, unsigned short first, int isReversed, unsigned short count, CGMapShapePoint *points) __asm__("FUN_09246dc0");

struct CGMapObject {
    const CGMapGeometry *geometry() const { return *m_body; }

    const CGMapGeometry **m_body;
};

template <> CHBList<CGMapObject>::CHBList();
template <> CHBList<CGMapObject>::~CHBList();
template <> CGMapObject &CHBList<CGMapObject>::operator[](int index);
template <> const double &CHBList<double>::operator[](int index) const;
template <> void CHBList<CGMapTrailMarker>::resize(int count, const CGMapTrailMarker &marker);
template <> void CHBList<CGMapTrailMarker>::reserve(int count);
template <> void CHBList<CGMapTrailMarker>::insert(int index, int count, const CGMapTrailMarker *markers);

int findTrails(const CGMapSelectionNames &names, CHBList<CGMapObject> &trails) __asm__("FUN_09261214");

static inline void append(CHBList<CGMapTrailMarker> &markers, const CGMapTrailMarker &marker)
{
    markers.insert(markers.count(), 1, &marker);
}

void CGMapView::updateTrailMarkers()
{
    enum { DetailLevel = 2 };

    CHBTrace trace(&trailMarkersTrace);
    if (!m_carTracker || !m_window.m_surface) {
        hbAssertFailed(1976, mapViewFile);
        return;
    }
    CHBList<CGMapTrailMarker> &markers = m_window.m_surface->trailMarkers();
    CHBList<CGMapObject> trails;
    findTrails(m_carTracker->names(), trails);
    if (trails.count() > 1)
        hbAssertFailed(1984, mapViewFile);
    if (trails.count() == 0) {
        markers.resize(0, CGMapTrailMarker());
        return;
    }
    CGMapStyleLoader *loader = m_window.m_surface->styles()->loader();
    if (!loader) {
        trace.error(noStyle);
        return;
    }
    if (!loader->isLoaded()) {
        markers.resize(0, CGMapTrailMarker());
        return;
    }
    CGMapObject &trail = trails[0];
    if (trail.geometry()->shapeCount(CGMapGeometry::Line) > 1)
        hbAssertFailed(2005, mapViewFile);
    unsigned short shape = trail.geometry()->findShape(CGMapGeometry::Line);
    int count = (unsigned short)trail.geometry()->pointCount(shape);
    if (count == 0) {
        markers.resize(0, CGMapTrailMarker());
        return;
    }
    CGMapShapePoint first;
    CGMapShapePoint last;
    if ((unsigned short)readPoints(trail.geometry(), shape, 0, 0, 1, &first) != 1) {
        trace.error(readFailed);
        return;
    }
    if ((unsigned short)readPoints(trail.geometry(), shape, count - 1, 0, 1, &last) != 1) {
        trace.error(readLastFailed);
        return;
    }
    if (trace.isEnabled(8)) {
        trace.info(firstFormat, first.m_x, first.m_y);
        trace.info(lastFormat, last.m_x, last.m_y);
    }
    int isDetailed = 0;
    if (trailScales().count() > DetailLevel && trailScales()[DetailLevel] > m_projection.camera().m_scale)
        isDetailed = 1;
    m_carTracker->setTrail(markers, isDetailed);
    if (isDetailed) {
        if (count > 2) {
            markers.reserve(count);
            count -= 2;
            CGMapShapePoint *points = new CGMapShapePoint[count];
            unsigned short middle = count;
            count = (unsigned short)readPoints(trail.geometry(), shape, 1, 0, middle, points);
            for (int i = 0; i < count; i++)
                append(markers, CGMapTrailMarker(points[i].m_x, points[i].m_y, CGMapTrailMarker::Middle));
            delete[] points;
        }
    }
    append(markers, CGMapTrailMarker(first.m_x, first.m_y, CGMapTrailMarker::First));
    append(markers, CGMapTrailMarker(last.m_x, last.m_y, CGMapTrailMarker::Last));
}
