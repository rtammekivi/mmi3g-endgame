/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN25CGNavRouteMemoryContainerC1Ev=0x08158788 _ZN25CGNavRouteMemoryContainerC1ERKS_=0x08158928 _ZN25CGNavRouteMemoryContainerD1Ev=0x08153c24 _ZN13CNavSegmentIdC1Ev=0x083397bc _ZN13CNavSegmentIdC1Ei=0x083397f2 _ZN13CNavSegmentIdC1ERKS_=0x083397d6 _ZN22CGNavRouteMemoryVectorC1Ev=0x08153ee0 _ZN22CGNavRouteMemoryVectorD1Ev=0x08153f00 _ZN20CGNavRouteMemoryKeysC1Ev=0x08073e7c _ZN20CGNavRouteMemoryKeysD1Ev=0x0804d504 _ZN19CGNavMetaDataVectorC1Ev=0x08151ac0 _ZN19CGNavMetaDataVectorD1Ev=0x08152e78 _ZN18CGNavMetaDataEntryC1Ev=0x08151aa8 _ZN19CGNavMetaDataStreamC1Ev=0x0807dd08 _ZN19CGNavMetaDataStreamC1ERKS_=0x0807d454 _ZN19CGNavMetaDataStreamD1Ev=0x0807d524 _ZN20CGNavRouteDataVectorC1Ev=0x08156f44 _ZN20CGNavRouteDataVectorD1Ev=0x08153bc4 _ZN14CGNavRouteDataC1Ev=0x08156ef4 _ZN14CGNavRouteDataD1Ev=0x08153b84 _ZN20CGNavRouteInfoVectorC1Ev=0x08153248 _ZN20CGNavRouteInfoVectorD1Ev=0x08153268 _ZN25CGNavTrailSegmentIdVectorC1Ev=0x08151a48 _ZN25CGNavTrailSegmentIdVectorD1Ev=0x08152e50 _ZN18CNavTrailSegmentIdC1ERKS_=0x081b034c _ZN18CNavTrailSegmentIdD1Ev=0x081b0388 */
#include "CGNavRouteMemoryImpl.h"

extern const CHBTraceInfo s_trace __asm__("d_09a6db58");
extern const char s_rc[] __asm__("s_093fdc90");
extern const char s_format[] __asm__("s_093fdd50");
extern const char s_id[] __asm__("s_093fdd60");
extern const char s_trailSegmentId[] __asm__("s_093fdd6c");
extern const char s_format_[] __asm__("s_093fdd84");
extern const char s_returnCode[] __asm__("s_093fdda0");
extern const char s_format__[] __asm__("s_093fddb4");
extern const char s_route[] __asm__("s_093fddcc");
extern const char s_icon[] __asm__("s_093fddd8");
extern const char s_title[] __asm__("s_093fdde4");
extern const char s_format___[] __asm__("s_093fddf4");
extern const char s_key[] __asm__("s_093fde10");
extern const char s_value_size[] __asm__("s_093fde1c");
extern const char s_RM_AddRoute[] __asm__("s_093fe1c0");
extern const char s_RM_GetAllMetaData[] __asm__("s_093fe1cc");
extern const char s_RM_GetMetaData[] __asm__("s_093fe1e0");
extern const char s_RM_GetMetaDataExist[] __asm__("s_093fe1f0");
extern const char s_RM_GetMetaDataKeys[] __asm__("s_093fe204");
extern const char s_RM_GetMetaDataMatch[] __asm__("s_093fe218");
extern const char s_RM_GetRoute[] __asm__("s_093fe22c");
extern const char s_RM_GetRouteStatistics[] __asm__("s_093fe238");
extern const char s_RM_RemoveAllMetaData[] __asm__("s_093fe250");
extern const char s_RM_RemoveAllRoutes[] __asm__("s_093fe268");
extern const char s_RM_RemoveMetaData[] __asm__("s_093fe27c");
extern const char s_RM_RemoveRoute[] __asm__("s_093fe290");
extern const char s_RM_ReplaceRouteByRoute[] __asm__("s_093fe2a0");
extern const char s_RM_ReplaceRouteByTrail[] __asm__("s_093fe2b8");
extern const char s_RM_SetMetaData[] __asm__("s_093fe2d0");
extern const char s_RM_SetRouteTitle[] __asm__("s_093fe2e0");
extern const char s_RM_SetRouteVisible[] __asm__("s_093fe2f4");
extern const char s_WP_AddTrail[] __asm__("s_093fe308");
extern const char s_RM_GetRoutes[] __asm__("s_093fe314");
extern const char s_RM_ReplaceRoutes[] __asm__("s_093fe324");
extern const char s_unknown[] __asm__("s_093fe338");
extern const char s_Send_error_on_request_mLastCalled[] __asm__("s_093fe344");
extern const char s_format____[] __asm__("s_093fe410");
extern const char s_RIdMDValue[] __asm__("s_093fe42c");
extern const char s_Set_RM_RouteInfoVector_size[] __asm__("s_093fe444");
extern const char s_format_____[] __asm__("s_093fe468");
extern const char s_format______[] __asm__("s_093fe590");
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
extern const char s_format_______[] __asm__("s_093fe6ac");

#define TRACE_DEBUG(args) \
    do { \
        if (trace.isEnabled(64)) \
            trace.debug args; \
    } while (0)

void CGNavRouteMemoryImpl::RM_Result(const unsigned &id, const CNavSegmentId &segmentId, const int &result)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_trailSegmentId, segmentId.toString().c_str()));
    TRACE_DEBUG((s_rc, responseName(result).c_str()));
    m_lastCalled = LC_Done;
    sendResult(id, segmentId, result);
}

void CGNavRouteMemoryImpl::RM_ReplaceRoutesResult(const int &result)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format_, m_name.c_str()));
    TRACE_DEBUG((s_returnCode, responseName(result).c_str()));
    m_lastCalled = LC_Done;
    sendReplaceRoutesResult(result);
}

void CGNavRouteMemoryImpl::RM_GetRouteResult(const unsigned &id, const CNavSegmentId &segmentId, const CNavRoute &route, const int &icon, const CHBString &title, const int &result)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format__, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_trailSegmentId, segmentId.toString().c_str()));
    TRACE_DEBUG((s_route, route.toString().c_str()));
    TRACE_DEBUG((s_icon, icon));
    TRACE_DEBUG((s_title, title.c_str()));
    TRACE_DEBUG((s_rc, responseName(result).c_str()));
    m_lastCalled = LC_Done;
    sendRouteResult(id, segmentId, route, icon, title, result);
}

void CGNavRouteMemoryImpl::RM_GetMetaDataResult(const unsigned &id, const unsigned &key, const CGNavMetaDataStream &value, const int &result)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format___, m_name.c_str()));
    TRACE_DEBUG((s_id, id));
    TRACE_DEBUG((s_key, key));
    TRACE_DEBUG((s_value_size, value.size()));
    TRACE_DEBUG((s_rc, responseName(result).c_str()));
    m_lastCalled = LC_Done;
    sendMetaDataResult(id, key, value, result);
}

void CGNavRouteMemoryImpl::RM_GetMetaDataListResult(const CGNavMetaDataVector &entries, const int &result)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format____, m_name.c_str()));
    CHBString text;
    for (int i = 0; i < entries.count(); i++)
        TRACE_DEBUG((s_RIdMDValue, i, entries[i].toString().c_str()));
    TRACE_DEBUG((s_rc, responseName(result).c_str()));
    m_lastCalled = LC_Done;
    sendMetaDataListResult(entries, result);
}

void CGNavRouteMemoryImpl::setRouteInfoVector(const CGNavRouteInfoVector &infos)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_Set_RM_RouteInfoVector_size, m_name.c_str(), infos.count()));
    for (int i = 0; i < infos.count(); i++)
        TRACE_DEBUG((s_format_____, i, infos[i].toString().c_str()));
    setInfoVector(infos);
}

void CGNavRouteMemoryImpl::RM_GetRoutesResult(const int &result, const CGNavRouteDataVector &routes)
{
    CHBTrace trace(&s_trace);
    TRACE_DEBUG((s_format______, m_name.c_str()));
    TRACE_DEBUG((s_returnCode, responseName(result).c_str()));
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
            TRACE_DEBUG((s_format_______));
        }
    }
    m_lastCalled = LC_Done;
    sendRoutesResult(result, routes);
}

void CGNavRouteMemoryImpl::sendRequestError(unsigned request)
{
    CHBTrace trace(&s_trace);
    if (trace.isEnabled(8)) {
        CHBString name;
        switch (request) {
        case RM_AddRoute:
            name = s_RM_AddRoute;
            break;
        case RM_GetAllMetaData:
            name = s_RM_GetAllMetaData;
            break;
        case RM_GetMetaData:
            name = s_RM_GetMetaData;
            break;
        case RM_GetMetaDataExist:
            name = s_RM_GetMetaDataExist;
            break;
        case RM_GetMetaDataKeys:
            name = s_RM_GetMetaDataKeys;
            break;
        case RM_GetMetaDataMatch:
            name = s_RM_GetMetaDataMatch;
            break;
        case RM_GetRoute:
            name = s_RM_GetRoute;
            break;
        case RM_GetRouteStatistics:
            name = s_RM_GetRouteStatistics;
            break;
        case RM_RemoveAllMetaData:
            name = s_RM_RemoveAllMetaData;
            break;
        case RM_RemoveAllRoutes:
            name = s_RM_RemoveAllRoutes;
            break;
        case RM_RemoveMetaData:
            name = s_RM_RemoveMetaData;
            break;
        case RM_RemoveRoute:
            name = s_RM_RemoveRoute;
            break;
        case RM_ReplaceRouteByRoute:
            name = s_RM_ReplaceRouteByRoute;
            break;
        case RM_ReplaceRouteByTrail:
            name = s_RM_ReplaceRouteByTrail;
            break;
        case RM_SetMetaData:
            name = s_RM_SetMetaData;
            break;
        case RM_SetRouteTitle:
            name = s_RM_SetRouteTitle;
            break;
        case RM_SetRouteVisible:
            name = s_RM_SetRouteVisible;
            break;
        case WP_AddTrail:
            name = s_WP_AddTrail;
            break;
        case RM_GetRoutes:
            name = s_RM_GetRoutes;
            break;
        case RM_ReplaceRoutes:
            name = s_RM_ReplaceRoutes;
            break;
        default:
            name.format(s_unknown, request);
        }
        trace.warning(s_Send_error_on_request_mLastCalled, m_name.c_str(), name.c_str(), lastCalledName(m_lastCalled).c_str());
    }
    sendError(request);
}
