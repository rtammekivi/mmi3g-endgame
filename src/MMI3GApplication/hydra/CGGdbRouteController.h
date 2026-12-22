#ifndef CGGDBROUTECONTROLLER_H
#define CGGDBROUTECONTROLLER_H

#pragma interface

#include "CGGdbController.h"
#include "CGnSystem.h"
#include "CGnTrace.h"
#include "CGTask.h"
#include "CGTaskQueue.h"
#include "CHeapReference.h"

class CGGdbCarPosController;
class CGGdbMostRouteProvider;
class CGGdbRoutePositionTask;
class CGGdbRouteTileBuilder;

class CGGdbRouteAdministratorReference : public CHeapReference {
public:
    bool isNull() const { return m_object == 0; }
};

struct SGRawRoutePoint {
    int m_x;
    int m_y;
    int m_z;
};

class CGGdbRawPath {
public:
    void calculateArea() __asm__("FUN_08ca90ec");

    int m_0;
    int m_routeId;
    int m_routeType;
    int m_12[24];
    int m_pointAmount;
    int m_112;
    int m_pointOffset;
    int m_isAreaValid;
    SGArea m_area;
};

class CGGdbRawRoute : public CHeapObject {
public:
    CGGdbRawRoute();

    CGGdbRawPath m_path;
};

class CGGdbConvertedRoute : public CHeapObject {
public:
    CGGdbConvertedRoute();
    int m_pointAmount;
};

class CGGdbRawRouteReference : public CHeapReference {
public:
    CGGdbRawRouteReference();
    CGGdbRawRouteReference &operator=(const CGGdbRawRouteReference &other) __asm__("FUN_08cbbe0c");
    CGGdbRawRoute *operator->() const { return static_cast<CGGdbRawRoute *>(m_object); }
};

class CGGdbConvertedRouteReference : public CHeapReference {
public:
    CGGdbConvertedRouteReference();
};

struct SGGdbRouteLayer {
    SGRouteKey m_key;
    CGGdbRawRouteReference m_rawRoute;
    unsigned short m_firstLayer;
    unsigned short m_layerAmount;
};

struct SGGdbRouteConversion {
    SGGdbRouteConversion();
    void reset() __asm__("FUN_08c90204");
    void resetReusedRoute() __asm__("FUN_08c901bc");

    int m_0;
    int m_4;
    int m_8;
    SGRouteKey m_key;
    int m_rawRouteId;
    short m_level;
    CGGdbConvertedRouteReference m_route;
    int m_startTime;
    CGBoundingBox m_bounding;
    int m_64;
    CGGdbConvertedRouteReference m_reusedRoute;
    int m_firstRawPoint;
    int m_lastRawPoint;
    int m_firstPoint;
    int m_lastPoint;
    int m_rawOffset;
};

template <class T> struct CGGdbList : CHBList<T> {
    void removeLast() { this->m_count = this->m_count > 0 ? this->m_count - 1 : 0; }
};

class CGGdbRouteReceiver {
public:
    virtual bool onRouteChanged(const SGRouteKey &key, int state) = 0;
};

class CGGdbMostRouteProvider {
public:
    static bool create(CGGdbMostRouteProvider *&provider, CGGdbRouteController *controller, unsigned char navId)
        __asm__("FUN_08c9943c");
    static void destroy(CGGdbMostRouteProvider *&provider) __asm__("FUN_08c983c4");
    CGGdbRouteAdministratorReference getRouteAdministrator(int type) __asm__("FUN_08c9a610");
    void checkBusy() __asm__("FUN_08c9a48c");
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual bool setPositionUpdateFrequency(unsigned interval);
};

class CGGdbCarPosController {
public:
    ~CGGdbCarPosController();
    void setPreferredScale(unsigned scale) __asm__("FUN_08c968f0");
};

class CGGdbRoutePosition {
public:
    virtual ~CGGdbRoutePosition();
    void setUpdateFrequency(unsigned interval) __asm__("FUN_08c9c030");
    void onClose() __asm__("FUN_08c9bfd8");
};

class CGGdbRouteTileBuilder {
public:
    ~CGGdbRouteTileBuilder();
};

int getRawRoute(CHeapObject *administrator, const SGRouteKey &key, CHeapReference &rawRoute) __asm__("FUN_08cbb368");

enum { MaximumNavInstances = 2 };

class CGGdbRouteController : public CGController, public CGGdbRouteReceiver {
public:
    CGGdbRouteController(CGHydraServer *server, CGGdbController *gdbController);
    virtual ~CGGdbRouteController();
    virtual void destroy() __asm__("FUN_08c90260");
    virtual bool openDirect(const CHBString &fileName) __asm__("FUN_08c90504");
    virtual bool close(CGFileResource *resource) __asm__("FUN_08c911a8");
    virtual void releaseMemory() __asm__("FUN_08c92c00");
    virtual void checkBusy() __asm__("FUN_08c92bc0");
    virtual void requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area)
        __asm__("FUN_08c91e70");
    virtual void requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container)
        __asm__("FUN_08c91c20");
    virtual void requestGetMultipleContainers(int token, int client, unsigned layer,
                                              CHBList<unsigned long long> containers) __asm__("FUN_08c90624");
    virtual void requestFreeContainer(const SGSingleContainer &container) __asm__("FUN_08c90694");
    virtual bool requestSetPreferredScale(unsigned scale) __asm__("FUN_08c90844");
    virtual bool requestSetPositionUpdateFrequency(unsigned interval) __asm__("FUN_08c90864");
    virtual void getLayers(unsigned type, CHBList<CGLayerInfo> &layers) __asm__("FUN_08c93780");
    virtual void slot20() __asm__("FUN_08c917d4");
    virtual bool onRouteChanged(const SGRouteKey &key, int state) __asm__("FUN_08c933c8");

    static void create(CGHydraServer *server, CGGdbController *gdbController, CGGdbRouteController *&controller)
        __asm__("FUN_08c90e1c");
    void responseContainersInArea(int token, int client, const CHBList<SGContainerElement> &containers, int success)
        __asm__("FUN_08c905cc");
    void responseSingleContainer(int token, int client, const SGSingleContainer &container, int success)
        __asm__("FUN_08c905f8");
    bool addRouteProvider(unsigned char navId, bool providesPosition) __asm__("FUN_08c902f8");
    int findProvider(unsigned char navId) __asm__("FUN_08c90594");
    int findRoute(const SGRouteKey &key) __asm__("FUN_08c912a4");
    int findLayer(unsigned short layer) __asm__("FUN_08c91774");
    bool getRoute(const SGRouteKey &key, CHeapReference &rawRoute) __asm__("FUN_08c908c0");
    void checkProviders() __asm__("FUN_08c90944");
    void removeConversionTask(int index) __asm__("FUN_08c9219c");
    void handleConversionTasks() __asm__("FUN_08c922e8");

    CGTaskQueue *m_convertTaskQueue;
    CGTaskQueue *m_matchTaskQueue;
    CGGdbController *m_gdbController;
    CGGdbRoutePosition *m_routePosition;
    CGGdbCarPosController *m_carPosController;
    unsigned char m_navIds[MaximumNavInstances];
    CGGdbMostRouteProvider *m_providers[MaximumNavInstances];
    CGGdbMostRouteProvider *m_positionProvider;
    unsigned short m_providerAmount;
    unsigned short m_nextLayer;
    CGGdbRouteTileBuilder *m_tileBuilder;
    CGGdbList<SGGdbRouteLayer> m_routes;
    CGGdbList<SGGdbRouteConversion> m_conversions;
    int m_isConversionRunning;
};

#endif
