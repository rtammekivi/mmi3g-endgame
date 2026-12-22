#ifndef CTMCDETAILSQUEUE_H
#define CTMCDETAILSQUEUE_H

#pragma interface

#include "tmcEvents.h"
#include "CGTmcData.h"
#include "CGTmcMsgQueueManager.h"

class CTmcEventDataList {
public:
    CTmcEventDataList();
    ~CTmcEventDataList();
    void append(const CTmcEventData &data) __asm__("FUN_080e3368");

private:
    int m_count;
    int m_capacity;
    CTmcEventData *m_data;
    CTmcEventData m_default;
};

class CTmcCurrentDetails {
public:
    CTmcCurrentDetails();
    CTmcCurrentDetails(int jobId, int storageId);
    CTmcCurrentDetails &operator=(const CTmcCurrentDetails &other) __asm__("FUN_080e8f20");

    int m_jobId;
    int m_storageId;
    CTmcEventData m_data;
};

class CTmcDetailsRequest {
public:
    CTmcDetailsRequest();
    ~CTmcDetailsRequest();

    CTmcMessageRequests m_requests;
    CTmcIdList m_storageIds;
    CTmcEventDataList m_events;
    CGTmcData *m_client;
    int m_clientId;
};

class CTmcDetailsRequests {
public:
    CTmcDetailsRequests();
    ~CTmcDetailsRequests();
    int count() const { return m_count; }
    CTmcDetailsRequest &operator[](int index) __asm__("FUN_080e90c4");
    void remove(int first, int last) __asm__("FUN_080e9480");

private:
    int m_count;
    int m_capacity;
    CTmcDetailsRequest *m_data;
    CTmcDetailsRequest m_default;
};

class CTmcDetailsQueue {
public:
    CTmcDetailsQueue(CGTmcMsgQueueManager *queueManager, CTmcDataFSM *fsm);
    ~CTmcDetailsQueue();
    void request(CGTmcData *client, int clientId, const CTmcMessageRequests &requests) __asm__("FUN_080e9844");
    void onRouteInformation(const int &routeId, const int &expectedDelay, const int &expectedVelocity,
                            const int &startDistance, const int &endDistance, const int &lastExitPosition,
                            const int &msgId, const int &requestId) __asm__("FUN_080e8b00");
    void onDetails(const int &detailsError) __asm__("FUN_080e94f4");

private:
    void send(const CTmcMessageRequest &request) __asm__("FUN_080e8f4c");

    CTmcCurrentDetails m_current;
    CGTmcMsgQueueManager *m_queueManager;
    CTmcDetailsRequests m_requests;
    CTmcDataFSM *m_fsm;
};

#endif
