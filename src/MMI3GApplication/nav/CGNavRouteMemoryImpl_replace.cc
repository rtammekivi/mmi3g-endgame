/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CNavSegmentIdC1ERKS_=0x083397d6 _ZN13CNavSegmentIdC1Ei=0x083397f2 _ZN13CNavSegmentIdC1Ev=0x083397bc _ZN14CGNavRouteDataC1Ev=0x08156ef4 _ZN14CGNavRouteDataD1Ev=0x08153b84 _ZN18CGNavMetaDataEntryC1Ev=0x08151aa8 _ZN18CNavTrailSegmentIdC1ERKS_=0x081b034c _ZN18CNavTrailSegmentIdD1Ev=0x081b0388 _ZN19CGNavMetaDataStreamC1ERKS_=0x0807d454 _ZN19CGNavMetaDataStreamC1Ev=0x0807dd08 _ZN19CGNavMetaDataStreamD1Ev=0x0807d524 _ZN19CGNavMetaDataVectorC1Ev=0x08151ac0 _ZN19CGNavMetaDataVectorD1Ev=0x08152e78 _ZN20CGNavRouteDataVectorC1Ev=0x08156f44 _ZN20CGNavRouteDataVectorD1Ev=0x08153bc4 _ZN20CGNavRouteInfoVectorC1Ev=0x08153248 _ZN20CGNavRouteInfoVectorD1Ev=0x08153268 _ZN20CGNavRouteMemoryKeysC1Ev=0x08073e7c _ZN20CGNavRouteMemoryKeysD1Ev=0x0804d504 _ZN22CGNavRouteMemoryVectorC1Ev=0x08153ee0 _ZN22CGNavRouteMemoryVectorD1Ev=0x08153f00 _ZN25CGNavRouteMemoryContainerC1ERKS_=0x08158928 _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _ZN25CGNavTrailSegmentIdVectorC1Ev=0x08151a48 _ZN25CGNavTrailSegmentIdVectorD1Ev=0x08152e50 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavRouteMemoryImpl.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6db64");
extern const char s_Vector_size[] __asm__("s_093fe5a8");
extern const char s_mId[] __asm__("s_093fe5bc");
extern const char s_mRoute[] __asm__("s_093fe5c8");
extern const char s_mIconId[] __asm__("s_093fe5d8");
extern const char s_mTitle[] __asm__("s_093fe5e8");
extern const char s_mMetaData[] __asm__("s_093fe5f8");
extern const char s_mVisible[] __asm__("s_093fe608");
extern const char s_mIsTrail[] __asm__("s_093fe618");
extern const char s_mTrailSegId[] __asm__("s_093fe628");
extern const char s_mCreationTime[] __asm__("s_093fe63c");
extern const char s_mLastChangeTime[] __asm__("s_093fe654");
extern const char s_mLastAccessTime[] __asm__("s_093fe66c");
extern const char s_mChangeCount[] __asm__("s_093fe684");
extern const char s_mAccessCount[] __asm__("s_093fe698");
extern const char s_format_[] __asm__("s_093fe6ac");
extern const char s_format[] __asm__("s_093fee20");
extern const char s_requestRM_ReplaceRoutes_vector_size_of_replaced[] __asm__("s_093fee3c");
extern const char s_requestRM_ReplaceRoutes_addRoute_failed[] __asm__("s_093fee78");
extern const char s_not_enough_capacity_could_not_replace_routes[] __asm__("s_093feea8");

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

#define TRACE_NOTICE(args) \
    do { \
        if (trace.isEnabled(32)) \
            trace.notice args; \
    } while (0)

void CGNavRouteMemoryImpl::requestRM_ReplaceRoutes(const CGNavRouteDataVector &routes)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format, m_name.c_str()));
    if (trace.isEnabled(8)) {
        unsigned count = routes.count();
        TRACE_DEBUG((s_Vector_size, count));
        for (unsigned i = 0; i < count; i++) {
            TRACE_DEBUG((s_mId, routes[i].m_id));
            TRACE_DEBUG((s_mRoute, routes[i].m_route.toString().c_str()));
            TRACE_DEBUG((s_mIconId, routes[i].m_icon));
            TRACE_DEBUG((s_mTitle, routes[i].m_title.c_str()));
            TRACE_DEBUG((s_mMetaData, routes[i].m_metaData.count()));
            TRACE_DEBUG((s_mVisible, routes[i].m_isVisible));
            TRACE_DEBUG((s_mIsTrail, routes[i].m_isTrail));
            TRACE_DEBUG((s_mTrailSegId, routes[i].m_segmentId.toString().c_str()));
            TRACE_DEBUG((s_mCreationTime, routes[i].m_creationTime));
            TRACE_DEBUG((s_mLastChangeTime, routes[i].m_lastChangeTime));
            TRACE_DEBUG((s_mLastAccessTime, routes[i].m_lastAccessTime));
            TRACE_DEBUG((s_mChangeCount, routes[i].m_changeCount));
            TRACE_DEBUG((s_mAccessCount, routes[i].m_accessCount));
            TRACE_DEBUG((s_format_));
        }
    }
    int result = 1;
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_ReplaceRoutes);
        return;
    }
    m_lastCalled = LC_requestRM_ReplaceRoutes;
    unsigned count = routes.count();
    unsigned capacity = getCapacity();
    if (capacity >= count) {
        result = m_memory.removeAllRoutes();
        if (result == 0) {
            TRACE_DEBUG((s_requestRM_ReplaceRoutes_vector_size_of_replaced, count));
            for (unsigned i = 0; i < count; i++) {
                CGNavRouteMemoryContainer container;
                container.setId(routes[i].m_id);
                container.setRoute(routes[i].m_route);
                container.m_icon = routes[i].m_icon;
                container.setTitle(routes[i].m_title);
                container.m_metaData = routes[i].m_metaData;
                container.m_isVisible = routes[i].m_isVisible;
                container.m_isTrail = routes[i].m_isTrail;
                container.setSegmentId(routes[i].m_segmentId);
                container.m_creationTime = routes[i].m_creationTime;
                container.m_lastChangeTime = routes[i].m_lastChangeTime;
                container.m_lastAccessTime = routes[i].m_lastAccessTime;
                container.m_changeCount = routes[i].m_changeCount;
                container.m_accessCount = routes[i].m_accessCount;
                result = m_memory.addRoute(container, i);
                if (result == 1) {
                    TRACE_NOTICE((s_requestRM_ReplaceRoutes_addRoute_failed, container.m_id));
                    break;
                }
            }
            updateAttributes();
            updatePersistence();
        }
    } else {
        TRACE_NOTICE((s_not_enough_capacity_could_not_replace_routes, capacity));
    }
    RM_ReplaceRoutesResult(convertResult(result));
}
