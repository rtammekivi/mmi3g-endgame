/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CGNavRouteMemoryMessagenwEj=0x0807e738 _ZN23CGNavRouteMemoryMessageC1ERK10CHBProcessij=0x0817e530 _ZN26CGNavRouteMemoryAttributesC1ERKS_=0x0817e90c _ZN20CGNavRouteInfoVectorC1Ev=0x08153248 _ZN19CGNavMetaDataStreamC1Ev=0x0807dd08 _ZN19CGNavMetaDataVectorC1Ev=0x08151ac0 _ZN13CNavSegmentIdC1Ev=0x083397bc _ZN9CNavRouteC1Ev=0x0833eed4 _ZN20CGNavRouteDataVectorC1Ev=0x08156f44 */
#include "CGNavRouteMemoryImpl.h"

void CGNavRouteMemoryStub::sendResult(const unsigned &id, const CNavSegmentId &segmentId, const int &result)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CGNavRouteMemoryMessage *msg = new CGNavRouteMemoryMessage(process, CHBStubMessage::Response, 0x80000000);
        msg->m_data.setId(id);
        msg->m_data.setSegmentId(segmentId);
        msg->m_data.setResult(result);
        sendResponse(client, msg);
    }
}

void CGNavRouteMemoryStub::RM_GetRouteStatisticsResult(const long long &creationTime, const long long &lastChangeTime, const long long &lastAccessTime, const int &changeCount, const int &accessCount, const int &result)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CGNavRouteMemoryMessage *msg = new CGNavRouteMemoryMessage(process, CHBStubMessage::Response, 0x80000003);
        msg->m_data.setCreationTime(creationTime);
        msg->m_data.setLastChangeTime(lastChangeTime);
        msg->m_data.setLastAccessTime(lastAccessTime);
        msg->m_data.setChangeCount(changeCount);
        msg->m_data.setAccessCount(accessCount);
        msg->m_data.setResult(result);
        sendResponse(client, msg);
    }
}

void CGNavRouteMemoryStub::sendRouteResult(const unsigned &id, const CNavSegmentId &segmentId, const CNavRoute &route, const int &icon, const CHBString &title, const int &result)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CGNavRouteMemoryMessage *msg = new CGNavRouteMemoryMessage(process, CHBStubMessage::Response, 0x80000001);
        msg->m_data.setId(id);
        msg->m_data.setSegmentId(segmentId);
        msg->m_data.setRoute(route);
        msg->m_data.setIcon(icon);
        msg->m_data.setTitle(title);
        msg->m_data.setResult(result);
        sendResponse(client, msg);
    }
}

void CGNavRouteMemoryStub::sendMetaDataResult(const unsigned &id, const unsigned &key, const CGNavMetaDataStream &value, const int &result)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CGNavRouteMemoryMessage *msg = new CGNavRouteMemoryMessage(process, CHBStubMessage::Response, 0x80000002);
        msg->m_data.setId(id);
        msg->m_data.setKey(key);
        msg->m_data.setValue(value);
        msg->m_data.setResult(result);
        sendResponse(client, msg);
    }
}

void CGNavRouteMemoryStub::sendRoutesResult(const int &result, const CGNavRouteDataVector &routes)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CGNavRouteMemoryMessage *msg = new CGNavRouteMemoryMessage(process, CHBStubMessage::Response, 0x80000005);
        msg->m_data.setResult(result);
        msg->m_data.setRoutes(routes);
        sendResponse(client, msg);
    }
}

void CGNavRouteMemoryStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000002:
        m_capacityState = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000004:
        m_isOperableState = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_isPersistentState = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000000:
        m_routeInfosState = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_sizeState = NAV_STATE_ERROR;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0x80000002:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000000:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000005:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        kind = CHBStubMessage::RequestError;
        break;
    case RM_AddRoute:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_GetAllMetaData:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_GetMetaDataExist:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_GetMetaDataKeys:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_GetMetaDataMatch:
        request = 0x80000004;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_GetMetaData:
        request = 0x80000002;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_GetRoute:
        request = 0x80000001;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_GetRouteStatistics:
        request = 0x80000003;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_RemoveAllMetaData:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_RemoveAllRoutes:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_RemoveMetaData:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_RemoveRoute:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_ReplaceRouteByRoute:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_ReplaceRouteByTrail:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_SetMetaData:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_SetRouteTitle:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_SetRouteVisible:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case WP_AddTrail:
        request = 0x80000000;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_GetRoutes:
        request = 0x80000005;
        kind = CHBStubMessage::RequestRejected;
        break;
    case RM_ReplaceRoutes:
        request = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        CGNavRouteMemoryMessage *msg = new CGNavRouteMemoryMessage(process, kind, id);
        sendErrorMessage(client, msg);
    }
}

CGNavRouteMemoryAttributes::CGNavRouteMemoryAttributes(const CGNavRouteMemoryAttributes &other)
{
    *this = other;
}
