/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZZN20CGNavRouteMemoryImpl15convertPositionERK10CNavGeoPosE5point=0x09a6dba0 _ZGVZN20CGNavRouteMemoryImpl15convertPositionERK10CNavGeoPosE5point=0x09a6db84 atexit=0x0804bfac __tcf_0=0x08152230 _ZN17CNavLocationEntryC1Ev=0x08340884 _ZN17CNavLocationEntryD1Ev=0x08340920 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN19CNavLocationDetailsC1Ev=0x08345418 _ZN19CNavLocationDetailsD1Ev=0x08112304 _ZN14CNavRoutePointC1Ev=0x0833f6c0 _ZN14CNavRoutePointD1Ev=0x0833f620 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerC1ERKS_=0x08158928 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _ZN13CNavSegmentIdC1Ev=0x083397bc _ZN13CNavSegmentIdC1Ei=0x083397f2 _ZN13CNavSegmentIdC1ERKS_=0x083397d6 _ZN22CGNavRouteMemoryVectorC1Ev=0x08153ee0 _ZN22CGNavRouteMemoryVectorD1Ev=0x08153f00 _ZN20CGNavRouteMemoryKeysC1Ev=0x08073e7c _ZN20CGNavRouteMemoryKeysD1Ev=0x0804d504 _ZN19CGNavMetaDataVectorC1Ev=0x08151ac0 _ZN19CGNavMetaDataVectorD1Ev=0x08152e78 _ZN18CGNavMetaDataEntryC1Ev=0x08151aa8 _ZN19CGNavMetaDataStreamC1Ev=0x0807dd08 _ZN19CGNavMetaDataStreamC1ERKS_=0x0807d454 _ZN19CGNavMetaDataStreamD1Ev=0x0807d524 _ZN20CGNavRouteDataVectorC1Ev=0x08156f44 _ZN20CGNavRouteDataVectorD1Ev=0x08153bc4 _ZN14CGNavRouteDataC1Ev=0x08156ef4 _ZN14CGNavRouteDataD1Ev=0x08153b84 _ZN20CGNavRouteInfoVectorC1Ev=0x08153248 _ZN20CGNavRouteInfoVectorD1Ev=0x08153268 _ZN25CGNavTrailSegmentIdVectorC1Ev=0x08151a48 _ZN25CGNavTrailSegmentIdVectorD1Ev=0x08152e50 _ZN18CNavTrailSegmentIdC1ERKS_=0x081b034c _ZN18CNavTrailSegmentIdD1Ev=0x081b0388 */
#include "CGNavRouteMemoryImpl.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6db70");
extern const char s_RMTypes_OK[] __asm__("s_093fdb98");
extern const char s_RMTypes_FULL[] __asm__("s_093fdba4");
extern const char s_RMTypes_ROUTE_NOT_FOUND[] __asm__("s_093fdbb4");
extern const char s_RMTypes_METADATA_NOT_FOUND[] __asm__("s_093fdbd0");
extern const char s_RMTypes_OK_BUT_NOT_PERSISTENT[] __asm__("s_093fdbec");
extern const char s_RMTypes_ALREADY_EXIST[] __asm__("s_093fdc0c");
extern const char s_RMTypes_FAILED[] __asm__("s_093fdc24");
extern const char s_unknown[] __asm__("s_093fdc34");
extern const char s_CGNavRouteMemoryImpl_convertIndex[] __asm__("s_093fdc40");
extern const char s_pIndexFrom[] __asm__("s_093fdc68");
extern const char s_pIndexTo[] __asm__("s_093fdc7c");
extern const char s_rc[] __asm__("s_093fdc90");
extern const char s_pIndexTo_[] __asm__("s_093fdc9c");
extern const char s_pIndexTo__[] __asm__("s_093fdcac");
extern const char s_rc_SGNavRouteMemory_RM_Failed[] __asm__("s_093fdcc0");
extern const char s_RM_Ok[] __asm__("s_093fdce4");
extern const char s_RM_Failed[] __asm__("s_093fdcec");
extern const char s_RM_Full[] __asm__("s_093fdcf8");
extern const char s_RM_RouteNotFound[] __asm__("s_093fdd00");
extern const char s_RM_MetaDataNotFound[] __asm__("s_093fdd14");
extern const char s_RM_OkButNotPersistent[] __asm__("s_093fdd28");
extern const char s_RM_AlreadyExist[] __asm__("s_093fdd40");
extern const char s_listenToTrailVector[] __asm__("s_093fde9c");
extern const char s_LC_UNDEFINED[] __asm__("s_093fdeb4");
extern const char s_LC_Startup[] __asm__("s_093fdec4");
extern const char s_LC_Done[] __asm__("s_093fded0");
extern const char s_LC_requestRM_AddRoute[] __asm__("s_093fded8");
extern const char s_LC_requestRM_GetRoute[] __asm__("s_093fdef0");
extern const char s_LC_requestWP_StoreTrail[] __asm__("s_093fdf08");
extern const char s_LC_requestRM_ReplaceRouteByRoute[] __asm__("s_093fdf20");
extern const char s_LC_requestRM_ReplaceRouteByTrail[] __asm__("s_093fdf44");
extern const char s_LC_requestRM_ReplaceRouteByTrail_WasTrail[] __asm__("s_093fdf68");
extern const char s_LC_requestRM_ReplaceRouteByTrail_WasRoute[] __asm__("s_093fdf94");
extern const char s_LC_requestRM_RemoveRoute[] __asm__("s_093fdfc0");
extern const char s_LC_requestRM_RemoveAllRoutes[] __asm__("s_093fdfdc");
extern const char s_LC_requestRM_SetRouteTitle[] __asm__("s_093fdffc");
extern const char s_LC_requestRM_GetRouteStatistics[] __asm__("s_093fe018");
extern const char s_LC_requestRM_SetMetaData[] __asm__("s_093fe038");
extern const char s_LC_requestRM_GetMetaData[] __asm__("s_093fe054");
extern const char s_LC_requestRM_GetAllMetaData[] __asm__("s_093fe070");
extern const char s_LC_requestRM_GetMetaDataKeys[] __asm__("s_093fe08c");
extern const char s_LC_requestRM_GetMetaDataMatch[] __asm__("s_093fe0ac");
extern const char s_LC_requestRM_GetMetaDataExist[] __asm__("s_093fe0cc");
extern const char s_LC_requestRM_RemoveMetaData[] __asm__("s_093fe0ec");
extern const char s_LC_requestRM_RemoveAllMetaData[] __asm__("s_093fe108");
extern const char s_LC_NavDevCtrl_ProcessEvent_WP_TRAILVECTOR[] __asm__("s_093fe128");
extern const char s_LC_requestRM_SetRouteVisible[] __asm__("s_093fe154");
extern const char s_LC_requestRM_GetRoutes[] __asm__("s_093fe174");
extern const char s_LC_requestRM_ReplaceRoutes[] __asm__("s_093fe18c");
extern const char s_LAST_CALLED_unknown[] __asm__("s_093fe1a8");
extern const char s_RouteInfoVector_is_invalid_update_with_valid_dat[] __asm__("s_093fe474");
extern const char s_RouteInfoVector_size_differs_set_new_data[] __asm__("s_093fe4ac");
extern const char s_RouteInfoVector_size_equals_check_data[] __asm__("s_093fe4dc");
extern const char s_RouteInfoVector_data_differs_Set_new_data[] __asm__("s_093fe508");
extern const char s_RouteInfoVector_data_doesn_t_differ_No_new_Data[] __asm__("s_093fe538");
extern const char s_format[] __asm__("s_093fe6c0");
extern const char s_rldVec_size[] __asm__("s_093fe6dc");
extern const char s_deleteIfTrailNotExist[] __asm__("s_093fe6f4");
extern const char s_Trail_in_RouteMemory_not_found_removeRoute[] __asm__("s_093fe714");
extern const char s_registerTrailSegIds[] __asm__("s_093fe784");
extern const char s_segid[] __asm__("s_093fe7a0");
extern const char s_SGNav_WP_TRAILVECTOR[] __asm__("s_093fe7c8");
extern const char s_Trail_SegIds_in_NavCore[] __asm__("s_093fe7fc");
extern const char s_format_[] __asm__("s_093fe818");
extern const char s_Trail_SegIds_in_RouteMemory[] __asm__("s_093fe824");
extern const char s_fileID[] __asm__("s_093fe844");
extern const char s_EVENT_DATA_READ[] __asm__("s_093fe860");
extern const char s_addRoute[] __asm__("s_093fe870");
extern const char s_CGNavRouteMemoryImpl_NavDevCtrl_ProcessEvent_WP[] __asm__("s_093fe8c8");
extern const char s_LC_NavDevCtrl_ProcessEvent_WP_TRAILVECTOR_[] __asm__("s_093fe900");
extern const char s_mNavDevCtrl_requestWP_RemoveTrail_id[] __asm__("s_093fe930");
extern const char s_LC_requestRM_RemoveAllRoutes_[] __asm__("s_093fe960");
extern const char s_LC_requestRM_RemoveRoute_[] __asm__("s_093fe984");
extern const char s_LC_requestWP_StoreTrail_[] __asm__("s_093fe9a4");
extern const char s_mRouteMemory_addRoute_rmc_index[] __asm__("s_093fe9c4");
extern const char s_LC_requestRM_ReplaceRouteByRoute_[] __asm__("s_093fe9f8");
extern const char s_LC_requestRM_ReplaceRouteByTrail_WasRoute_[] __asm__("s_093fea20");
extern const char s_mRouteMemory_setRoute_mTempId_rmc[] __asm__("s_093fea50");
extern const char s_LC_requestRM_ReplaceRouteByTrail_WasTrail_[] __asm__("s_093fea80");
extern const char s_mNavDevCtrl_requestWP_StoreTrail[] __asm__("s_093feab0");
extern const char s_LC_requestRM_SetRouteVisible_[] __asm__("s_093fead8");
extern const char s_default[] __asm__("s_093feafc");
extern const char s_SGNav[] __asm__("s_093feb0c");
extern const char s_SGNav_UPD_ID_WP_TrailVector[] __asm__("s_093feb28");
extern const char s_SGNav_UPD_ID_responseWP_Result[] __asm__("s_093feb48");

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

CHBString CGNavRouteMemoryImpl::resultName(int result) const
{
    switch (result) {
    case RM_OK:
        return s_RMTypes_OK;
    case RM_FULL:
        return s_RMTypes_FULL;
    case RM_ROUTE_NOT_FOUND:
        return s_RMTypes_ROUTE_NOT_FOUND;
    case RM_METADATA_NOT_FOUND:
        return s_RMTypes_METADATA_NOT_FOUND;
    case RM_OK_BUT_NOT_PERSISTENT:
        return s_RMTypes_OK_BUT_NOT_PERSISTENT;
    case RM_ALREADY_EXIST:
        return s_RMTypes_ALREADY_EXIST;
    case RM_FAILED:
        return s_RMTypes_FAILED;
    }
    CHBString text;
    text.format(s_unknown, result);
    return text;
}

int CGNavRouteMemoryImpl::convertIndex(int from, unsigned &to)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_CGNavRouteMemoryImpl_convertIndex));
    TRACE_DEBUG((s_pIndexFrom, from));
    if (m_config->getStorageMode() == RM_SORTED || from >= 0) {
        to = from;
        TRACE_DEBUG((s_pIndexTo, to));
        TRACE_DEBUG((s_rc, resultName(RM_OK).c_str()));
        return RM_OK;
    }
    int size = 0;
    if (m_memory.size(size) == RM_OK && size >= 0) {
        to = size;
        TRACE_DEBUG((s_pIndexTo_, size));
        TRACE_DEBUG((s_rc, resultName(RM_OK).c_str()));
        return RM_OK;
    }
    TRACE_DEBUG((s_pIndexTo__, to));
    TRACE_DEBUG((s_rc_SGNavRouteMemory_RM_Failed));
    return RM_FAILED;
}

int CGNavRouteMemoryImpl::convertResult(int result) const
{
    switch (result) {
    case RM_OK:
        return RM_OK;
    case RM_FULL:
        return RM_FULL;
    case RM_ROUTE_NOT_FOUND:
        return RM_ROUTE_NOT_FOUND;
    case RM_METADATA_NOT_FOUND:
        return RM_METADATA_NOT_FOUND;
    case RM_OK_BUT_NOT_PERSISTENT:
        return RM_OK_BUT_NOT_PERSISTENT;
    case RM_ALREADY_EXIST:
        return RM_ALREADY_EXIST;
    default:
        return RM_FAILED;
    }
}

CHBString CGNavRouteMemoryImpl::responseName(int result) const
{
    switch (result) {
    case RM_OK:
        return s_RM_Ok;
    case RM_FAILED:
        return s_RM_Failed;
    case RM_FULL:
        return s_RM_Full;
    case RM_ROUTE_NOT_FOUND:
        return s_RM_RouteNotFound;
    case RM_METADATA_NOT_FOUND:
        return s_RM_MetaDataNotFound;
    case RM_OK_BUT_NOT_PERSISTENT:
        return s_RM_OkButNotPersistent;
    case RM_ALREADY_EXIST:
        return s_RM_AlreadyExist;
    }
    CHBString text;
    text.format(s_unknown, result);
    return text;
}

void CGNavRouteMemoryImpl::listenToTrailVector(int isListening)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_listenToTrailVector, isListening));
    if (isListening) {
        if (m_navDevCtrl)
            m_navDevCtrl->requestNotification(0xc000002d, navListenerOf(this));
    } else {
        if (m_navDevCtrl)
            m_navDevCtrl->cancelNotification(0xc000002d, navListenerOf(this));
    }
}

CHBString CGNavRouteMemoryImpl::lastCalledName(int lastCalled) const
{
    switch (lastCalled) {
    case LC_UNDEFINED:
        return s_LC_UNDEFINED;
    case LC_Startup:
        return s_LC_Startup;
    case LC_Done:
        return s_LC_Done;
    case LC_requestRM_AddRoute:
        return s_LC_requestRM_AddRoute;
    case LC_requestRM_GetRoute:
        return s_LC_requestRM_GetRoute;
    case LC_requestWP_StoreTrail:
        return s_LC_requestWP_StoreTrail;
    case LC_requestRM_ReplaceRouteByRoute:
        return s_LC_requestRM_ReplaceRouteByRoute;
    case LC_requestRM_ReplaceRouteByTrail:
        return s_LC_requestRM_ReplaceRouteByTrail;
    case LC_requestRM_ReplaceRouteByTrail_WasTrail:
        return s_LC_requestRM_ReplaceRouteByTrail_WasTrail;
    case LC_requestRM_ReplaceRouteByTrail_WasRoute:
        return s_LC_requestRM_ReplaceRouteByTrail_WasRoute;
    case LC_requestRM_RemoveRoute:
        return s_LC_requestRM_RemoveRoute;
    case LC_requestRM_RemoveAllRoutes:
        return s_LC_requestRM_RemoveAllRoutes;
    case LC_requestRM_SetRouteTitle:
        return s_LC_requestRM_SetRouteTitle;
    case LC_requestRM_GetRouteStatistics:
        return s_LC_requestRM_GetRouteStatistics;
    case LC_requestRM_SetMetaData:
        return s_LC_requestRM_SetMetaData;
    case LC_requestRM_GetMetaData:
        return s_LC_requestRM_GetMetaData;
    case LC_requestRM_GetAllMetaData:
        return s_LC_requestRM_GetAllMetaData;
    case LC_requestRM_GetMetaDataKeys:
        return s_LC_requestRM_GetMetaDataKeys;
    case LC_requestRM_GetMetaDataMatch:
        return s_LC_requestRM_GetMetaDataMatch;
    case LC_requestRM_GetMetaDataExist:
        return s_LC_requestRM_GetMetaDataExist;
    case LC_requestRM_RemoveMetaData:
        return s_LC_requestRM_RemoveMetaData;
    case LC_requestRM_RemoveAllMetaData:
        return s_LC_requestRM_RemoveAllMetaData;
    case LC_NavDevCtrl_ProcessEvent_WP_TRAILVECTOR:
        return s_LC_NavDevCtrl_ProcessEvent_WP_TRAILVECTOR;
    case LC_requestRM_SetRouteVisible:
        return s_LC_requestRM_SetRouteVisible;
    case LC_requestRM_GetRoutes:
        return s_LC_requestRM_GetRoutes;
    case LC_requestRM_ReplaceRoutes:
        return s_LC_requestRM_ReplaceRoutes;
    }
    return s_LAST_CALLED_unknown;
}

void CGNavRouteMemoryImpl::updateCapacity()
{
    CHBTrace trace(&s_trace);
    if (!isCapacityValid()) {
        int value;
        if (m_memory.capacity(value) == RM_OK)
            setCapacity(value);
        else
            sendRequestError(RM_Capacity);
    } else {
        int value = 0;
        if (m_memory.capacity(value) == RM_OK) {
            if (value != getCapacity())
                setCapacity(value);
        } else {
            sendRequestError(RM_Capacity);
        }
    }
}

void CGNavRouteMemoryImpl::updateSize()
{
    CHBTrace trace(&s_trace);
    if (!isSizeValid()) {
        int value;
        if (m_memory.size(value) == RM_OK)
            setSize(value);
        else
            sendRequestError(RM_Size);
    } else {
        int value = 0;
        if (m_memory.size(value) == RM_OK) {
            if (value != getSize())
                setSize(value);
        } else {
            sendRequestError(RM_Size);
        }
    }
}

void CGNavRouteMemoryImpl::updateRouteInfoVector()
{
    CHBTrace trace(&s_trace);
    CGNavRouteInfoVector infos;
    int result = m_memory.getRouteInfo(infos);
    if (!isRouteInfoVectorValid()) {
        TRACE_DEBUG((s_RouteInfoVector_is_invalid_update_with_valid_dat));
        setRouteInfoVector(infos);
    } else if (result == RM_OK) {
        CGNavRouteInfoVector &current = getRouteInfoVector();
        TRACE_DEBUG((s_RouteInfoVector_is_invalid_update_with_valid_dat));
        if (current.count() != infos.count()) {
            TRACE_DEBUG((s_RouteInfoVector_size_differs_set_new_data));
            setRouteInfoVector(infos);
        } else {
            TRACE_DEBUG((s_RouteInfoVector_size_equals_check_data));
            for (int i = 0; i < current.count(); i++) {
                if (!(current[i].m_id == infos[i].m_id && current[i].m_title == infos[i].m_title && current[i].m_icon == infos[i].m_icon && current[i].m_size == infos[i].m_size && current[i].m_hasDisplayText == infos[i].m_hasDisplayText && current[i].m_isFromMemory == infos[i].m_isFromMemory && current[i].m_isTrail == infos[i].m_isTrail)) {
                    TRACE_DEBUG((s_RouteInfoVector_data_differs_Set_new_data));
                    setRouteInfoVector(infos);
                    break;
                }
            }
            TRACE_DEBUG((s_RouteInfoVector_data_doesn_t_differ_No_new_Data));
        }
    } else {
        sendRequestError(RM_RouteInfoVector);
    }
}

void CGNavRouteMemoryImpl::updateRoutes(CGNavRouteMemoryVector &routes, const CNavTrailVector &trails, int deleteIfTrailNotExist)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format, m_name.c_str()));
    TRACE_DEBUG((s_rldVec_size, trails.count()));
    TRACE_DEBUG((s_deleteIfTrailNotExist, deleteIfTrailNotExist));
    for (int i = 0; i < routes.count(); i++) {
        if (!routes[i].m_isTrail)
            continue;
        CNavTrailSegmentId segmentId(convertSegmentId(routes[i].m_segmentId));
        bool isFound = false;
        for (int j = 0; j < trails.count(); j++) {
            const CNavTrail &trail = trails[j];
            if (trail.m_segmentId == segmentId) {
                CGNavRouteMemoryContainer container(routes[i]);
                container.m_route.removePoints();
                container.m_route.insertDestination(0, convertPosition(trail.m_end));
                container.m_route.insertDestination(0, convertPosition(trail.m_start));
                m_memory.setRoute(routes[i].m_id, container);
                isFound = true;
                break;
            }
        }
        if (!isFound && deleteIfTrailNotExist) {
            TRACE_DEBUG((s_Trail_in_RouteMemory_not_found_removeRoute, routes[i].m_id));
            m_memory.removeRoute(routes[i].m_id);
        }
    }
}

void CGNavRouteMemoryImpl::registerTrailSegIds()
{
    CHBTrace trace(&s_trace);
    if (m_isStarted && isRouteInfoVectorValid()) {
        CGNavRouteInfoVector &infos = getRouteInfoVector();
        CGNavTrailSegmentIdVector segmentIds;
        TRACE_DEBUG((s_registerTrailSegIds));
        for (int i = 0; i < infos.count(); i++) {
            const CGNavRouteInfo &info = infos[i];
            if (info.m_isTrail) {
                segmentIds.append(info.m_segmentId);
                TRACE_DEBUG((s_segid, i, info.m_segmentId.toString().c_str()));
            }
        }
    }
}

void CGNavRouteMemoryImpl::processTrailVector()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_SGNav_WP_TRAILVECTOR, m_name.c_str()));
    m_lastCalled = LC_NavDevCtrl_ProcessEvent_WP_TRAILVECTOR;
    int state;
    const CNavTrailVector &trails = m_navDevCtrl->getWP_TrailVector(state);
    CGNavRouteMemoryVector routes;
    int result = m_memory.getAllRoutes(routes);
    if ((state == NAV_STATE_VALID) & (result == RM_OK)) {
        TRACE_DEBUG((s_Trail_SegIds_in_NavCore));
        for (int i = 0; i < trails.count(); i++) {
            CHBString text;
            trails[i].m_segmentId.toString(text);
            TRACE_DEBUG((s_format_, text.c_str()));
        }
        TRACE_DEBUG((s_Trail_SegIds_in_RouteMemory));
        for (int i = 0; i < routes.count(); i++) {
            if (routes[i].m_isTrail)
                TRACE_DEBUG((s_format_, routes[i].m_segmentId.toString().c_str()));
        }
        updateRoutes(routes, trails, m_deleteIfTrailNotExist);
        m_deleteIfTrailNotExist = 0;
    }
    setIsOperable(1);
    updateAttributes();
    m_lastCalled = LC_Done;
}

void CGNavRouteMemoryImpl::processPersistenceEvent(int fileID, int event)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_fileID, m_name.c_str(), fileID));
    if (event == 0) {
        trace.info(s_EVENT_DATA_READ);
        m_memory.removeAllRoutes();
        for (int i = 0; i < m_persistentRoutes.count(); i++) {
            TRACE_DEBUG((s_addRoute, m_persistentRoutes[i].toString().c_str()));
            m_memory.addRoute(m_persistentRoutes[i], (unsigned &)i);
        }
        m_deleteIfTrailNotExist = 1;
        m_lastCalled = LC_Done;
        if (m_navDevCtrl) {
            listenToTrailVector(1);
        } else {
            setIsOperable(1);
            updateAttributes();
            m_lastCalled = LC_Done;
        }
    } else if (event == 1) {
        setIsPersistent(0);
    }
}

void CGNavRouteMemoryImpl::processEvent(const CSGNavAppNotificationEvent &event)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_SGNav, m_name.c_str()));
    switch (event.m_id) {
    case 0xc000002d:
        TRACE_DEBUG((s_SGNav_UPD_ID_WP_TrailVector));
        processTrailVector();
        break;
    case 0x80000015:
        TRACE_DEBUG((s_SGNav_UPD_ID_responseWP_Result));
        processTrailResult();
        break;
    }
}

void CGNavRouteMemoryImpl::processTrailResult()
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_CGNavRouteMemoryImpl_NavDevCtrl_ProcessEvent_WP));
    switch (m_lastCalled) {
    case LC_NavDevCtrl_ProcessEvent_WP_TRAILVECTOR:
        TRACE_DEBUG((s_LC_NavDevCtrl_ProcessEvent_WP_TRAILVECTOR_));
        if (m_segmentIds.count() > 0) {
            CNavSegmentId segmentId(m_segmentIds[0]);
            m_segmentIds.remove(0, 0);
            TRACE_DEBUG((s_mNavDevCtrl_requestWP_RemoveTrail_id, segmentId.toString().c_str()));
            if (m_navDevCtrl)
                m_navDevCtrl->requestWP_RemoveTrail(navListenerOf(this), segmentId);
        } else {
            m_lastCalled = LC_Done;
            setIsOperable(1);
            updateAttributes();
        }
        break;
    case LC_requestRM_RemoveAllRoutes:
        TRACE_DEBUG((s_LC_requestRM_RemoveAllRoutes_));
        if (m_segmentIds.count() > 0) {
            CNavSegmentId segmentId(m_segmentIds[0]);
            m_segmentIds.remove(0, 0);
            TRACE_DEBUG((s_mNavDevCtrl_requestWP_RemoveTrail_id, segmentId.toString().c_str()));
            if (m_navDevCtrl)
                m_navDevCtrl->requestWP_RemoveTrail(navListenerOf(this), segmentId);
        } else {
            m_lastCalled = LC_Done;
            RM_Result(0, CNavSegmentId(), convertResult(m_result));
            listenToTrailVector(1);
        }
        break;
    case LC_requestRM_RemoveRoute:
        TRACE_DEBUG((s_LC_requestRM_RemoveRoute_));
        m_lastCalled = LC_Done;
        RM_Result(m_id, CNavSegmentId(), convertResult(m_result));
        listenToTrailVector(1);
        break;
    case LC_requestWP_StoreTrail: {
        TRACE_DEBUG((s_LC_requestWP_StoreTrail_));
        CGNavRouteMemoryContainer container;
        container.m_icon = m_icon;
        container.m_title = m_title;
        container.m_isVisible = m_isVisible;
        container.m_isTrail = 1;
        if (m_navDevCtrl)
            container.m_segmentId = m_navDevCtrl->getWP_SegmentId();
        else
            container.m_segmentId = CNavSegmentId(0);
        TRACE_DEBUG((s_mRouteMemory_addRoute_rmc_index, container.toString().c_str(), m_index));
        int result = m_memory.addRoute(container, m_index);
        updateAttributes();
        updatePersistence();
        m_lastCalled = LC_Done;
        RM_Result(m_index, container.m_segmentId, convertResult(result));
        listenToTrailVector(1);
        break;
    }
    case LC_requestRM_ReplaceRouteByRoute:
        TRACE_DEBUG((s_LC_requestRM_ReplaceRouteByRoute_));
        m_lastCalled = LC_Done;
        RM_Result(m_id, CNavSegmentId(), convertResult(m_result));
        listenToTrailVector(1);
        break;
    case LC_requestRM_ReplaceRouteByTrail_WasRoute: {
        TRACE_DEBUG((s_LC_requestRM_ReplaceRouteByTrail_WasRoute_));
        CGNavRouteMemoryContainer container;
        container.m_icon = m_icon;
        container.m_title = m_title;
        container.m_isVisible = m_isVisible;
        container.m_isTrail = 1;
        if (m_navDevCtrl)
            container.m_segmentId = m_navDevCtrl->getWP_SegmentId();
        else
            container.m_segmentId = CNavSegmentId(0);
        TRACE_DEBUG((s_mRouteMemory_setRoute_mTempId_rmc, m_id, container.toString().c_str()));
        int result = m_memory.setRoute(m_id, container);
        updateAttributes();
        updatePersistence();
        TRACE_DEBUG((s_LC_requestRM_ReplaceRouteByTrail_WasRoute_));
        m_lastCalled = LC_Done;
        RM_Result(m_id, container.m_segmentId, convertResult(result));
        listenToTrailVector(1);
        break;
    }
    case LC_requestRM_ReplaceRouteByTrail_WasTrail:
        m_lastCalled = LC_requestRM_ReplaceRouteByTrail_WasRoute;
        TRACE_DEBUG((s_LC_requestRM_ReplaceRouteByTrail_WasTrail_));
        TRACE_DEBUG((s_mNavDevCtrl_requestWP_StoreTrail));
        if (m_navDevCtrl)
            m_navDevCtrl->requestWP_StoreTrail(navListenerOf(this), CNavSegmentId(0), 0, -1, 0);
        break;
    case LC_requestRM_SetRouteVisible:
        TRACE_DEBUG((s_LC_requestRM_SetRouteVisible_));
        m_lastCalled = LC_Done;
        RM_Result(m_id, CNavSegmentId(), convertResult(m_result));
        listenToTrailVector(1);
        break;
    default:
        TRACE_DEBUG((s_default));
        break;
    }
}

const CNavLocationDetails &CGNavRouteMemoryImpl::convertPosition(const CNavGeoPos &position)
{
    CHBTrace trace(&s_trace);
    CNavLocationEntry entry;
    entry.setPosition(position);
    entry.setSubtype(18);
    entry.setCriterion(NAV_LD_GEO_POS);
    CNavLocation location;
    location.set(entry);
    CNavLocationDetails details;
    details.setLocation(location);
    static CNavRoutePoint point;
    point.m_details = details;
    return point.m_details;
}
