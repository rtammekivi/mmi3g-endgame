/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Z18pthread_mutex_lockPi=0x0804c770 _Z20pthread_mutex_unlockPi=0x0804bd28 _ZN20CGMapObjectSelectionC1Ev=0x08d32a78 _ZN20CGMapObjectSelectionC1ERKS_=0x08d328bc _ZN12CGMapObjectsD1Ev=0x081117ac _ZN17CGMapRenderTargetC1Ev=0x08d0678c _ZN16CGMapDrawContextC1Ei=0x092ad128 _ZN16CGMapDrawContextD1Ev=0x092ad444 */
#include "CGMapView.h"

class CGMapObjects {
public:
    ~CGMapObjects();

private:
    int m_data[29];
};

class CGMapObjectSelection {
public:
    CGMapObjectSelection();
    CGMapObjectSelection(const CGMapObjectSelection &other);
    ~CGMapObjectSelection() {}

private:
    int m_reserved[3];
    CGMapObjects m_objects;
};

class CGMapShapeListener {
public:
    virtual void reserved0();
    virtual void reserved1();
    virtual void circleInserted(int request, CGMapObjectSelection selection);
    virtual void areaInserted(int request, CGMapObjectSelection selection);
};

struct CGMapRenderTarget {
    CGMapRenderTarget();

    CGMapPoint m_size;
    int m_reservedView[4];
    CGMapPoint m_visibleSize;
    int m_reserved[30];
};

class CGMapRenderDevice {
public:
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3(); virtual void reserved4();
    virtual void reserved5(); virtual void reserved6(); virtual void reserved7(); virtual void reserved8(); virtual void reserved9();
    virtual void reserved10(); virtual void reserved11(); virtual void reserved12(); virtual void reserved13(); virtual void reserved14();
    virtual void reserved15(); virtual void reserved16(); virtual void reserved17(); virtual void reserved18(); virtual void reserved19();
    virtual void reserved20(); virtual void reserved21(); virtual void reserved22(); virtual void reserved23(); virtual void reserved24();
    virtual void reserved25(); virtual void reserved26(); virtual void reserved27(); virtual void reserved28(); virtual void reserved29();
    virtual void reserved30(); virtual void reserved31(); virtual void reserved32(); virtual void reserved33(); virtual void reserved34();
    virtual void reserved35(); virtual void reserved36(); virtual void reserved37(); virtual void reserved38(); virtual void reserved39();
    virtual void reserved40(); virtual void reserved41(); virtual void reserved42(); virtual void reserved43(); virtual void reserved44();
    virtual void reserved45(); virtual void reserved46(); virtual void reserved47(); virtual void reserved48(); virtual void reserved49();
    virtual void reserved50(); virtual void reserved51(); virtual void reserved52(); virtual void reserved53(); virtual void reserved54();
    virtual void reserved55(); virtual void reserved56(); virtual void reserved57(); virtual void reserved58(); virtual void reserved59();
    virtual void reserved60(); virtual void reserved61(); virtual void reserved62(); virtual void reserved63(); virtual void reserved64();
    virtual void reserved65(); virtual void reserved66(); virtual void reserved67(); virtual void reserved68(); virtual void reserved69();
    virtual float pixelRatio() const;
};

class CGMapDrawContext {
public:
    CGMapDrawContext(int flags);
    ~CGMapDrawContext();
    void begin(const CGMapProjection &projection, const CGMapRenderTarget &target, int isExact, float pixelRatio) __asm__("FUN_092af280");

private:
    int m_data[85];
};

inline void CGMapScene::insertCircle(CGMapShapeListener &listener, const CGMapDrawContext &context, int request, const CGMapRectPoint &position, const CGMapRectPoint &center, int diameter, CGMapViewSurface *surface, int color, int style)
{
    lockScene();
    if (!m_markers.m_texts) {
        CGMapObjectSelection selection;
        listener.circleInserted(request, selection);
    } else
        m_markers.insertCircle(m_markers.m_texts, listener, context, request, position, center, diameter, surface, color, style);
    unlockScene();
}

inline void CGMapScene::insertArea(CGMapShapeListener &listener, const CGMapDrawContext &context, int request, const CGMapRectPoint &position, const CGMapPoint &size, CGMapViewSurface *surface, int color, int style)
{
    lockScene();
    if (!m_markers.m_texts) {
        CGMapObjectSelection selection;
        listener.areaInserted(request, selection);
    } else
        m_markers.insertArea(m_markers.m_texts, listener, context, request, position, size, surface, color, style);
    unlockScene();
}

void CGMapView::insertCircle(CGMapShapeListener &listener, int request, const int &x, const int &y, int diameter, int color, int style)
{
    if (!m_window.m_surface) {
        hbAssertFailed(766, mapViewFile);
        return;
    }
    CGMapPosition position(x, y);
    updateMatrix();
    m_projection.toMap(position, m_options.m_quality == 0);
    CGMapDrawContext context(0);
    CGMapRenderTarget target;
    target.m_visibleSize = target.m_size = m_projection.viewport().extent();
    int isExact = m_options.m_quality == 0;
    context.begin(m_projection, target, isExact, m_window.m_surface->device().pixelRatio());
    CGMapRectPoint point(int(position.m_x), int(position.m_y));
    m_scene.insertCircle(listener, context, request, point, CGMapRectPoint(x, y), diameter, m_window.m_surface, color, style);
}

void CGMapView::insertArea(CGMapShapeListener &listener, int request, const CGMapArea &area, int color, int style)
{
    if (!m_window.m_surface) {
        hbAssertFailed(875, mapViewFile);
        return;
    }
    CGMapPosition position(area.m_origin.m_x, area.m_origin.m_y);
    updateMatrix();
    m_projection.toMap(position, m_options.m_quality == 0);
    CGMapRectPoint point(int(position.m_x), int(position.m_y));
    CGMapDrawContext context(0);
    CGMapRenderTarget target;
    target.m_visibleSize = target.m_size = m_projection.viewport().extent();
    int isExact = m_options.m_quality == 0;
    context.begin(m_projection, target, isExact, m_window.m_surface->device().pixelRatio());
    m_scene.insertArea(listener, context, request, point, area.extent(), m_window.m_surface, color, style);
}
