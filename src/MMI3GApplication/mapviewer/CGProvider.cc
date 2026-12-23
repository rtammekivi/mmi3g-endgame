/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV10CGProvider=0x09a10f1c _ZdlPv=0x0807e414 _ZN8CHBMutexD1Ev=0x080847ec _ZN16CGProviderRoutesD1Ev=0x09342484 _ZN15CGProviderLabelD1Ev=0x0925a6fc _ZN14CGProviderAreaC1Ev=0x080bbd60 _ZN10CGProviderD2Ev=0x0933e560 _ZN10CGProviderD1Ev=0x0933e620 _ZN10CGProviderD0Ev=0x0933e6e0 memcpy=0x08049910 */
#include "CGProvider.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceZoomToBoxAndScale __asm__("d_09d8a994");
extern const CHBTraceInfo traceZoomToRoutes __asm__("d_09d8a9d0");
extern const double defaultOverviewScale __asm__("d_09d0d1f8");

CGProvider::~CGProvider()
{
    CGMutexLock lock(&m_mutex);
    m_routes.cancel();
}

int CGProvider::currentElement(CGProviderPlace &place, int &first, int &last, CGProviderFrame *frame) const
{
    if (m_elements[m_current].m_last == -1)
        return 0;
    place = m_elements[m_current].m_place;
    first = m_elements[m_current].m_first;
    last = m_elements[m_current].m_last;
    *frame = m_elements[m_current].m_frame;
    return 1;
}

int CGProvider::nextElement(CGProviderPlace &place, int &first, int &last, CGProviderFrame *frame)
{
    if (m_elements[1 - m_current].m_last == -1)
        return 0;
    place = m_elements[1 - m_current].m_place;
    first = m_elements[1 - m_current].m_first;
    last = m_elements[1 - m_current].m_last;
    *frame = m_elements[1 - m_current].m_frame;
    m_hasNext = 1;
    return 1;
}

bool CGProvider::hasVisibleRoute()
{
    CGMutexLock lock(&m_mutex);
    const CGProviderRoutes *routes = &m_routes;
    int isVisible = 0;
    if (routes->m_first && routes->m_first->isReady() && routes->m_first->hasPoints() && routes->m_first->isShown())
        isVisible = 1;
    return isVisible;
}

int CGProvider::visibleRoute(CGProviderPlace &place)
{
    CGMutexLock lock(&m_mutex);
    return m_routes.firstVisible(place);
}

void CGProvider::zoomToBoxAndScale(const CGProviderArea &box, double scale)
{
    CHBTrace trace(&traceZoomToBoxAndScale);
    int isInvalid = CGProviderArea() == box || scale == 0.0;
    if (isInvalid)
        return;
    updateViewport(box, scale);
    m_map->setCamera(m_camera, 0);
    m_map->requestRedraw(0);
}

void CGProvider::zoomToRoutes()
{
    CHBTrace trace(&traceZoomToRoutes);
    CGMutexLock lock(&m_mutex);
    CGProviderArea box;
    double scale = overviewBoxAndScale(box, m_fromCar);
    zoomToBoxAndScale(box, scale);
    if (m_scale != 0.0 && scale != 0.0)
        m_scale = scale;
}

void CGProvider::zoomToRoutes(int fromCar, int keepScale)
{
    CHBTrace trace(&traceZoomToRoutes);
    CGMutexLock lock(&m_mutex);
    m_fromCar = fromCar;
    CGProviderArea box;
    double scale = overviewBoxAndScale(box, m_fromCar);
    zoomToBoxAndScale(box, scale);
    m_scale = scale;
    if (scale == 0.0)
        m_scale = defaultOverviewScale;
    if (!keepScale)
        m_scale = 0.0;
}

void *CGProvider::findClient(int id)
{
    CGMutexLock lock(&m_mutex);
    CGProviderClientList &clients = m_routes.m_clients;
    for (int i = clients.count() - 1; i >= 0; i--) {
        if (id == clients.at(i).m_id)
            return clients.at(i).m_client;
    }
    return 0;
}

void CGProvider::setArea(const CGPositionedArea &area)
{
    CGMutexLock lock(&m_mutex);
    m_routes.m_history.add(area);
    m_position = positionOf(area, 0);
    updateArea();
}
