/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN18CTmcMessageRequestC1Eiii=0x080f7fe6 _ZN13CTmcEventDataD1Ev=0x080d5334 _ZN18CTmcCurrentDetailsC1Ev=0x080e8d0c _ZN19CTmcDetailsRequestsC1Ev=0x080e8d70 _ZN16CTmcDetailsQueueC1EP20CGTmcMsgQueueManagerP11CTmcDataFSM=0x080e8ff8 _ZN18CTmcCurrentDetailsC1Eii=0x080e8cb8 */
#include "CTmcDetailsQueue.h"

extern const CHBTraceInfo traceDetails __asm__("d_09a6c978");
extern const char s_detailsError[] __asm__("s_093e5af8");

CTmcDetailsQueue::CTmcDetailsQueue(CGTmcMsgQueueManager *queueManager, CTmcDataFSM *fsm)
    : m_queueManager(queueManager), m_fsm(fsm)
{
    m_current = CTmcCurrentDetails();
}

void CTmcDetailsQueue::onRouteInformation(const int &routeId, const int &expectedDelay, const int &expectedVelocity,
                                          const int &startDistance, const int &endDistance, const int &lastExitPosition,
                                          const int &msgId, const int &requestId)
{
    if (m_current.m_data.id() == msgId && m_current.m_jobId == requestId) {
        m_current.m_data.m_routeId = routeId;
        m_current.m_data.m_length = expectedDelay;
        m_current.m_data.m_averageSpeed = expectedVelocity;
        m_current.m_data.m_distance = startDistance;
        m_current.m_data.m_distanceToEnd = endDistance;
        m_current.m_data.m_lastExit = lastExitPosition;
    }
}

void CTmcDetailsQueue::onDetails(const int &detailsError)
{
    CHBTrace trace(&traceDetails);
    if (!m_requests.count())
        return;
    CTmcDetailsRequest &request = m_requests[0];
    int index = request.m_requests.find(CTmcMessageRequest(m_current.m_data.id(), m_current.m_storageId, 0));
    if (index != -1) {
        request.m_requests.remove(index, index);
        if (!detailsError) {
            request.m_events.append(m_current.m_data);
            request.m_storageIds.append(m_current.m_storageId);
        } else {
            trace.warning(s_detailsError, m_current.m_storageId);
        }
    }
    if (request.m_requests.count()) {
        send(request.m_requests[0]);
    } else {
        request.m_client->sendDetails(request.m_clientId, request.m_events, request.m_storageIds);
        m_requests.remove(0, 0);
        if (m_requests.count())
            send(m_requests[0].m_requests[0]);
    }
}

void CTmcDetailsQueue::send(const CTmcMessageRequest &request)
{
    int jobId = 0;
    m_queueManager->requestDetails(request.messageId(), request.details(), jobId);
    m_current = CTmcCurrentDetails(jobId, request.storageId());
    m_current.m_data.m_id = request.messageId();
}
