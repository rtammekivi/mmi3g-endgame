#ifndef CGTMCDATAHANDLER_H
#define CGTMCDATAHANDLER_H

#pragma interface

#include "CTmcRejectedEventCodes.h"
#include "CTmcTask.h"

class CGTmcCentralBuilder;
class CTmcDataListener;
class CTmcEntryList;
class CTmcEventDataList;
class CTmcEventMessageList;
class CTmcIdList;
class CTmcMessage;

class CTmcMessageRequest {
public:
    CTmcMessageRequest(int messageId, int storageId, int details);
    unsigned count() const __asm__("FUN_080f810a");
    int messageId() const __asm__("FUN_080f811a");
    int storageId() const __asm__("FUN_080f812a");
    int details() const __asm__("FUN_080f813a");

private:
    int m_data[5];
};

class CTmcMessageRequests {
public:
    CTmcMessageRequests();
    CTmcMessageRequests(const CTmcMessageRequests &other);
    ~CTmcMessageRequests();
    int count() const { return m_count; }
    const CTmcMessageRequest &operator[](int index) const __asm__("FUN_080dd7b4");
    CTmcMessageRequest &operator[](int index) __asm__("FUN_080e0b8c");
    int operator==(const CTmcMessageRequests &other) const __asm__("FUN_080e1184");
    CTmcMessageRequests &operator=(const CTmcMessageRequests &other) __asm__("FUN_080de1d4");
    void append(const CTmcMessageRequest &request) __asm__("FUN_080d3dd0");
    void append(const CTmcMessage &message) __asm__("FUN_080d3dd0");
    void clear() __asm__("FUN_080e0d20");
    int find(const CTmcMessageRequest &request) const __asm__("FUN_080e8ddc");
    void remove(int first, int last) __asm__("FUN_080e9100");
    operator CTmcEntryList &() { return *(CTmcEntryList *)this; }

private:
    int m_count;
    int m_capacity;
    CTmcMessageRequest *m_data;
    int m_default[5];
};

class CTmcDataRequest {
public:
    CTmcDataRequest(const CTmcMessageRequests &requests, CTmcDataListener *listener, int context, int mode);
    ~CTmcDataRequest();
    const CTmcMessageRequests &requests() const __asm__("FUN_080dcf12");
    int context() const __asm__("FUN_080dcf22");
    void respond(const CTmcEventMessageList &messages, const CTmcIdList &storageIds) __asm__("FUN_080dcee4");
    void cancel() __asm__("FUN_080dd3b4");

private:
    CTmcMessageRequests m_requests;
    CTmcDataListener *m_listener;
    int m_context;
    int m_mode;
};

class CTmcDataRequests {
public:
    CTmcDataRequests();
    ~CTmcDataRequests();
    int count() const { return m_count; }
    CTmcDataRequest &operator[](int index) __asm__("FUN_080dd720");
    void append(const CTmcDataRequest &request) __asm__("FUN_080de9b4");
    void remove(int first, int last) __asm__("FUN_080de244");
    void clear() __asm__("FUN_080de7a8");

private:
    int m_count;
    int m_capacity;
    CTmcDataRequest *m_data;
    int m_default[11];
};

class CTmcDataServiceBase {
public:
    CTmcDataServiceBase();
    virtual ~CTmcDataServiceBase();
    virtual void dispatch();
    virtual void getInterfaceVersion();
    virtual void setTmcData_Refresh(int refresh);
    virtual void requestTmcData_MemInit(const int &address, const int &length, const int &pid, const CHBString &path,
                                        const int &offset);
    virtual void requestTmcData_ForceUpdate();
    virtual void requestTmcData_Details(const int &clientId, const CTmcEventDataList &events,
                                        const CTmcIdList &storageIds);
    virtual void requestTmcData_RegisterTmcDataClientResult();
    virtual void requestTmcData_Update(CTmcStorageIdUpdates &updates);
    virtual void responseTmcData_Details(const CTmcMessageRequests &requests, const int &clientId)
        __asm__("FUN_080efa78");
    virtual void responseTmcData_RegisterTmcDataClientResult(const int &result);

private:
    int m_4[28];
};

class CGTmcDataHandler : public CTmcDataServiceBase {
public:
    static void *operator new(unsigned size) throw();
    CGTmcDataHandler(CGTmcCentralBuilder *builder);
    virtual ~CGTmcDataHandler();
    virtual void requestTmcData_MemInit(const int &address, const int &length, const int &pid, const CHBString &path,
                                        const int &offset) __asm__("FUN_080dcf34");
    virtual void requestTmcData_ForceUpdate() __asm__("FUN_080dcfdc");
    virtual void requestTmcData_Details(const int &clientId, const CTmcEventDataList &events,
                                        const CTmcIdList &storageIds) __asm__("FUN_080de2bc");
    virtual void requestTmcData_Update(CTmcStorageIdUpdates &updates) __asm__("FUN_080dddcc");
    virtual void responseTmcData_Details(const CTmcMessageRequests &requests, const int &clientId)
        __asm__("FUN_080dd7ec");
    void requestMessages(const CTmcMessageRequests &requests, CTmcDataListener *listener, int context, int mode)
        __asm__("FUN_080de9d0");
    void clear() __asm__("FUN_080de7e4");
    void setMemory(CTmcSharedMemory *memory) __asm__("FUN_080dd18a");
    void setTask(CTmcTask *task) __asm__("FUN_080dd178");
    void setConfig(CPTmcConfig *config) __asm__("FUN_080dd19c");

private:
    void sendNext() __asm__("FUN_080dd758");
    void updateUseCounts(CTmcStorageIdUpdates &updates) __asm__("FUN_080ddac8");

    int m_isPending;
    CGTmcCentralBuilder *m_builder;
    CTmcTask *m_task;
    CTmcDataRequests m_requests;
    CTmcSharedMemory *m_memory;
    unsigned long long m_startTime;
    unsigned m_messageCount;
    unsigned m_minimumTime;
    unsigned m_maximumTime;
    unsigned m_averageTime;
    CTmcEventCodeList m_useCounts;
    CTmcEventCodeList m_eventCodes;
};

#endif
