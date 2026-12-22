#ifndef CGTRAILCONTROLLER_H
#define CGTRAILCONTROLLER_H

#pragma interface

#include "../hb/CGHydraServer.h"
#include "CGHeapObject.h"

class CMostTrackpoint {
public:
    CMostTrackpoint();
    ~CMostTrackpoint();

private:
    int m_0[8];
};

class CMostTrackpointList {
public:
    CMostTrackpointList();
    ~CMostTrackpointList();

private:
    int m_0[42];
};

class CMostTrailDevice {
public:
    ~CMostTrailDevice();
    int latestTrackpoint(CMostTrackpoint &trackpoint) __asm__("FUN_08e27db8");
    void requestTrackpoints(int first, int count, int fields, CMostTrackpointList &list) __asm__("FUN_08e2755c");

private:
    int m_0[47];
};

class CMostTrailNumber {
public:
    unsigned value() const __asm__("FUN_0809d514");
};

class CMostTrailInfo {
public:
    const CMostTrailNumber &first() const { return *reinterpret_cast<const CMostTrailNumber *>(m_0 + 424); }
    const CMostTrailNumber &size() const { return *reinterpret_cast<const CMostTrailNumber *>(m_0 + 448); }

private:
    char m_0[480];
};

class CMostTrailClient {
public:
    CMostTrailInfo *info() const __asm__("FUN_081a91ec");
};

class CTrailTimer {
public:
    ~CTrailTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");

private:
    int m_0[4];
};

class CTrailDeviceListener {
public:
    virtual ~CTrailDeviceListener();
    virtual void device2();
    virtual void device3();
    virtual void device4();

private:
    int m_4[3];
};

class CTrailTimerListener {
public:
    virtual ~CTrailTimerListener();

private:
    int m_4[3];
};

class CGTrailController;

class CGMostTrailSotCom : public CTrailDeviceListener, public CTrailTimerListener {
public:
    virtual ~CGMostTrailSotCom();
    static void destroy(CGMostTrailSotCom *trail) __asm__("FUN_08ca49ec");
    void attach() __asm__("FUN_08ca4b24");
    void detach() __asm__("FUN_08ca4be0");
    void processEvent(const void *event) __asm__("FUN_08ca4a54");
    void processTrackInfo() __asm__("FUN_08ca4c9c");
    void processTrackpointLatest() __asm__("FUN_08ca4e88");
    int requestTrackpoints(int first, int count) __asm__("FUN_08ca5500");
    int requestMemoryUtilisation(int size) __asm__("FUN_08ca5578");

private:
    CGTrailController *m_controller;
    CMostTrailClient *m_client;
    CMostTrailDevice m_device;
    CTrailTimer m_timer;
    int m_244;
    int m_248;
};

class CMostTrailList {
public:
    ~CMostTrailList();
    int size() const { return m_count; }
    CGMostTrailSotCom *&at(int index) __asm__("FUN_0805f3e4");

private:
    int m_count;
    int m_4[4];
};

class CTrailMutex {
public:
    ~CTrailMutex();

private:
    int m_0[2];
};

class CGHydraController {
public:
    virtual ~CGHydraController();

private:
    int m_4[2];
};

struct STrailCapacity {
    int m_0[11];
    int m_first;
    int m_last;
    int m_next;
    int m_count;
    int m_pending;
};

class CGTrailController : public CGHydraController {
public:
    virtual ~CGTrailController();
    void resetTrackpoints() __asm__("FUN_08ca15f2");
    void releaseTrackpoints() __asm__("FUN_08ca1ac4");
    void notifyTrackInfo(unsigned first, unsigned size) __asm__("FUN_08ca1d64");
    int requestMemoryUtilisation(int size) __asm__("FUN_08ca2ae8");
    int requestTrackpoints(int first, int count) __asm__("FUN_08ca2b80");
    void notifyNewLatestTrackpoint(const CMostTrackpoint &trackpoint) __asm__("FUN_08ca2f94");
    void detachTrails() __asm__("FUN_08ca42f4");
    void attachTrails() __asm__("FUN_08ca4338");
    void updateTrails() __asm__("FUN_08ca437c");
    void notifyLogDevOperabilityChanged(int isOperable) __asm__("FUN_08ca4398");
    void notifyLogDevConnectionChanged(int isConnected) __asm__("FUN_08ca4414");

private:
    CTrailMutex m_mutex;
    CMostTrailList m_trails;
    int m_isOperable;
    int m_isConnected;
    int m_48[10];
    CMostTrackpoint m_first;
    CMostTrackpoint m_latest;
    CMostTrackpoint m_current;
    int m_184[81];
    int m_508;
    int m_512[8];
    CGHeapReference m_tile;
    CGHeapReference m_nextTile;
};

#endif
