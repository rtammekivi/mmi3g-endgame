#ifndef CGGDBCONTROLLER_H
#define CGGDBCONTROLLER_H

#pragma interface

#include "CGController.h"
#include "CGGdbCarPosController.h"
#include "CGnSystem.h"
#include "CGnTrace.h"
#include "CGLoader.h"
#include "CGTask.h"
#include "CGTaskQueue.h"
#include "CHeapReference.h"

class CGGdbBlobTable;
class CGGdbController;
class CGGdbGetContainersInAreaTask;
class CGGdbGetSingleContainerTask;
class CGGdbRouteController;

struct CGGdbLevel {
    int m_0[12];
    unsigned m_minimumScale;
    unsigned m_maximumScale;
    int m_56[21];
    int m_labelAmount;
};

class CGGdbDatabase : public CHeapObject {
public:
    CGGdbDatabase();
    CGGdbLevel *getLevel(int index) __asm__("FUN_08cb2920");
    bool getProperty(const char *name, const char **data, unsigned short *size) __asm__("FUN_08cb3228");
    int findLevel(int scale) __asm__("FUN_08cb2958");
    int getId() const { return m_id; }
    int getVersion() const { return m_version; }
    int getLevelAmount() const { return m_levelAmount; }
    const char *getXacId() __asm__("FUN_08cb3a28");
    const char *getXacName() __asm__("FUN_08cb3a30");
    int getLeft() __asm__("FUN_08cb3a38");
    int getTop() __asm__("FUN_08cb3a40");
    int getRight() __asm__("FUN_08cb3a48");
    int getBottom() __asm__("FUN_08cb3a50");

    int m_28[219];
    int m_version;
    int m_908[69];
    int m_id;
    short m_levelAmount;
    short m_1190;
    int m_1192[101];
    unsigned m_flags;
    int m_1600[3];
    CGGdbBlobTable *m_blobTable;
};

class CGGdbDatabaseReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    bool isNull() const { return m_object == 0; }
    CGGdbDatabase *get() const { return static_cast<CGGdbDatabase *>(m_object); }
};

class CGLoaderReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    CGLoader *get() const { return static_cast<CGLoader *>(m_object); }
};

class CGGdbRasterBlobReference : public CHeapReference {
public:
    int contains(int x, int y) __asm__("FUN_08ca9e60");
    int getBounding(SGArea &bounding) const __asm__("FUN_08ca9dd0");
    int isValid() const { return m_object != 0; }
};

struct SGGdbDatabase {
    enum State { Closed = 0, Opening = 1, Ready = 2, Closing = 3 };

    void reset()
    {
        m_state = Closed;
        m_requestCount = 0;
        m_8 = 0;
        m_loader.release();
        m_database.release();
        m_firstLayer = 0;
        m_areaStyles.clear();
        m_lineStyles.clear();
        m_pointStyles.clear();
        m_roadIcons.clear();
    }

    unsigned char m_state;
    int m_requestCount;
    int m_8;
    CGLoaderReference m_loader;
    CGGdbDatabaseReference m_database;
    CGGdbRasterBlobReference m_rasterBlob;
    SGArea m_bounding;
    int m_firstLayer;
    CHBStringList m_areaStyles;
    CHBStringList m_lineStyles;
    CHBStringList m_pointStyles;
    CHBStringList m_roadIcons;
};

class CGGdbController : public CGController {
public:
    enum { MaximumDatabaseAmount = 4 };

    CGGdbController(CGHydraServer *server);
    virtual ~CGGdbController();
    virtual void destroy() __asm__("FUN_08c93aec");
    virtual void printVersionInformation(int type) __asm__("FUN_08c93be8");
    virtual bool open(CGFileResource *resource) __asm__("FUN_08c95150");
    virtual bool close(CGFileResource *resource) __asm__("FUN_08c949d4");
    virtual void requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area)
        __asm__("FUN_08c93e5c");
    virtual void requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container)
        __asm__("FUN_08c9405c");
    virtual void requestFreeContainer(const SGSingleContainer &container) __asm__("FUN_08c942a8");
    virtual void getLayers(unsigned type, CHBList<CGLayerInfo> &layers) __asm__("FUN_08c94cf0");

    static bool create(CGHydraServer *server, CGGdbController *&controller) __asm__("FUN_08c94874");
    void setRouteController(CGGdbRouteController *controller) __asm__("FUN_08c944d0");
    void completeGetContainersInArea(CGGdbGetContainersInAreaTask *task) __asm__("FUN_08c93fec");
    void completeGetSingleContainer(CGGdbGetSingleContainerTask *task) __asm__("FUN_08c94230");
    bool isInRaster(const SGPoint &point) __asm__("FUN_08c93dd4");
    CGGdbDatabaseReference getDatabase(int *index) __asm__("FUN_08c9433c");
    CGGdbDatabaseReference getFirstLevel(int *level, unsigned *layer) __asm__("FUN_08c943c8");
    CGGdbDatabaseReference getPreferredLevel(int *level, unsigned *layer) __asm__("FUN_08c94440");

    void getStylesFromProperty(const CGGdbDatabaseReference &database, const char *property, CHBStringList &styles)
        __asm__("FUN_08c95044");
    bool executeGetContainersInArea(CGGdbGetContainersInAreaTask *task) __asm__("FUN_08c9586c");

    CHBMutexPair m_mutex;
    CGTaskQueue *m_taskQueue;
    SGGdbDatabase m_databases[MaximumDatabaseAmount];
    short m_nextLayer;
    CGGdbRouteController *m_routeController;
    unsigned char m_databaseAmount;
};

inline unsigned makeLayerHandle(unsigned char index, unsigned short level)
{
    unsigned handle = index << 16 | 0x1000000;
    handle |= level;
    return handle;
}

int getPreferredScale(CGHydraServer *server) __asm__("FUN_08c93ae4");

class CGGdbGetContainersInAreaTask : public CGTask {
public:
    CGGdbGetContainersInAreaTask(CGGdbController *controller, SGGdbDatabase *database);
    virtual ~CGGdbGetContainersInAreaTask();
    virtual bool execute() __asm__("FUN_08c981b0");
    virtual void complete() __asm__("FUN_08c981c8");

    static bool create(CGGdbController *controller, SGGdbDatabase *database, int token, int client, unsigned layer,
                       const CHBList<SGPoint> &area, CGGdbGetContainersInAreaTask *&task) __asm__("FUN_08c982c4");

    int getToken() const { return m_token; }
    int getClient() const { return m_client; }

    CGGdbController *m_controller;
    SGGdbDatabase *m_database;
    int m_token;
    int m_client;
    unsigned m_layer;
    CHBList<SGPoint> m_area;
    int m_result;
    CHBList<SGContainerElement> m_containers;
};

class CGGdbGetSingleContainerTask : public CGTask {
public:
    CGGdbGetSingleContainerTask(CGGdbController *controller, SGGdbDatabase *database)
        : m_controller(controller), m_database(database), m_token(0), m_client(0), m_layer(0), m_position(0), m_result(0)
    {
        CGnTraceNull trace;
        memset(&m_container, 0, sizeof(m_container));
        m_container.m_type = 0;
    }
    virtual ~CGGdbGetSingleContainerTask();
    virtual bool execute() __asm__("FUN_08c97ed0");
    virtual void complete() __asm__("FUN_08c97eb8");

    static bool create(CGGdbController *controller, SGGdbDatabase *database, int token, int client, unsigned layer,
                       unsigned long long container, CGGdbGetSingleContainerTask *&task) __asm__("FUN_08c97dbc");

    int getToken() const { return m_token; }
    int getClient() const { return m_client; }

    CGGdbController *m_controller;
    SGGdbDatabase *m_database;
    int m_token;
    int m_client;
    unsigned m_layer;
    unsigned long long m_position;
    int m_result;
    SGSingleContainer m_container;
};

#endif
