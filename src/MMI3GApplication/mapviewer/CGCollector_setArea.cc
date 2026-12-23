/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -fno-builtin -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memset=0x0804b7cc _ZN14CGListenerListI13IGLayerUpdateE6removeERKPS0_=0x0807bf28 _ZNK14CGListenerListI14IGTileConsumerE2atEi=0x0805f3e4 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925be50 _ZNK7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925c634 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6insertEiiPKS2_=0x0925cb5c _ZN7CHBListI11TGReferenceI11IGTileLayerEE6removeEii=0x0925c974 _ZN7CHBListI11TGReferenceI11IGTileLayerEE6resizeEiRKS2_=0x0925d670 _ZN7CHBListI11TGReferenceI11IGTileLayerEE7squeezeEv=0x0925bd9c _ZN7CHBListI11TGReferenceI11IGTileLayerEEC1Ei=0x0925bbdc _ZN7CHBListI11TGReferenceI11IGTileLayerEED1Ev=0x0925b2b0 _ZN7CHBListI11TGReferenceI6CGTileEEC1Ev=0x0925d70c _ZN7CHBListI11TGReferenceI6CGTileEED1Ev=0x0925d724 _ZNK7CHBListIP18CGLayerDescriptionEixEi=0x0807193c _ZN7CHBListIP18CGLayerDescriptionEixEi=0x0807193c _ZN18CGLayerDescriptionC1ERK17CGClientTileLayer=0x092643b4 _Znwj=0x0807e738 _ZN7CHBListI11TGReferenceI11IGTileLayerEEC1Ev=0x0925a714  _ZNK7CHBListIPK17CGClientTileLayerEixEi=0x0807193c _ZN7CGLayerC1EP13IGHydraClientP18CGLayerDescriptionP11IGCollectoriPiS6_=0x09264e50 _ZN6CGAreaC1ERKS_=0x09261ec0 _ZN6CGAreaC1Ev=0x09261e98 _ZN6CGAreaD1Ev=0x09261e80 _ZN7CHBListI12CScreenPointEaSERKS1_=0x08d149bc _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZN7CHBListI12CScreenPointE6insertEiiPKS0_=0x08d16108 _ZN7CHBListI12CScreenPointE6resizeEiRKS0_=0x0925c85c abs=0x0804cdac */
#include "CGCollector.h"

extern "C" int abs(int value);

extern const char s_099f7f54[] __asm__("s_099f7f54");
extern const char s_099f7fc0[] __asm__("s_099f7fc0");
extern const char s_099f7fe8[] __asm__("s_099f7fe8");
extern const char s_099f8010[] __asm__("s_099f8010");
extern const char s_099f803c[] __asm__("s_099f803c");
extern const char s_099f8068[] __asm__("s_099f8068");
extern const char s_099f809c[] __asm__("s_099f809c");
extern const char s_099f80d4[] __asm__("s_099f80d4");
extern const char s_099f8110[] __asm__("s_099f8110");
extern const char s_099f8140[] __asm__("s_099f8140");

extern const CHBTraceInfo traceSetArea __asm__("d_09d83818");
enum { PrefetchTolerance = 5 };

void CGCollector::setArea(const CGAreaQuery &query)
{
    CHBTrace trace(&traceSetArea);
    trace.info(s_099f7f54, this, query.m_scale, query.m_level, query.m_isScrolling, query.m_pitch, query.m_notification);
    CGMutexGuard guard(m_mutex);
    m_level = query.m_level;
    m_pitch = query.m_pitch;
    if (query.m_notification)
        m_notification = query.m_notification;
    m_isScrollingFinished = m_isScrolling && !query.m_isScrolling;
    m_isScrolling = query.m_isScrolling;
    int count = query.m_points.count();
    if (!count) {
        trace.warning(s_099f7fc0, this);
        return;
    }
    int i;
    int isCentered = 1;
    if (!query.m_isScrolling)
        isCentered = updateCenter(CScreenPoint(query.m_center));
    if (m_drawArea.isCongruent(query.m_points) && isCentered && !m_isScrollingFinished && !m_notification) {
        trace.info(s_099f7fe8, this);
        trace.info(s_099f8010, query.m_center.x(), query.m_center.y());
        return;
    }
    trace.info(s_099f803c, this);
    if (m_scaledDrawArea.count() && !query.m_isScrolling) {
        i = count;
        while (--i != -1) {
            if (!m_scaledDrawArea.contains(query.m_points[i].x(), query.m_points[i].y()))
                break;
        }
        if (i < 0) {
            if (isCentered && !m_isScrollingFinished && !m_notification && m_scale == query.m_scale) {
                trace.info(s_099f8068, this);
                m_drawArea.reset(query.m_scale, m_level);
                for (i = 0; i < count; i++)
                    m_drawArea.append(query.m_points[i]);
                m_drawArea.setCenter(query.m_center);
                trace.info(s_099f8010, query.m_center.x(), query.m_center.y());
                return;
            }
        }
        m_scaledDrawArea.m_points.resize(0, CScreenPoint());
        m_centeredArea.m_points.resize(0, CScreenPoint());
        m_allowedArea.m_points.resize(0, CScreenPoint());
    }
    int previous = count - 1;
    m_drawArea.reset(query.m_scale, m_level);
    for (i = 0; i < count; i++) {
        trace.info(s_099f809c, query.m_points[previous].x(), query.m_points[previous].y(), query.m_points[i].x(), query.m_points[i].y(), this);
        m_drawArea.append(query.m_points[i]);
        previous = i;
    }
    m_drawArea.setCenter(query.m_center);
    trace.info(s_099f8010, query.m_center.x(), query.m_center.y());
    int prefetchCount = query.m_prefetchPoints.count();
    previous = prefetchCount - 1;
    m_prefetchArea.reset(query.m_scale, m_level);
    if (!query.m_isScrolling && (abs(m_prefetchCenter.x() - query.m_center.x()) > PrefetchTolerance || abs(m_prefetchCenter.y() - query.m_center.y()) > PrefetchTolerance || m_scale != query.m_scale)) {
        for (i = 0; i < prefetchCount; i++) {
            trace.info(s_099f80d4, query.m_prefetchPoints[previous].x(), query.m_prefetchPoints[previous].y(), query.m_prefetchPoints[i].x(), query.m_prefetchPoints[i].y(), this);
            m_prefetchArea.append(query.m_prefetchPoints[i]);
            previous = i;
        }
        m_prefetchCenter = query.m_center;
    }
    m_prefetchArea.setCenter(query.m_center);
    trace.info(s_099f8110, query.m_center.x(), query.m_center.y());
    if (m_scale == query.m_scale && !m_isScrolling && !m_isPrefetching && !m_isScrollingFinished && !m_notification && m_prefetchArea.count()) {
        trace.info(s_099f8140, this);
        m_restartUpdate = 1;
        return;
    }
    m_scale = query.m_scale;
    restartUpdate();
    if (m_currentLayer.get())
        m_currentLayer->cancelUpdate();
    processPendingLayers(m_pendingLayers, m_currentPendingLayers, m_processedLayers);
}
