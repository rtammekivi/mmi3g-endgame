/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerC1ERKS_=0x08158928 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _ZN13CNavSegmentIdC1Ev=0x083397bc _ZN13CNavSegmentIdC1Ei=0x083397f2 _ZN13CNavSegmentIdC1ERKS_=0x083397d6 _ZN22CGNavRouteMemoryVectorC1Ev=0x08153ee0 _ZN22CGNavRouteMemoryVectorD1Ev=0x08153f00 _ZN20CGNavRouteMemoryKeysC1Ev=0x08073e7c _ZN20CGNavRouteMemoryKeysD1Ev=0x0804d504 _ZN19CGNavMetaDataVectorC1Ev=0x08151ac0 _ZN19CGNavMetaDataVectorD1Ev=0x08152e78 _ZN18CGNavMetaDataEntryC1Ev=0x08151aa8 _ZN19CGNavMetaDataStreamC1Ev=0x0807dd08 _ZN19CGNavMetaDataStreamC1ERKS_=0x0807d454 _ZN19CGNavMetaDataStreamD1Ev=0x0807d524 _ZN20CGNavRouteDataVectorC1Ev=0x08156f44 _ZN20CGNavRouteDataVectorD1Ev=0x08153bc4 _ZN14CGNavRouteDataC1Ev=0x08156ef4 _ZN14CGNavRouteDataD1Ev=0x08153b84 _ZN20CGNavRouteInfoVectorC1Ev=0x08153248 _ZN20CGNavRouteInfoVectorD1Ev=0x08153268 _ZN25CGNavTrailSegmentIdVectorC1Ev=0x08151a48 _ZN25CGNavTrailSegmentIdVectorD1Ev=0x08152e50 _ZN18CNavTrailSegmentIdC1ERKS_=0x081b034c _ZN18CNavTrailSegmentIdD1Ev=0x081b0388 */
#include "CGNavRouteMemoryImpl.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6db64");
extern const char s_format[] __asm__("s_093fe374");
extern const char s_id[] __asm__("s_093fe390");
extern const char s_key[] __asm__("s_093fe398");
extern const char s_format_[] __asm__("s_093fe3a4");
extern const char s_format__[] __asm__("s_093fe3c4");
extern const char s_icon[] __asm__("s_093fe3dc");
extern const char s_visible[] __asm__("s_093fe3e8");
extern const char s_title[] __asm__("s_093fe3f8");
extern const char s_index[] __asm__("s_093fe404");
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
extern const char s_format___[] __asm__("s_093fe748");
extern const char s_format____[] __asm__("s_093fe76c");
extern const char s_format_____[] __asm__("s_093fe880");
extern const char s_format______[] __asm__("s_093fe8a0");
extern const char s_format_______[] __asm__("s_093feb6c");
extern const char s_format________[] __asm__("s_093feb8c");
extern const char s_format_________[] __asm__("s_093feba8");
extern const char s_value_size[] __asm__("s_093febc4");
extern const char s_format__________[] __asm__("s_093febd4");
extern const char s_visibllity_in_RouteMemory_is_always_set_to_false[] __asm__("s_093febf4");
extern const char s_format___________[] __asm__("s_093fec2c");
extern const char s_segid[] __asm__("s_093fec58");
extern const char s_format____________[] __asm__("s_093fec68");
extern const char s_format_____________[] __asm__("s_093fec84");
extern const char s_format______________[] __asm__("s_093feca4");
extern const char s_format_______________[] __asm__("s_093fecc0");
extern const char s_route[] __asm__("s_093fece4");
extern const char s_generateTitle[] __asm__("s_093fecf0");
extern const char s_format________________[] __asm__("s_093fed04");
extern const char s_format_________________[] __asm__("s_093fed34");
extern const char s_format__________________[] __asm__("s_093fed54");
extern const char s_fillRouteDataVector[] __asm__("s_093fed74");
extern const char s_format___________________[] __asm__("s_093fed90");
extern const char s_ids_size[] __asm__("s_093feda8");
extern const char s_vector_has_double_entries_route_ID_at_position[] __asm__("s_093fedb8");
extern const char s_wrong_route_ID_can_t_find_any_route[] __asm__("s_093fedf4");

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

void CGNavRouteMemoryImpl::requestRM_GetMetaData(const unsigned &id, const unsigned &key)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_key, key));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_GetMetaData);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_GetMetaData;
    CGNavMetaDataStream value;
    int result = m_memory.getMetaData(id, key, value);
    RM_GetMetaDataResult(id, key, value, convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_GetRouteStatistics(const unsigned &id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format_, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_GetRouteStatistics);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_GetRouteStatistics;
    long long creationTime;
    long long lastChangeTime;
    long long lastAccessTime;
    int changeCount;
    int accessCount;
    int result = m_memory.getRouteStatistics(id, creationTime, lastChangeTime, lastAccessTime, changeCount, accessCount);
    RM_GetRouteStatisticsResult(creationTime, lastChangeTime, lastAccessTime, changeCount, accessCount, convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestWP_AddTrail(const int &icon, const int &isVisible, const CHBString &title, const int &index)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format__, m_name.c_str()));
    TRACE_DEBUG((s_icon, icon));
    TRACE_DEBUG((s_visible, isVisible));
    TRACE_DEBUG((s_title, title.c_str()));
    TRACE_DEBUG((s_index, index));
    if (m_lastCalled != LC_Done) {
        sendRequestError(WP_AddTrail);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestWP_StoreTrail;
    m_icon = icon;
    m_isVisible = isVisible;
    m_title = title;
    int result = convertIndex(index, m_index);
    if (result == RM_OK && m_navDevCtrl) {
        m_navDevCtrl->requestWP_StoreTrail(navListenerOf(this), CNavSegmentId(0), 0, -1, 0);
    } else {
        RM_Result(m_index, CNavSegmentId(), convertResult(result));
        listenToTrailVector(1);
    }
}

void CGNavRouteMemoryImpl::requestRM_ReplaceRouteByTrail(const unsigned &id, const int &icon, const int &isVisible, const CHBString &title)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format___, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_icon, icon));
    TRACE_DEBUG((s_visible, isVisible));
    TRACE_DEBUG((s_title, title.c_str()));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_ReplaceRouteByTrail);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_ReplaceRouteByTrail;
    m_id = id;
    m_icon = icon;
    m_isVisible = isVisible;
    m_title = title;
    CGNavRouteMemoryContainer container;
    m_result = m_memory.getRoute(id, container);
    if (m_result == RM_OK) {
        if (container.m_isTrail) {
            m_lastCalled = LC_requestRM_ReplaceRouteByTrail_WasTrail;
            if (m_navDevCtrl)
                m_navDevCtrl->requestWP_RemoveTrail(navListenerOf(this), container.m_segmentId);
        } else {
            m_lastCalled = LC_requestRM_ReplaceRouteByTrail_WasRoute;
            if (m_navDevCtrl)
                m_navDevCtrl->requestWP_StoreTrail(navListenerOf(this), CNavSegmentId(0), 0, -1, 0);
        }
    } else {
        RM_Result(id, CNavSegmentId(), convertResult(m_result));
        listenToTrailVector(1);
    }
}

void CGNavRouteMemoryImpl::requestRM_GetRoute(const unsigned &id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format____, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_GetRoute);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_GetRoute;
    CGNavRouteMemoryContainer container;
    int result = m_memory.getRoute(id, container);
    RM_GetRouteResult(id, container.m_segmentId, container.m_route, container.m_icon, container.m_title, convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_GetMetaDataKeys(const unsigned &id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format_____, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_GetMetaDataKeys);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_GetMetaDataKeys;
    CGNavRouteMemoryKeys keys;
    int result = m_memory.getMetaDataKeys(id, keys);
    CGNavMetaDataVector entries;
    for (int i = 0; i < keys.count(); i++) {
        CGNavMetaDataEntry entry;
        entry.m_id = id;
        entry.m_key = keys[i];
        entries.append(entry);
    }
    RM_GetMetaDataListResult(entries, convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_GetAllMetaData(const unsigned &id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format______, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_GetAllMetaData);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_GetAllMetaData;
    CGNavRouteMemoryKeys keys;
    int result = m_memory.getMetaDataKeys(id, keys);
    CGNavMetaDataVector entries;
    if (result == RM_OK) {
        for (int i = 0; i < keys.count(); i++) {
            CGNavMetaDataStream value;
            result = m_memory.getMetaData(id, keys[i], value);
            if (result != RM_OK)
                break;
            CGNavMetaDataEntry entry;
            entry.m_id = id;
            entry.m_key = keys[i];
            entry.m_value = value;
            entries.append(entry);
        }
    }
    RM_GetMetaDataListResult(entries, convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_RemoveAllMetaData(const unsigned &id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format_______, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_RemoveAllMetaData);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_RemoveAllMetaData;
    int result = m_memory.removeAllMetaData(id);
    updatePersistence();
    RM_Result(id, CNavSegmentId(), convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_RemoveMetaData(const unsigned &id, const unsigned &key)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format________, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_key, key));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_RemoveMetaData);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_RemoveMetaData;
    int result = m_memory.removeMetaData(id, key);
    updatePersistence();
    RM_Result(id, CNavSegmentId(), convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_SetMetaData(const unsigned &id, const unsigned &key, const CGNavMetaDataStream &value)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format_________, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_key, key));
    TRACE_DEBUG((s_value_size, value.size()));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_SetMetaData);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_SetMetaData;
    int result = m_memory.setMetaData(id, key, value);
    updatePersistence();
    RM_Result(id, CNavSegmentId(), convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_SetRouteVisible(const unsigned &id, const int &isVisible)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format__________, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_visible, isVisible));
    TRACE_DEBUG((s_visibllity_in_RouteMemory_is_always_set_to_false));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_SetRouteVisible);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_SetRouteVisible;
    int result = m_memory.setRouteVisible(id, 0);
    updateAttributes();
    updatePersistence();
    if (result != RM_OK) {
        RM_Result(id, CNavSegmentId(), convertResult(result));
        listenToTrailVector(1);
        return;
    }
    CGNavRouteMemoryContainer container;
    result = m_memory.getRoute(id, container);
    if (result != RM_OK) {
        RM_Result(id, CNavSegmentId(), convertResult(result));
        listenToTrailVector(1);
        return;
    }
    if (container.m_isTrail) {
        TRACE_DEBUG((s_format___________, m_name.c_str()));
        TRACE_DEBUG((s_segid, container.m_segmentId.toString().c_str()));
        m_id = id;
        m_result = result;
        if (m_navDevCtrl)
            m_navDevCtrl->requestWP_TrailVisibility(navListenerOf(this), container.m_segmentId, isVisible ? 1 : 2);
    } else {
        RM_Result(id, CNavSegmentId(), convertResult(RM_OK));
        listenToTrailVector(1);
    }
}

void CGNavRouteMemoryImpl::requestRM_SetRouteTitle(const unsigned &id, const CHBString &title)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format____________, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_title, title.c_str()));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_SetRouteTitle);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_SetRouteTitle;
    int result = m_memory.setRouteTitle(id, title);
    updateAttributes();
    updatePersistence();
    RM_Result(id, CNavSegmentId(), convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_RemoveAllRoutes()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format_____________, m_name.c_str()));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_RemoveAllRoutes);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_RemoveAllRoutes;
    CGNavRouteMemoryVector routes;
    m_result = m_memory.getAllRoutes(routes);
    for (int i = 0; i < routes.count(); i++) {
        if (routes[i].m_isTrail)
            m_segmentIds.append(routes[i].m_segmentId);
    }
    m_result = m_memory.removeAllRoutes();
    updateAttributes();
    updatePersistence();
    if (m_segmentIds.count() > 0) {
        CNavSegmentId segmentId(m_segmentIds[0]);
        m_segmentIds.remove(0, 0);
        if (m_navDevCtrl)
            m_navDevCtrl->requestWP_RemoveTrail(navListenerOf(this), segmentId);
    } else {
        RM_Result(0, CNavSegmentId(), convertResult(m_result));
        listenToTrailVector(1);
    }
}

void CGNavRouteMemoryImpl::requestRM_RemoveRoute(const unsigned &id)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format______________, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_RemoveRoute);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_RemoveRoute;
    m_id = id;
    CGNavRouteMemoryContainer container;
    m_result = m_memory.getRoute(id, container);
    if (m_result == RM_OK) {
        m_result = m_memory.removeRoute(id);
        updateAttributes();
        updatePersistence();
        if (container.m_isTrail) {
            if (m_navDevCtrl)
                m_navDevCtrl->requestWP_RemoveTrail(navListenerOf(this), container.m_segmentId);
        } else {
            RM_Result(id, CNavSegmentId(), convertResult(m_result));
            listenToTrailVector(1);
        }
    } else {
        RM_Result(id, CNavSegmentId(), convertResult(m_result));
        listenToTrailVector(1);
    }
}

void CGNavRouteMemoryImpl::requestRM_ReplaceRouteByRoute(const unsigned &id, const CNavRoute &route, const int &icon, const int &isVisible, const CHBString &title, const int &generateTitle)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format_______________, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_route, route.toString().c_str()));
    TRACE_DEBUG((s_icon, icon));
    TRACE_DEBUG((s_visible, isVisible));
    TRACE_DEBUG((s_title, title.c_str()));
    TRACE_DEBUG((s_generateTitle, generateTitle));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_ReplaceRouteByRoute);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_ReplaceRouteByRoute;
    m_id = id;
    CGNavRouteMemoryContainer container;
    m_result = m_memory.getRoute(id, container);
    if (m_result == RM_OK) {
        m_result = m_memory.addRoute(id, route, icon, isVisible, 0, title, generateTitle);
        updateAttributes();
        updatePersistence();
        if (container.m_isTrail) {
            if (m_navDevCtrl)
                m_navDevCtrl->requestWP_RemoveTrail(navListenerOf(this), container.m_segmentId);
        } else {
            RM_Result(id, CNavSegmentId(), convertResult(m_result));
            listenToTrailVector(1);
        }
    } else {
        RM_Result(id, CNavSegmentId(), convertResult(m_result));
        listenToTrailVector(1);
    }
}

void CGNavRouteMemoryImpl::requestRM_AddRoute(const CNavRoute &route, const int &icon, const int &isVisible, const CHBString &title, const int &generateTitle, const int &index)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format________________, m_name.c_str()));
    TRACE_DEBUG((s_route, route.toString().c_str()));
    TRACE_DEBUG((s_icon, icon));
    TRACE_DEBUG((s_visible, isVisible));
    TRACE_DEBUG((s_title, title.c_str()));
    TRACE_DEBUG((s_generateTitle, generateTitle));
    TRACE_DEBUG((s_index, index));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_AddRoute);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_AddRoute;
    unsigned newIndex;
    int result = convertIndex(index, newIndex);
    if (result == RM_OK) {
        result = m_memory.addRoute(route, icon, isVisible, 0, title, generateTitle, newIndex);
        updateAttributes();
        updatePersistence();
    }
    RM_Result(newIndex, CNavSegmentId(), convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_GetMetaDataExist(const unsigned &key)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format_________________, m_name.c_str()));
    TRACE_DEBUG((s_key, key));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_GetMetaDataExist);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_GetMetaDataExist;
    CGNavMetaDataVector entries;
    CGNavRouteMemoryVector routes;
    int result = m_memory.getAllRoutes(routes);
    if (result == RM_OK) {
        for (int i = 0; i < routes.count(); i++) {
            const CGNavRouteMemoryContainer &container = routes[i];
            int index = container.m_metaData.find(key);
            if (index != -1) {
                CGNavMetaDataStream value(container.m_metaData.valueAt(index));
                CGNavMetaDataEntry entry;
                entry.m_id = container.m_id;
                entry.m_key = key;
                entry.m_value = value;
                entries.append(entry);
            }
        }
    }
    RM_GetMetaDataListResult(entries, convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::requestRM_GetMetaDataMatch(const unsigned &key, const CGNavMetaDataStream &value)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format__________________, m_name.c_str()));
    TRACE_DEBUG((s_key, key));
    TRACE_DEBUG((s_value_size, value.size()));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_GetMetaDataMatch);
        return;
    }
    listenToTrailVector(0);
    m_lastCalled = LC_requestRM_GetMetaDataMatch;
    CGNavMetaDataVector entries;
    CGNavRouteMemoryVector routes;
    int result = m_memory.getAllRoutes(routes);
    if (result == RM_OK) {
        for (int i = 0; i < routes.count(); i++) {
            const CGNavRouteMemoryContainer &container = routes[i];
            int index = container.m_metaData.find(key);
            if (index != -1) {
                CGNavMetaDataStream found(container.m_metaData.valueAt(index));
                if (found == value) {
                    CGNavMetaDataEntry entry;
                    entry.m_id = container.m_id;
                    entry.m_key = key;
                    entry.m_value = found;
                    entries.append(entry);
                }
            }
        }
    }
    RM_GetMetaDataListResult(entries, convertResult(result));
    listenToTrailVector(1);
}

void CGNavRouteMemoryImpl::fillRouteDataVector(CGNavRouteDataVector &routes, const CGNavRouteMemoryContainer &container)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_fillRouteDataVector));
    TRACE_DEBUG((s_mId, container.m_id));
    TRACE_DEBUG((s_mRoute, container.m_route.toString().c_str()));
    TRACE_DEBUG((s_mIconId, container.m_icon));
    TRACE_DEBUG((s_mTitle, container.m_title.c_str()));
    TRACE_DEBUG((s_mMetaData, container.m_metaData.count()));
    TRACE_DEBUG((s_mVisible, container.m_isVisible));
    TRACE_DEBUG((s_mIsTrail, container.m_isTrail));
    TRACE_DEBUG((s_mTrailSegId, container.m_segmentId.toString().c_str()));
    TRACE_DEBUG((s_mCreationTime, container.m_creationTime));
    TRACE_DEBUG((s_mLastChangeTime, container.m_lastChangeTime));
    TRACE_DEBUG((s_mLastAccessTime, container.m_lastAccessTime));
    TRACE_DEBUG((s_mChangeCount, container.m_changeCount));
    TRACE_DEBUG((s_mAccessCount, container.m_accessCount));
    CGNavRouteData route;
    route.m_id = container.m_id;
    route.m_route = container.m_route;
    route.m_icon = container.m_icon;
    route.m_title = container.m_title;
    route.m_metaData = container.m_metaData;
    route.m_isVisible = container.m_isVisible;
    route.m_isTrail = container.m_isTrail;
    route.m_segmentId = container.m_segmentId;
    route.m_creationTime = container.m_creationTime;
    route.m_lastChangeTime = container.m_lastChangeTime;
    route.m_lastAccessTime = container.m_lastAccessTime;
    route.m_changeCount = container.m_changeCount;
    route.m_accessCount = container.m_accessCount;
    routes.append(route);
}

void CGNavRouteMemoryImpl::requestRM_GetRoutes(const CGNavRouteMemoryKeys &ids)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format___________________, m_name.c_str()));
    unsigned count = ids.count();
    TRACE_DEBUG((s_ids_size, count));
    if (m_lastCalled != LC_Done) {
        sendRequestError(RM_GetRoutes);
        return;
    }
    m_lastCalled = LC_requestRM_GetRoutes;
    CGNavRouteDataVector routes;
    CGNavRouteMemoryVector containers;
    int result;
    if (count == 0) {
        result = m_memory.getAllRoutes(containers);
        if (result == RM_OK) {
            for (int i = 0; i < containers.count(); i++)
                fillRouteDataVector(routes, containers[i]);
        }
    } else {
        unsigned count = ids.count();
        unsigned i = 0;
        result = RM_OK;
        for (; i < count; i++) {
            for (unsigned j = i + 1; j < count; j++) {
                if (ids[i] == ids[j]) {
                    if (trace.isEnabled(32))
                        trace.notice(s_vector_has_double_entries_route_ID_at_position, ids[j], i);
                    result = RM_FAILED;
                    i = count;
                    break;
                }
            }
        }
        if (result != RM_FAILED) {
            for (unsigned i = 0; i < count; i++) {
                CGNavRouteMemoryContainer container;
                result = m_memory.getRoute(ids[i], container);
                if (result != RM_OK) {
                    if (trace.isEnabled(32))
                        trace.notice(s_wrong_route_ID_can_t_find_any_route, ids[i]);
                    break;
                }
                fillRouteDataVector(routes, container);
            }
        }
    }
    RM_GetRoutesResult(convertResult(result), routes);
}
