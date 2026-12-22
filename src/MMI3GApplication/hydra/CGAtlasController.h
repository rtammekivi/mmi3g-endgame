#ifndef CGATLASCONTROLLER_H
#define CGATLASCONTROLLER_H

#pragma interface

#include "CGController.h"
#include "CGHydraInterface.h"
#include "CGHydraServer.h"
#include "CGFileResource.h"
#include "CGLoader.h"
#include "CGnSystem.h"
#include "CGnTrace.h"
#include "CGTask.h"
#include "CGTaskQueue.h"
#include "CHeapObject.h"
#include "CHeapReference.h"

enum { GnChange = 64 };

class CGAtlasController;
class CGAtlasGetContainerTask;
class CGAtlasGetContainersInAreaTask;
class CGAtlasGetSurfaceContainerTask;
class CGAtlasGetSurfaceContainersInAreaTask;

bool createDatabase(CHeapManagement *heap, COrionLoader *loader, CHeapReference &database) __asm__("FUN_08cdff5c");
bool createSurfaceModule(CHeapManagement *heap, CHeapReference &database, CHeapReference &surface)
    __asm__("FUN_08ca70f0");
bool createSoarTerrainModule(CHeapManagement *heap, CHeapReference &database, CHeapReference &soarTerrain)
    __asm__("FUN_08ca69a0");
void openOrion() __asm__("FUN_08ca76a4");
void closeOrion() __asm__("FUN_08ca76e8");

enum { MaximumDatabaseAmount = 4, MaximumResourceAmount = 16 };

struct SGAtlasDatabase {
    enum State { Closed = 0, Opening = 1, Ready = 2, Closing = 3 };

    CGLoader *loader() const { return static_cast<CGLoader *>(m_loader.m_object); }

    unsigned char m_index;
    unsigned char m_state;
    int m_requestCount;
    unsigned long long m_timestamp;
    CHeapReference m_loader;
    CHeapReference m_database;
    CHeapReference m_surface;
    CHeapReference m_soarTerrain;
};

class CGAtlasController : public CGController {
public:
    CGAtlasController(CGHydraServer *server);
    virtual ~CGAtlasController();
    virtual void destroy() __asm__("FUN_08c8c5a0");
    virtual void printVersionInformation(int type) __asm__("FUN_08c8c61c");
    virtual bool open(CGFileResource *resource) __asm__("FUN_08c8d000");
    virtual bool close(CGFileResource *resource) __asm__("FUN_08c8c75c");
    virtual void requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area)
        __asm__("FUN_08c8c854");
    virtual void requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container)
        __asm__("FUN_08c8daec");
    virtual void requestGetMultipleContainers(int token, int client, unsigned layer,
                                              CHBList<unsigned long long> containers) __asm__("FUN_08c8cb8c");
    virtual void requestFreeContainer(const SGSingleContainer &container) __asm__("FUN_08c8ce04");
    virtual void getLayers(unsigned type, CHBList<CGLayerInfo> &layers) __asm__("FUN_08c8dda8");
    virtual bool openModules(CHeapManagement *heap, SGAtlasDatabase *database) __asm__("FUN_08c8ce94");

    static bool create(CGHydraServer *server, CGAtlasController *&controller) __asm__("FUN_08c8d984");
    void completeGetContainersInArea(CGAtlasGetContainersInAreaTask *task) __asm__("FUN_08c8cac0");
    void completeGetSurfaceContainersInArea(CGAtlasGetSurfaceContainersInAreaTask *task) __asm__("FUN_08c8cb28");
    void completeGetSurfaceContainer(CGAtlasGetSurfaceContainerTask *task) __asm__("FUN_08c8d7a4");
    void completeGetContainer(CGAtlasGetContainerTask *task) __asm__("FUN_08c8d854");

    CHBMutexPair m_mutex;
    CGTaskQueue *m_taskQueue;
    SGAtlasDatabase m_databases[MaximumDatabaseAmount];
};

inline unsigned getHigh(const unsigned long long &value)
{
    return value >> 32;
}

inline unsigned getLow(const unsigned long long &value)
{
    return value;
}

template <class T> inline void removeAll(CHBList<T> &list)
{
    if (list.count() > 0)
        list.remove(0, list.count() - 1);
}

#endif
