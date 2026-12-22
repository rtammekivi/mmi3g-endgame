#ifndef CGLITCONTROLLER_H
#define CGLITCONTROLLER_H

#pragma interface

#include "CGController.h"
#include "CGLoader.h"
#include "CGnSystem.h"
#include "CGnTrace.h"
#include "CGTask.h"
#include "CGTaskQueue.h"
#include "CHeapLock.h"
#include "CHeapReference.h"

class CISLitDirectory;
class CISLitTiles;

class CISLitDirectoryReference : public CHeapReference {
public:
    CISLitDirectoryReference();
    CISLitDirectoryReference(const CISLitDirectoryReference &other);
    CISLitDirectoryReference &operator=(const CISLitDirectoryReference &other) __asm__("FUN_08cc4e00");
    int isValid() const { return m_object != 0; }
    CISLitDirectory *get() const { return (CISLitDirectory *)m_object; }
    CISLitDirectory *operator->() const { return (CISLitDirectory *)m_object; }
};

class CISLitTilesReference : public CHeapReference {
public:
    CISLitTilesReference();
    CISLitTilesReference(const CISLitTilesReference &other);
    CISLitTilesReference &operator=(const CISLitTilesReference &other) __asm__("FUN_08cdd3fc");
    int isValid() const { return m_object != 0; }
    CISLitTiles *get() const __asm__("FUN_08cdd424");
};

class CGLitLoaderReference : public CHeapReference {
public:
    int isValid() const { return m_object != 0; }
    CGLoader *operator->() const { return static_cast<CGLoader *>(m_object); }
};

int getTilesIdentifier(const CISLitTiles *tiles) __asm__("FUN_08c9c72c");
char *getObjectOffset(int count) __asm__("FUN_08c9c712");
int getLayerAmount(const CISLitTiles *tiles) __asm__("FUN_08c9c720");
int getElementClasses(const CISLitTiles *tiles, unsigned short layer, int maximum, unsigned short *classes,
                      unsigned short first) __asm__("FUN_08cdd75c");
unsigned short getLanguage(const CGHydraServer *server) __asm__("FUN_08c9c708");
int hasReferences(const char *object) __asm__("FUN_08c9c718");
bool releaseContainer(char *object) __asm__("FUN_08cdf328");

enum { MaximumLitDatabaseAmount = 4, MaximumLitResourceAmount = 16 };

struct SGLitDatabase {
    CGLitLoaderReference m_loader;
    CISLitDirectoryReference m_litDirectory;
    CISLitTilesReference m_litTiles;
    unsigned short m_firstLayer;
    unsigned short m_layerAmount;
};

class CGLitController : public CGController {
public:
    CGLitController(CGHydraServer *server);
    virtual ~CGLitController();
    virtual void destroy() __asm__("FUN_08c9c914");
    virtual void printVersionInformation(int type) __asm__("FUN_08c9c98c");
    virtual bool open(CGFileResource *resource) __asm__("FUN_08c9cb50");
    virtual bool close(CGFileResource *resource) __asm__("FUN_08c9d65c");
    virtual void requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area)
        __asm__("FUN_08c9d17c");
    virtual void requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container)
        __asm__("FUN_08c9d2c8");
    virtual void requestGetMultipleContainers(int token, int client, unsigned layer,
                                              CHBList<unsigned long long> containers) __asm__("FUN_08c9d7e0");
    virtual void requestFreeContainer(const SGSingleContainer &container) __asm__("FUN_08c9d478");
    virtual void getLayers(unsigned type, CHBList<CGLayerInfo> &layers) __asm__("FUN_08c9dab8");
    virtual void getElementIds(const CHBList<SGElementHandle> &handles, CHBList<int> &ids) __asm__("FUN_08c9df30");
    virtual void getElementHandles(unsigned layer, CHBList<SGElementHandle> &handles) __asm__("FUN_08c9e294");
    virtual void requestGetExtendedElementInformation(const int &token, const unsigned &layer,
                                                      const unsigned long long &container, const int &elementIndex,
                                                      const CHBList<unsigned short> &types) __asm__("FUN_08c9d4f4");

    static CGLitController *create(CGHydraServer *server) __asm__("FUN_08c9da14");
    int findDatabaseForLayerHandle(unsigned layer) __asm__("FUN_08c9d13c");
    void responseGetContainersInArea(int token, int client, const CHBList<SGContainerElement> &containers, int success)
        __asm__("FUN_08c9d29c");
    void responseGetSingleContainer(int token, int client, const SGSingleContainer &container, int success)
        __asm__("FUN_08c9d3f4");
    void responseGetMultipleContainers(int token, int client, const CHBList<SGSingleContainer> &containers,
                                       int success) __asm__("FUN_08c9d420");
    void responseGetExtendedElementInformation(const int &token, CHBList<SGElementText> texts, int success)
        __asm__("FUN_08c9d62c");

    CGTaskQueue *m_taskQueue;
    SGLitDatabase m_databases[MaximumLitDatabaseAmount];
    unsigned char m_databaseAmount;
    CMutex m_mutex;
    unsigned short m_nextLayer;
};

#endif
