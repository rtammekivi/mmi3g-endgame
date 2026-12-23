#ifndef CGCLIENT_H
#define CGCLIENT_H

#pragma interface

#include "CGHydraInterfaceProxy.h"
#include "CGnTrace.h"
#include "CGPointerList.h"
#include "CHBSharedMemory.h"
#include "CHeapLock.h"

class CGClientLayer;

struct CGHydraEventHeader {
    int m_0;
    int m_type;
    unsigned m_id;
    int m_requestId;
};

struct CGHydraEvent {
    int m_0[5];
    CGHydraEventHeader m_header;
};

class CGHydraInterfaceListener {
public:
    CGHydraInterfaceListener() __asm__("FUN_08c8a400");
    virtual ~CGHydraInterfaceListener();
    virtual void processEvent(const CGHydraEvent &event) = 0;

private:
    int m_4[3];
};

enum {
    EventInvalid = 0,
    EventResponse = 512,
    EventRequestFailed = 513,
    EventAttribute = 514,
    EventAttributeInvalid = 515,
    EventServerLost = 516,
    EventServerUnknown = 517
};

enum {
    ResponseCreate = 0x80000000,
    ResponseGetSingleContainer = 0x80000001,
    ResponseGetContainersInArea = 0x80000003,
    ResponseTestOpenFromFile = 0x80000004,
    ResponseGetLayersForClass = 0x80000005,
    ResponseGetClassesOfLayer = 0x80000006,
    ResponseGetExtendedElementInformation = 0x80000007,
    ResponseGetMatchedPositionOnRoute = 0x80000008,
    ResponseIsNavigablePosition = 0x80000009
};

enum {
    AttributeLayers = 0xc0000000,
    AttributePosition = 0xc0000001,
    AttributeContainer = 0xc0000002,
    AttributeNavigableRange = 0xc0000003,
    AttributeErrorPending = 0xc0000004
};

struct CGClientEvent {
    CGClientEvent() : m_type(EventInvalid), m_id(0xffffffff), m_requestId(0) {}

    int m_type;
    unsigned m_id;
    int m_requestId;
};

class CGClientConsumer {
public:
    virtual void processEvent(const CGClientEvent &event);
};

class CGClientAccessor {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void destroy();

    SGSingleContainer *getUserData() const { return m_userData; }

    SGSingleContainer *m_userData;
};

class CGClientAccessorFactory {
public:
    virtual CGClientAccessor *create(const SGSingleContainer &container, void *memory);
    virtual void slot1();
    virtual void destroy();
};

class CGClient : public CGHydraInterfaceListener {
public:
    enum { AccessorFactoryAmount = 14, RequestAmount = 512 };

    struct Request {
        int m_id;
        int getId() const { return m_id; }
        CGClientConsumer *getConsumer() const { return m_consumer; }

        CGClientConsumer *m_consumer;
    };

    CGClient();
    virtual ~CGClient();
    virtual void processEvent(const CGHydraEvent &event) __asm__("FUN_08c860f8");
    virtual void destroy() __asm__("FUN_08c83c3c");
    static bool create(CGClientConsumer *consumer, CGClient *&client) __asm__("FUN_08c85718");
    void registerAccessorFactory(unsigned type, CGClientAccessorFactory *factory) __asm__("FUN_08c83d18");
    void requestGetSingleContainer(CGClientConsumer *consumer, unsigned layer, unsigned long long container)
        __asm__("FUN_08c83da0");
    void requestFreeContainer(CGClientAccessor *accessor) __asm__("FUN_08c83e8c");
    void requestSetPreferredScale(CGClientConsumer *consumer, const int &scale) __asm__("FUN_08c83f90");
    void requestGetExtendedElementInformation(CGClientConsumer *consumer, const int &layer,
                                              const unsigned long long &container, const int &element,
                                              const CHBList<unsigned short> &types) __asm__("FUN_08c83fb4");
    void requestSetPositionUpdateFrequency(CGClientConsumer *consumer, const unsigned &interval)
        __asm__("FUN_08c84dd4");
    void requestGetContainersInArea(CGClientConsumer *consumer, unsigned layer, const CHBList<SGPoint> &area)
        __asm__("FUN_08c84eec");
    void setNotification(unsigned attribute, CGClientConsumer *consumer) __asm__("FUN_08c861c4");
    void clearAllNotifications(CGClientConsumer *consumer) __asm__("FUN_08c8645c");
    void clearNotification(unsigned attribute, CGClientConsumer *consumer) __asm__("FUN_08c86534");

private:
    void processRequestEvent(const CGHydraEvent &event) __asm__("FUN_08c84170");
    void processResponseEvent(const CGHydraEvent &event) __asm__("FUN_08c84398");
    void processAttributeEvent(const CGHydraEvent &event) __asm__("FUN_08c85944");
    int getNavigablePosition(int &position) const __asm__("FUN_08c8415e");
    Request &addRequest(CGClientConsumer *consumer)
    {
        Request &request = m_requests[m_requestIndex++];
        if (m_requestIndex >= RequestAmount)
            m_requestIndex = 0;
        request.m_consumer = consumer;
        return request;
    }

    CGHydraInterfaceProxy *m_interfaceProxy;
    CHBSharedMemory *m_sharedMemory;
    void *m_sharedMemoryAddress;
    CGClientAccessorFactory *m_accessorFactorys[AccessorFactoryAmount];
    CGPointerList<CGClientConsumer> m_layerConsumers;
    CGPointerList<CGClientConsumer> m_positionConsumers;
    CGPointerList<CGClientConsumer> m_containerConsumers;
    CGPointerList<CGClientConsumer> m_navigableRangeConsumers;
    CGPointerList<CGClientConsumer> m_errorConsumers;
    Request m_requests[RequestAmount];
    unsigned m_requestIndex;
    CGClientAccessor *m_accessor;
    int m_accessorState;
    const CHBList<SGContainerElement> *m_containers;
    int m_containersLayer;
    int m_success;
    int m_layer;
    CGPointerList<CGClientLayer> m_layers;
    int m_layersState;
    unsigned m_areaCount;
    unsigned m_singleCount;
    unsigned m_freeCount;
    unsigned m_layersForClassCount;
    unsigned m_classesOfLayerCount;
    unsigned m_extendedCount;
    unsigned m_matchedPositionCount;
    unsigned m_updateInterval;
    unsigned m_lastUpdate;
};

#endif
