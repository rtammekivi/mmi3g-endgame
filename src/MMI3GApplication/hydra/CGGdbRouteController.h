#ifndef CGGDBROUTECONTROLLER_H
#define CGGDBROUTECONTROLLER_H

#pragma interface

#include "CGGdbCarPosController.h"
#include "CGGdbController.h"
#include "CGnSystem.h"
#include "CGnTrace.h"
#include "CGTask.h"
#include "CGTaskQueue.h"
#include "CHeapReference.h"

class CGGdbMostRouteProvider;
class CGGdbRoutePosition;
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

struct SGRawRoutePoints {
    int count() const { return m_amount; }

    int m_0[11];
    int m_amount;
    int m_48;
    int m_offset;
};

struct SGRawRoutePosition {
    int m_isValid;
    int m_offset;
};

class CGGdbRawPath {
public:
    void calculateArea() __asm__("FUN_08ca90ec");
    int isTransferring() const { return m_isTransferring; }
    int isObsolete() const { return m_isObsolete; }
    int getRouteId() const { return m_routeId; }
    int getLastPoint() const { return m_points.count() - 1; }

    int m_0;
    int m_routeId;
    int m_routeType;
    int m_12;
    int m_isTransferring;
    int m_isObsolete;
    int m_24[10];
    SGRawRoutePoints m_points;
    int m_isAreaValid;
    SGArea m_area;
    int m_168;
    SGRawRoutePosition m_position;
};

class CGGdbRawRoute : public CHeapObject {
public:
    CGGdbRawRoute();
    void addReference() __asm__("FUN_08cbc27c");

    CGGdbRawPath m_path;
};

class CGGdbConvertedRoute : public CHeapObject {
public:
    CGGdbConvertedRoute();
    void copy(CGGdbConvertedRoute *other) __asm__("FUN_08cc12c4");
    void complete() __asm__("FUN_08cc20f0");
    int getLineAmount() const { return m_lineAmount; }

    int m_pointAmount;
    int m_lineAmount;
    int m_36;
    int m_isComplete;
};

class CGGdbRawRouteReference : public CHeapReference {
public:
    CGGdbRawRouteReference();
    CGGdbRawRouteReference(const CGGdbRawRouteReference &other);
    CGGdbRawRouteReference &operator=(const CGGdbRawRouteReference &other) __asm__("FUN_08cbbe0c");
    int isValid() const { return m_object != 0; }
    int operator!=(const CGGdbRawRouteReference &other) const { return m_object != other.m_object; }
    CGGdbRawRoute *operator->() const { return static_cast<CGGdbRawRoute *>(m_object); }
};

class CGGdbConvertedRouteReference : public CHeapReference {
public:
    CGGdbConvertedRouteReference();
    int isValid() const { return m_object != 0; }
    CGGdbConvertedRoute *operator->() const { return static_cast<CGGdbConvertedRoute *>(m_object); }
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
    int getRouteId() const { return m_rawRouteId; }
    short getLevel() const { return m_level; }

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

struct SGRawCarPosition {
    unsigned m_time;
    int m_offset;
    int m_latitude;
    int m_longitude;
    int m_speed;
    unsigned char m_isAbsolute;
};

template <class T> struct CGGdbList : CHBList<T> {
    void removeLast() { this->m_count = this->m_count > 0 ? this->m_count - 1 : 0; }
};

class CGGdbRouteReceiver {
public:
    virtual bool onRouteChanged(const SGRouteKey &key, int state) = 0;
};

class CGGdbRouteTileBuilder {
public:
    CGGdbRouteTileBuilder(CGGdbDatabase *gdb);
    ~CGGdbRouteTileBuilder();

    CGGdbDatabaseReference m_gdb;
    int m_4[87];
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
    virtual bool getMatchedPositionOnRoute(int token, unsigned layer, const SGMatchedPosition &position)
        __asm__("FUN_08c917d4");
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
    void handleCarPosition(const SGPoint &point, short angle, const SGRawCarPosition &position, int source)
        __asm__("FUN_08c91314");
    bool isSimulationActive() __asm__("FUN_08c9089c");
    void checkProviders() __asm__("FUN_08c90944");
    void removeConversionTask(int index) __asm__("FUN_08c9219c");
    void handleConversionTasks() __asm__("FUN_08c922e8");
    void addConversionTasks(CGGdbDatabase *gdb, const SGRouteKey &key, const CGGdbRawRouteReference &rawRoute,
                            const CGGdbRawRouteReference &previousRoute) __asm__("FUN_08c92e70");

    void completeConvertRoute(SGGdbRouteConversion &conversion, CGGdbRawRouteReference &rawRoute)
        __asm__("FUN_08c9270c");

    int isConversionRunning() const { return m_isConversionRunning; }
    CGGdbRouteReceiver *getRouteReceiver() { return this; }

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
