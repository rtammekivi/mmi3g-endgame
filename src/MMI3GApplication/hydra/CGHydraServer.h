#ifndef CGHYDRASERVER_H
#define CGHYDRASERVER_H

#pragma interface

#include "CHBString.h"
#include "CGHydraInterface.h"
#include "CGLayerInfo.h"
#include "CGPointerList.h"
#include "CHeapManagement.h"
#include "CHBStringList.h"
#include "../profilemanager/CHBTimer.h"
#include "CHBTimerListener.h"

class CGFileResource;
class CGResourceAdministrator;
class CGTaskQueue;
class CHBSharedMemory;

class CGController;

class CGLayerHandler {
public:
    virtual ~CGLayerHandler();
    virtual void onUpdate() = 0;
    virtual void onVersion(int index) = 0;
    virtual bool openDirect(const CHBString &fileName) = 0;
    virtual bool open(CGFileResource *resource) = 0;
    virtual bool close(CGFileResource *resource) = 0;
    virtual void releaseMemory() = 0;
    virtual void checkBusy() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void updateLayers(int index, CHBList<CGLayerInfo> *layers) = 0;

    int m_4;
    int m_changed;
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();

    int m_4[4];
};

class CGHydraServerStub {
public:
    CGHydraServerStub();
    virtual ~CGHydraServerStub();
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void sendMatchedPosition(const SGMatchedPosition &position) = 0;
    virtual void sendContainerChange(const SGContainerChange &change) = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void responseTestOpenFromFile(const int &request, const int &result) = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void responseGetExtendedElementInformation(const int &request, const CHBList<SGElementText> &texts) = 0;
    virtual void responseMatchedPosition(const int &request, const SGMatchedPosition &position) = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    void rejectRequest(unsigned id) __asm__("FUN_08c88194");
    void notifyAttribute(unsigned identifier) __asm__("FUN_08c88ea8");
    CHBList<CGLayerInfo> &getLayers() { return m_layers; }
    void setResourceVersion(int version)
    {
        m_resourceVersion = version;
        notifyAttribute(0xc0000004);
    }

    int m_4[26];
    CHBList<CGLayerInfo> m_layers;
    int m_1c0[31];
    SGArea m_navigableArea;
    int m_resourceVersion;
    int m_250[5];
};

struct SGHeapStatistic {
    enum { TimeAmount = 5 };

    SGHeapStatistic(CHBTimerListener *listener) : m_timer(listener) {}

    CHBTimer m_timer;
    int m_times[TimeAmount];
    int m_count;
};

class CGHydraServer : public CHBObject, public CGHydraServerStub, public CHBTimerListener {
public:
    enum { FirstBusyHandler = 3, LastBusyHandler = 3, LayerHandlerAmount = 14 };

    CGHydraServer();
    void processTimerEvent(CHBTimerEvent *event) __asm__("FUN_080b0390");
    bool open(CGFileResource *resource) __asm__("FUN_080b10a4");
    void close(CGFileResource *resource) __asm__("FUN_080b1018");
    void startResourceCheckTimer() __asm__("FUN_080af90c");
    void updateLayers() __asm__("FUN_080b16d0");
    void addResourceNamePattern(const CHBString &pattern) __asm__("FUN_080b0810");
    void sendResourceEvent() __asm__("FUN_080b0ef4");
    void sendLayerEvent() __asm__("FUN_080b0fe4");
    void requestTestOpenFromFile(const int &request, const CHBString &fileName) __asm__("FUN_080b1a8c");
    void responseContainersInArea(int token, int client, const CHBList<SGContainerElement> &containers)
        __asm__("FUN_080af298");
    void errorGetContainersInArea(int token) __asm__("FUN_080af2cc");
    void responseSingleContainer(int token, int client, const SGSingleContainer &container) __asm__("FUN_080af3a4");
    void errorGetSingleContainer(int token) __asm__("FUN_080af3d8");
    void responseMultipleContainers(int token, int client, const CHBList<SGSingleContainer> &containers)
        __asm__("FUN_080af410");
    void errorGetMultipleContainers(int token) __asm__("FUN_080af444");
    void registerController(CGController *controller, unsigned type) __asm__("FUN_080af7c0");
    bool isBusy(int type) __asm__("FUN_080af974");
    void printThreads() __asm__("FUN_080aef60");
    void deregisterController(CGController *controller) __asm__("FUN_080af888");

    unsigned m_heapBaseHint;
    CHBSharedMemory *m_sharedMemory;
    void *m_heapBase;
    CHeapManagement *m_heapManagement;
    CGTaskQueue *m_taskQueue;
    CGLayerHandler *m_layerHandlers[LayerHandlerAmount];
    int m_layerVersions[LayerHandlerAmount];
    int m_layerCounts[LayerHandlerAmount];
    CGPointerList<CGResourceAdministrator> m_resourceAdministrators;
    CHBStringList m_resourceNamePatterns;
    CHBTimer m_resourceTimer;
    int m_884;
    short m_888;
    SGHeapStatistic m_heapStatistic;
    CHBTimer m_busyTimer;
    unsigned m_busyEnd;
    int m_isBusy;
};

#endif
