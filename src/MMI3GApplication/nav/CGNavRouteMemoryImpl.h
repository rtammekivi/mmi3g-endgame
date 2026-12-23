#ifndef CGNAVROUTEMEMORYIMPL_H
#define CGNAVROUTEMEMORYIMPL_H

#pragma interface
#include "CGNavPersistence.h"
#include "CHBStub.h"
#include "CGNavRouteMemory.h"
#include "CSGNavEvents.h"
#include "CSPHNavTraceCtrl.h"

enum {
    LC_UNDEFINED,
    LC_Startup,
    LC_Done,
    LC_requestRM_AddRoute,
    LC_requestRM_GetRoute,
    LC_requestWP_StoreTrail,
    LC_requestRM_ReplaceRouteByRoute,
    LC_requestRM_ReplaceRouteByTrail,
    LC_requestRM_ReplaceRouteByTrail_WasTrail,
    LC_requestRM_ReplaceRouteByTrail_WasRoute,
    LC_requestRM_RemoveRoute,
    LC_requestRM_RemoveAllRoutes,
    LC_requestRM_SetRouteTitle,
    LC_requestRM_GetRouteStatistics,
    LC_requestRM_SetMetaData,
    LC_requestRM_GetMetaData,
    LC_requestRM_GetAllMetaData,
    LC_requestRM_GetMetaDataKeys,
    LC_requestRM_GetMetaDataMatch,
    LC_requestRM_GetMetaDataExist,
    LC_requestRM_RemoveMetaData,
    LC_requestRM_RemoveAllMetaData,
    LC_requestRM_GetRoutes,
    LC_requestRM_ReplaceRoutes,
    LC_NavDevCtrl_ProcessEvent_WP_TRAILVECTOR,
    LC_requestRM_SetRouteVisible
};

enum {
    RM_AddRoute,
    RM_ReplaceRouteByRoute,
    RM_RemoveRoute,
    RM_SetMetaData,
    RM_GetMetaData,
    RM_RemoveMetaData,
    RM_GetRoute,
    RM_GetMetaDataKeys,
    RM_SetRouteTitle,
    RM_GetRouteStatistics,
    RM_RemoveAllRoutes,
    RM_RemoveAllMetaData,
    WP_AddTrail,
    RM_SetRouteVisible,
    RM_ReplaceRouteByTrail,
    RM_GetMetaDataMatch,
    RM_GetMetaDataExist,
    RM_GetAllMetaData,
    RM_GetRoutes,
    RM_ReplaceRoutes
};

enum { RM_RouteInfoVector = 0xc0000000, RM_Size, RM_Capacity };

class CGNavMetaDataEntry {
public:
    CGNavMetaDataEntry();
    ~CGNavMetaDataEntry() {}
    CHBString toString() const __asm__("FUN_08339570");

    unsigned m_id;
    unsigned m_key;
    CGNavMetaDataStream m_value;
};

class CGNavMetaDataVector {
public:
    CGNavMetaDataVector();
    ~CGNavMetaDataVector();
    CGNavMetaDataVector &operator=(const CGNavMetaDataVector &other) __asm__("FUN_0817d718");
    const CGNavMetaDataEntry &operator[](int index) const __asm__("FUN_08152fac");
    void append(const CGNavMetaDataEntry &entry) __asm__("FUN_08154df4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CGNavMetaDataEntry *m_data;
    CGNavMetaDataEntry m_default;
};

class CGNavSegmentIdVector {
public:
    CGNavSegmentIdVector();
    CNavSegmentId &operator[](int index) __asm__("FUN_08152f04");
    void append(const CNavSegmentId &segmentId) __asm__("FUN_081546d8");
    void remove(int first, int last) __asm__("FUN_08153530");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    CNavSegmentId *m_data;
    CNavSegmentId m_default;
};

class CGNavTrailSegmentIdVector {
public:
    CGNavTrailSegmentIdVector();
    ~CGNavTrailSegmentIdVector();
    void append(const CNavSegmentId &segmentId) __asm__("FUN_081546d8");

private:
    int m_data[7];
};

class CGNavRouteMemoryRequests {
public:
    CGNavRouteMemoryRequests();
    virtual ~CGNavRouteMemoryRequests();
    virtual void onRequest2();
    virtual void onRequest3();
    virtual void onRequest4();
    virtual void onRequest5();
    virtual void onRequest6();
    virtual void onRequest7();
    virtual void onRequest8();
    virtual void onRequest9();
    virtual void onRequest10();
    virtual void onRequest11();
    virtual void onRequest12();
    virtual void onRequest13();
    virtual void onRequest14();
    virtual void onRequest15();
    virtual void onRequest16();
    virtual void onRequest17();
    virtual void onRequest18();
    virtual void onRequest19();
    virtual void onRequest20();
    virtual void onRequest21();

private:
    int m_data[4];
};

enum { NAV_STATE_ERROR = 1 };

class CGNavRouteMemoryAttributes {
public:
    CGNavRouteMemoryAttributes();
    CGNavRouteMemoryAttributes(const CGNavRouteMemoryAttributes &other);
    void setCapacity(const int &capacity) { m_capacity = capacity; }
    void setIsOperable(const int &isOperable) { m_isOperable = isOperable; }
    void setIsPersistent(const int &isPersistent) { m_isPersistent = isPersistent; }
    void setRouteInfos(const CGNavRouteInfoVector &routeInfos) { m_routeInfos = routeInfos; }
    void setSize(const int &size) { m_size = size; }
    void setId(const unsigned &id) { m_id = id; }
    void setKey(const unsigned &key) { m_key = key; }
    void setValue(const CGNavMetaDataStream &value) { m_value = value; }
    void setResult(const int &result) { m_result = result; }
    void setEntries(const CGNavMetaDataVector &entries) { m_entries = entries; }
    void setSegmentId(const CNavSegmentId &segmentId) { m_segmentId = segmentId; }
    void setRoute(const CNavRoute &route) { m_route = route; }
    void setIcon(const int &icon) { m_icon = icon; }
    void setTitle(const CHBString &title) { m_title = title; }
    void setCreationTime(const long long &creationTime) { m_creationTime = creationTime; }
    void setLastChangeTime(const long long &lastChangeTime) { m_lastChangeTime = lastChangeTime; }
    void setLastAccessTime(const long long &lastAccessTime) { m_lastAccessTime = lastAccessTime; }
    void setChangeCount(const int &changeCount) { m_changeCount = changeCount; }
    void setAccessCount(const int &accessCount) { m_accessCount = accessCount; }
    void setRoutes(const CGNavRouteDataVector &routes) { m_routes = routes; }

private:
    int m_capacity;
    int m_isOperable;
    int m_isPersistent;
    CGNavRouteInfoVector m_routeInfos;
    int m_size;
    unsigned m_id;
    unsigned m_key;
    CGNavMetaDataStream m_value;
    int m_result;
    CGNavMetaDataVector m_entries;
    CNavSegmentId m_segmentId;
    CNavRoute m_route;
    int m_icon;
    CHBString m_title;
    long long m_creationTime;
    long long m_lastChangeTime;
    long long m_lastAccessTime;
    int m_changeCount;
    int m_accessCount;
    CGNavRouteDataVector m_routes;
};

class CGNavRouteMemoryMessage : public CHBStubMessage {
public:
    CGNavRouteMemoryMessage(const CHBProcess &process, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    CGNavRouteMemoryAttributes m_data;
};

class CGNavRouteMemoryStub {
public:
    CGNavRouteMemoryStub();
    virtual void onAttribute0();
    virtual void onAttribute1();
    virtual void onAttribute2();
    virtual void onAttribute3();
    virtual void onAttribute4();
    virtual void onAttribute5();
    virtual void onAttribute6();
    virtual void onAttribute7();
    virtual void onAttribute8();
    virtual void onAttribute9();
    virtual void onAttribute10();
    virtual void onAttribute11();
    virtual void onAttribute12();
    virtual void onAttribute13();
    virtual void onAttribute14();
    virtual void onAttribute15();
    virtual void onAttribute16();
    virtual void onAttribute17();
    virtual void onAttribute18();
    virtual void onAttribute19();
    virtual void onAttribute20();
    virtual void onAttribute21();
    virtual void onAttribute22();
    virtual void onAttribute23();
    virtual void onAttribute24();
    virtual void onAttribute25();
    virtual void onAttribute26();
    virtual void onAttribute27();
    virtual void onAttribute28();
    virtual void onAttribute29();
    virtual void onAttribute30();
    virtual void onAttribute31();
    virtual void RM_GetRouteStatisticsResult(const long long &creationTime, const long long &lastChangeTime,
                                             const long long &lastAccessTime, const int &changeCount,
                                             const int &accessCount, const int &result) __asm__("FUN_0817cfa0");
    virtual void onAttribute33();
    virtual void onAttribute34();
    virtual void onAttribute35();
    virtual void onAttribute36();
    virtual void onAttribute37();
    void sendError(unsigned id) __asm__("FUN_0817cbf4");
    void sendReplaceRoutesResult(const int &result) __asm__("FUN_0817ce4c");
    void sendResult(const unsigned &id, const CNavSegmentId &segmentId, const int &result) __asm__("FUN_0817cee4");
    void sendRouteResult(const unsigned &id, const CNavSegmentId &segmentId, const CNavRoute &route, const int &icon,
                         const CHBString &title, const int &result) __asm__("FUN_0817d080");
    void sendMetaDataResult(const unsigned &id, const unsigned &key, const CGNavMetaDataStream &value,
                            const int &result) __asm__("FUN_0817d17c");
    void sendMetaDataListResult(const CGNavMetaDataVector &entries, const int &result) __asm__("FUN_0817d758");
    void sendRoutesResult(const int &result, const CGNavRouteDataVector &routes) __asm__("FUN_0817dcd0");
    void setInfoVector(const CGNavRouteInfoVector &infos) __asm__("FUN_0817d658");
    bool isCapacityValid() const { return m_capacityState == NAV_STATE_VALID; }
    bool isSizeValid() const { return m_sizeState == NAV_STATE_VALID; }
    bool isRouteInfoVectorValid() const { return m_routeInfosState == NAV_STATE_VALID; }
    const int &getCapacity() const { return m_capacity; }
    const int &getSize() const { return m_size; }
    CGNavRouteInfoVector &getRouteInfoVector() { return m_routeInfos; }

    void notify(unsigned id) __asm__("FUN_0817d3b8");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void sendAttribute(int client, CGNavRouteMemoryMessage *msg) __asm__("FUN_0806ed8c");
    void sendResponse(int client, CGNavRouteMemoryMessage *msg) __asm__("FUN_0806f404");
    void sendErrorMessage(int client, CGNavRouteMemoryMessage *msg) __asm__("FUN_0806f2a0");
    CGNavRouteMemoryMessage *createMessage(CHBStubClient &client) __asm__("FUN_0817ca7c");

    int m_4[3];
    CHBStubClientList m_clients;
    char m_52[56];
    int m_capacity;
    int m_isOperable;
    int m_isPersistent;
    CGNavRouteInfoVector m_routeInfos;
    int m_size;
    int m_capacityState;
    int m_isOperableState;
    int m_isPersistentState;
    int m_routeInfosState;
    int m_sizeState;
};

class CGNavRouteMemoryImpl;
static inline CSGNavAppEventListener *navListenerOf(CGNavRouteMemoryImpl *self);

class CGNavRouteMemoryImpl : public CGNavRouteMemoryRequests,
                             public CGNavRouteMemoryStub,
                             public CGNavPersistenceClient,
                             public CSGNavAppEventListener {
public:
    CGNavRouteMemoryImpl(const CGNavRouteMemoryConfig *config);
    virtual void RM_Result(const unsigned &id, const CNavSegmentId &segmentId, const int &result) __asm__("FUN_08151bb8");
    virtual void RM_GetRouteResult(const unsigned &id, const CNavSegmentId &segmentId, const CNavRoute &route,
                                   const int &icon, const CHBString &title, const int &result) __asm__("FUN_08151d8c");
    virtual void RM_GetRoutesResult(const int &result, const CGNavRouteDataVector &routes) __asm__("FUN_08153818");
    virtual void RM_ReplaceRoutesResult(const int &result) __asm__("FUN_08151cd0");
    virtual void RM_GetMetaDataResult(const unsigned &id, const unsigned &key, const CGNavMetaDataStream &value,
                                      const int &result) __asm__("FUN_08151f2c");
    virtual void RM_GetMetaDataListResult(const CGNavMetaDataVector &entries, const int &result) __asm__("FUN_08152ff0");
    virtual void setRouteInfoVector(const CGNavRouteInfoVector &infos) __asm__("FUN_08153158");
    virtual void setSize(int size);
    virtual void setCapacity(int capacity);
    virtual void setIsPersistent(int isPersistent);
    virtual void setIsOperable(int isOperable);

    CHBString resultName(int result) const __asm__("FUN_081517ec");
    int convertIndex(int from, unsigned &to) __asm__("FUN_081518b8");
    int convertResult(int result) const __asm__("FUN_08151a68") __attribute__((const));
    CHBString responseName(int result) const __asm__("FUN_08151ae0");
    void listenToTrailVector(int isListening) __asm__("FUN_0815224c");
    CHBString lastCalledName(int lastCalled) const __asm__("FUN_081522f8");
    void sendRequestError(unsigned request) __asm__("FUN_08152570");
    void updateCapacity() __asm__("FUN_081527a0");
    void updateSize() __asm__("FUN_08152858");
    void updateRouteInfoVector() __asm__("FUN_081532fc");
    void registerTrailSegIds() __asm__("FUN_081546f4");
    void updateAttributes() __asm__("FUN_081547f8");
    void start() __asm__("FUN_08156ca4");
    void updatePersistence() __asm__("FUN_0815542c");
    const CNavLocationDetails &convertPosition(const CNavGeoPos &position) __asm__("FUN_08152d4c");
    const CNavTrailSegmentId &convertSegmentId(const CNavSegmentId &segmentId) __asm__("FUN_081524f8");
    void updateRoutes(CGNavRouteMemoryVector &routes, const CNavTrailVector &trails, int deleteIfTrailNotExist)
        __asm__("FUN_08153c64");
    void processTrailVector() __asm__("FUN_0815487c");
    void processTrailResult() __asm__("FUN_081554c8");
    virtual void processPersistenceEvent(int fileID, int event) __asm__("FUN_08154a80");
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_08155ba0");
    void fillRouteDataVector(CGNavRouteDataVector &routes, const CGNavRouteMemoryContainer &container) __asm__("FUN_08157908");

    void requestRM_AddRoute(const CNavRoute &route, const int &icon, const int &isVisible, const CHBString &title,
                            const int &generateTitle, const int &index) __asm__("FUN_08156aa4");
    void requestRM_ReplaceRouteByRoute(const unsigned &id, const CNavRoute &route, const int &icon, const int &isVisible,
                                       const CHBString &title, const int &generateTitle) __asm__("FUN_081567d8");
    void requestRM_RemoveRoute(const unsigned &id) __asm__("FUN_08156614");
    void requestRM_RemoveAllRoutes() __asm__("FUN_08156424");
    void requestRM_SetRouteTitle(const unsigned &id, const CHBString &title) __asm__("FUN_081562e4");
    void requestRM_SetRouteVisible(const unsigned &id, const int &isVisible) __asm__("FUN_08156004");
    void requestRM_GetRoute(const unsigned &id) __asm__("FUN_081543ec");
    void requestRM_GetRoutes(const CGNavRouteMemoryKeys &ids) __asm__("FUN_08157bec");
    void requestRM_ReplaceRoutes(const CGNavRouteDataVector &routes) __asm__("FUN_08157ea0");
    void requestRM_ReplaceRouteByTrail(const unsigned &id, const int &icon, const int &isVisible, const CHBString &title)
        __asm__("FUN_081541a4");
    void requestRM_GetRouteStatistics(const unsigned &id) __asm__("FUN_08152a5c");
    void requestRM_GetMetaData(const unsigned &id, const unsigned &key) __asm__("FUN_08152920");
    void requestRM_GetMetaDataKeys(const unsigned &id) __asm__("FUN_08154e1c");
    void requestRM_GetAllMetaData(const unsigned &id) __asm__("FUN_08154f9c");
    void requestRM_GetMetaDataExist(const unsigned &key) __asm__("FUN_08157090");
    void requestRM_GetMetaDataMatch(const unsigned &key, const CGNavMetaDataStream &value) __asm__("FUN_08157274");
    void requestRM_RemoveAllMetaData(const unsigned &id) __asm__("FUN_08155c68");
    void requestRM_RemoveMetaData(const unsigned &id, const unsigned &key) __asm__("FUN_08155d80");
    void requestRM_SetMetaData(const unsigned &id, const unsigned &key, const CGNavMetaDataStream &value) __asm__("FUN_08155eb4");
    void requestWP_AddTrail(const int &icon, const int &isVisible, const CHBString &title, const int &index)
        __asm__("FUN_08152b88");

private:
    const CGNavRouteMemoryConfig *m_config;
    CGNavRouteMemory m_memory;
    CGNavRouteMemoryVector m_persistentRoutes;
    CGNavRouteMemoryPersistence *m_persistence;
    int m_icon;
    int m_isVisible;
    CHBString m_title;
    unsigned m_index;
    int m_result;
    CGNavSegmentIdVector m_segmentIds;
    unsigned m_id;
    CHBString m_name;
    int m_lastCalled;
    int m_deleteIfTrailNotExist;
    CSGNavAppProxy *m_navDevCtrl;
    int m_isStarted;
};

static inline CSGNavAppEventListener *navListenerOf(CGNavRouteMemoryImpl *self) { return self; }

#endif
