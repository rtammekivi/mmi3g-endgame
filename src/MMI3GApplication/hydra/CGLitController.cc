/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN7CHBListI11CGLayerInfoE6resizeEiRKS0_=0x080b151c _ZN7CHBListI11CGLayerInfoEixEi=0x080b034c _ZN9CHBStringC1EPKcj=0x08078018 memcpy=0x08049910 strchr=0x0804ce00 _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZNK9CHBString3midEi=0x0807923c stricmp=0x0804a764 strnicmp=0x0804c2bc _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN24CISLitDirectoryReferenceC1Ev=0x08cc4df8 _ZN20CISLitTilesReferenceC1Ev=0x08cdd3f4 _ZN24CISLitDirectoryReferenceC1ERKS_=0x08cc4e1c _ZN20CISLitTilesReferenceC1ERKS_=0x08cdd418 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CGControllerC2EP13CGHydraServer=0x0924669c _ZN12CGControllerD2Ev=0x092466b0 _ZN15CGLitControllerC1EP13CGHydraServer=0x08c9d924 _ZN15CGLitControllerD1Ev=0x08c9c730 _ZN15CGLitControllerD0Ev=0x08c9c81c _ZTV15CGLitController=0x09811e84 _ZN9CHeapLockC1ER6CMutex=0x080b8bb8 _ZN9CHeapLockD1Ev=0x080b8b88 _ZN6CMutexC1EPKc=0x080b63fc _ZN6CMutexD1Ev=0x080b6618 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIyEC1ERKS0_=0x080aff70 _ZN7CHBListIyED1Ev=0x080afab8 */
#define CHBSTRING_UNSIGNED_AT
#define CHBSTRING_SIZED_CTOR
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGLitTasks.h"

extern const CGnTraceContext traceDestroy __asm__("d_098129e0");
extern const CGnTraceContext traceVersion __asm__("d_098129ec");
extern const CGnTraceContext traceGetContainersInArea __asm__("d_09812a04");
extern const CGnTraceContext traceGetSingleContainer __asm__("d_09812a10");
extern const CGnTraceContext traceGetExtendedElementInformation __asm__("d_09812a1c");
extern const CGnTraceContext traceClose __asm__("d_09812a28");
extern const CGnTraceContext traceGetMultipleContainers __asm__("d_09812a34");
extern const CGnTraceContext traceController __asm__("d_09812a40");
extern const CGnTraceContext traceCreate __asm__("d_09812a4c");
extern const CGnTraceContext traceOpen __asm__("d_098129f8");
extern const char textDestroy[] __asm__("s_09811f70");
extern const char textInformation[] __asm__("s_09811fb4");
extern const char textMainVersion[] __asm__("s_09811fc4");
extern const char textLoaderVersion[] __asm__("s_09811fec");
extern const char textAccessVersion[] __asm__("s_09812018");
extern const char textTilesVersion[] __asm__("s_09812044");
extern const char textDatabase[] __asm__("s_09812074");
extern const char textResource[] __asm__("s_0981208c");
extern const char textStatus[] __asm__("s_0981212c");
extern const char textFalse[] __asm__("s_09812400");
extern const char textCanNotCreateTask[] __asm__("s_09812408");
extern const char textClosing[] __asm__("s_09812654");
extern const char textQueueName[] __asm__("s_098128d4");
extern const char textCanNotCreateQueue[] __asm__("s_098128e4");
extern const char textLitExtension[] __asm__("s_098120bc");
extern const char textLitExtensionPrefix[] __asm__("s_098120c4");
extern const char textCanNotGetHeap[] __asm__("s_098120c8");
extern const char textHeapNotNull[] __asm__("s_098120dc");
extern const char textOpening[] __asm__("s_098120ec");
extern const char textCanNotCreateLoader[] __asm__("s_09812114");
extern const char textAdding[] __asm__("s_09812134");
extern const char textNoLoader[] __asm__("s_09812158");
extern const char textLoaderNotNull[] __asm__("s_09812168");
extern const char textIncomplete[] __asm__("s_09812184");
extern const char textAvailableSize[] __asm__("s_0981219c");
extern const char textDirectoryOpened[] __asm__("s_098121b0");
extern const char textOpeningFailed[] __asm__("s_098121ec");
extern const char textCanNotInitializeTiles[] __asm__("s_0981220c");
extern const char textLitTiles[] __asm__("s_09812230");
extern const char textLateOverflow[] __asm__("s_09812240");
extern const char textNotTooManyDatabases[] __asm__("s_09812250");
extern const char textCreate[] __asm__("s_09812900");

template <> CHBList<unsigned long long>::CHBList(const CHBList<unsigned long long> &other);
template <> CHBList<unsigned long long>::~CHBList();

template <> void CHBList<CGLayerInfo>::resize(int n, const CGLayerInfo &fill);
template <> CGLayerInfo &CHBList<CGLayerInfo>::operator[](int i);

CGLitController::~CGLitController()
{
    CGnTraceNull trace;
    CHeapLock lock(m_mutex);
    for (unsigned char i = 0; i < m_databaseAmount; i++) {
        SGLitDatabase &database = m_databases[i];
        database.m_litTiles.release();
        database.m_litDirectory.release();
        if (database.m_loader.isValid())
            database.m_loader.release();
    }
    if (m_taskQueue) {
        m_taskQueue->destroy();
        m_taskQueue = 0;
    }
}

void CGLitController::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnStatus, (textDestroy));
    m_server->deregisterController(this);
    if (m_taskQueue) {
        m_taskQueue->destroy();
        m_taskQueue = 0;
    }
    delete this;
}

void CGLitController::printVersionInformation(int type)
{
    if (type == 4) {
        CGnTraceScope trace(&traceVersion);
        GN_TRACE(&traceVersion, GnStatus, (textInformation));
        GN_TRACE(&traceVersion, GnStatus, (textMainVersion));
        GN_TRACE(&traceVersion, GnStatus, (textLoaderVersion));
        GN_TRACE(&traceVersion, GnStatus, (textAccessVersion));
        GN_TRACE(&traceVersion, GnStatus, (textTilesVersion));
        for (unsigned char i = 0; i < MaximumLitDatabaseAmount; i++) {
            SGLitDatabase &database = m_databases[i];
            if (database.m_litDirectory.m_object && database.m_loader.m_object && database.m_litTiles.m_object) {
                GN_TRACE(&traceVersion, GnStatus,
                         (textDatabase, i, getTilesIdentifier(database.m_litTiles.get())));
                for (unsigned char j = 0; j < MaximumLitResourceAmount; j++) {
                    CGResource *resource = database.m_loader->getResource(j);
                    if (resource)
                        GN_TRACE(&traceVersion, GnStatus, (textResource, j, resource->m_name.c_str()));
                }
            }
        }
    }
}

int CGLitController::findDatabaseForLayerHandle(unsigned layer)
{
    CGnTraceNull trace;
    unsigned short index = layer;
    for (unsigned char i = 0; i < m_databaseAmount; i++) {
        if ((unsigned)(index - m_databases[i].m_firstLayer) < m_databases[i].m_layerAmount)
            return i;
    }
    return -1;
}

void CGLitController::requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area)
{
    CGnTraceScope trace(&traceGetContainersInArea);
    CHeapLock lock(m_mutex);
    GN_DEBUG();
    int index = findDatabaseForLayerHandle(layer);
    if (index < 0) {
        m_server->errorGetContainersInArea(token);
        return;
    }
    unsigned short layerIndex = layer - m_databases[index].m_firstLayer;
    CGTask *task = CGLitPoiContainersInAreaTask::create(this, token, client, area, layer, m_databases[index].m_litDirectory,
                                                        m_databases[index].m_litTiles, layerIndex);
    if (!(task && m_taskQueue && m_taskQueue->addTask(task))) {
        GN_ASSERT(&traceGetContainersInArea, GnError, 509, textFalse, (textCanNotCreateTask));
        m_server->errorGetContainersInArea(token);
        return;
    }
}

void CGLitController::responseGetContainersInArea(int token, int client, const CHBList<SGContainerElement> &containers,
                                                  int success)
{
    CGnTraceNull trace;
    GN_DEBUG();
    if (success)
        m_server->responseContainersInArea(token, client, containers);
    else
        m_server->errorGetContainersInArea(token);
}

void CGLitController::requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container)
{
    CGnTraceScope trace(&traceGetSingleContainer);
    CGnTraceNull request;
    CHeapLock lock(m_mutex);
    GN_DEBUG();
    int index = findDatabaseForLayerHandle(layer);
    if (index < 0) {
        m_server->errorGetSingleContainer(token);
        return;
    }
    void *heapBase = m_server->m_heapBase;
    CGTask *task = CGLitPoiGetContainerTask::create(this, token, client, layer, container,
                                                    m_databases[index].m_litDirectory, m_databases[index].m_litTiles,
                                                    index, heapBase);
    if (!(task && m_taskQueue && m_taskQueue->addTask(task))) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 568, textFalse, (textCanNotCreateTask));
        m_server->errorGetSingleContainer(token);
        return;
    }
}

void CGLitController::responseGetSingleContainer(int token, int client, const SGSingleContainer &container,
                                                 int success)
{
    CGnTraceNull trace;
    if (success)
        m_server->responseSingleContainer(token, client, container);
    else
        m_server->errorGetSingleContainer(token);
}

void CGLitController::responseGetMultipleContainers(int token, int client, const CHBList<SGSingleContainer> &containers,
                                                    int success)
{
    CGnTraceNull trace;
    GN_DEBUG();
    m_server->m_heapManagement->dump();
    if (success)
        m_server->responseMultipleContainers(token, client, containers);
    else
        m_server->errorGetMultipleContainers(token);
}

void CGLitController::requestFreeContainer(const SGSingleContainer &container)
{
    CGnTraceNull trace;
    GN_DEBUG();
    if (container.m_type == 4 && container.m_offset < m_server->m_heapBaseHint && (container.m_offset & 3) == 0) {
        char *object = (char *)m_server->m_heapBase + container.m_offset - (int)getObjectOffset(0);
        if (object[15] == 19 && hasReferences(object))
            releaseContainer(object);
        else
            m_server->m_heapManagement->dump();
    }
}

void CGLitController::requestGetExtendedElementInformation(const int &token, const unsigned &layer,
                                                          const unsigned long long &container, const int &elementIndex,
                                                          const CHBList<unsigned short> &types)
{
    CGnTraceScope trace(&traceGetExtendedElementInformation);
    CGnTraceNull request;
    CHeapLock lock(m_mutex);
    GN_DEBUG();
    int index = findDatabaseForLayerHandle(layer);
    if (index < 0) {
        m_server->rejectRequest(0x80000007);
        return;
    }
    CGTask *task = CGLitPoiExtendedElementInformationTask::create(this, token, layer, elementIndex, container,
                                                                  getLanguage(m_server),
                                                                  m_databases[index].m_litDirectory,
                                                                  m_databases[index].m_litTiles, types);
    if (!(task && m_taskQueue && m_taskQueue->addTask(task))) {
        GN_ASSERT(&traceGetExtendedElementInformation, GnError, 839, textFalse, (textCanNotCreateTask));
        m_server->rejectRequest(0x80000007);
        return;
    }
}

void CGLitController::responseGetExtendedElementInformation(const int &token, CHBList<SGElementText> texts,
                                                            int success)
{
    CGnTraceNull trace;
    CGnTraceNull response;
    if (success)
        m_server->responseGetExtendedElementInformation(token, texts);
    else
        m_server->rejectRequest(0x80000007);
}

bool CGLitController::close(CGFileResource *resource)
{
    CGnTraceScope trace(&traceClose);
    CHeapLock lock(m_mutex);
    for (unsigned char i = 0; i < m_databaseAmount; i++) {
        SGLitDatabase &database = m_databases[i];
        if (database.m_loader.isValid() && database.m_loader->hasResource(resource)) {
            GN_TRACE(&traceClose, GnStatus, (textClosing, i));
            database.m_litTiles.release();
            database.m_litDirectory.release();
            database.m_loader->removeResources();
            m_databaseAmount--;
            if (m_databaseAmount != i)
                m_databases[i] = m_databases[m_databaseAmount];
            m_databases[m_databaseAmount].m_litDirectory.release();
            m_databases[m_databaseAmount].m_litTiles.release();
            m_databases[m_databaseAmount].m_loader.release();
            m_changed = 1;
            return true;
        }
    }
    return false;
}

void CGLitController::requestGetMultipleContainers(int token, int client, unsigned layer,
                                                   CHBList<unsigned long long> containers)
{
    CGnTraceScope trace(&traceGetMultipleContainers);
    CGnTraceNull request;
    CHeapLock lock(m_mutex);
    GN_DEBUG();
    int index = findDatabaseForLayerHandle(layer);
    if (index < 0) {
        m_server->errorGetMultipleContainers(token);
        return;
    }
    void *heapBase = m_server->m_heapBase;
    CGTask *task = CGLitPoiGetContainerTask::create(this, token, client, layer, containers,
                                                    m_databases[index].m_litDirectory, m_databases[index].m_litTiles,
                                                    index, heapBase);
    if (!(task && m_taskQueue && m_taskQueue->addTask(task))) {
        GN_ASSERT(&traceGetMultipleContainers, GnError, 626, textFalse, (textCanNotCreateTask));
        m_server->errorGetMultipleContainers(token);
        return;
    }
}

CGLitController::CGLitController(CGHydraServer *server)
    : CGController(server), m_databaseAmount(0), m_mutex(textQueueName), m_nextLayer(0)
{
    CGnTraceScope trace(&traceController);
    bool status = CGTaskQueue::create(CHBString(textQueueName), 2, m_taskQueue);
    if (!status)
        GN_ASSERT(&traceController, GnError, 67, textStatus, (textCanNotCreateQueue));
}

CGLitController *CGLitController::create(CGHydraServer *server)
{
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnStatus, (textCreate));
    CGLitController *controller = new CGLitController(server);
    if (controller)
        controller->printVersionInformation(4);
    return controller;
}

extern "C" int stricmp(const char *a, const char *b);
extern "C" int strnicmp(const char *a, const char *b, unsigned n);

enum CISGdbLitMainDirectoryResult { DirectoryOk = 0, DirectoryIncomplete = 5 };

CISLitDirectory *openLitDirectory(COrionLoader *loader, CHeapManagement *heap, int &result, unsigned long long size)
    __asm__("FUN_08cc4f58");
CISLitTilesReference createLitTiles(CISLitDirectoryReader *directory, CHeapManagement *heap)
    __asm__("FUN_08cde808");

bool CGLitController::open(CGFileResource *resource)
{
    CGnTraceScope trace(&traceOpen);
    CHBString extension = resource->m_name.mid(4);
    int resourceIndex;
    if (!stricmp(extension.c_str(), textLitExtension))
        resourceIndex = 0;
    else if (!strnicmp(extension.c_str(), textLitExtensionPrefix, 3) && extension.at(3) > '1'
             && extension.at(3) <= '9')
        resourceIndex = extension.at(3) - '1';
    else
        return false;
    int index = -1;
    for (int i = 0; i < m_databaseAmount & index < 0; i++) {
        if (m_databases[i].m_loader.isValid() && m_databases[i].m_loader->canAddResource(resource, (unsigned char)resourceIndex))
            index = i;
    }
    CHeapManagement *heap = m_server->m_heapManagement;
    if (!heap) {
        GN_ASSERT(&traceOpen, GnError, 221, textHeapNotNull, (textCanNotGetHeap));
        return false;
    }
    if (index < 0) {
        GN_TRACE(&traceOpen, GnStatus, (textOpening, m_databaseAmount, resource->m_name.c_str()));
        if (m_databaseAmount >= MaximumLitDatabaseAmount)
            return false;
        index = m_databaseAmount++;
        SGLitDatabase &database = m_databases[index];
        database.m_loader.release();
        database.m_litDirectory.release();
        database.m_litTiles.release();
        database.m_firstLayer = 0;
        database.m_layerAmount = 0;
        bool status = CGLoader::create(heap, database.m_loader);
        if (!status) {
            GN_ASSERT(&traceOpen, GnError, 250, textStatus, (textCanNotCreateLoader));
            return false;
        }
        database.m_loader->addResource(resource, (unsigned char)resourceIndex);
        database.m_loader->setValid();
    } else {
        GN_TRACE(&traceOpen, GnStatus, (textAdding, resource->m_name.c_str(), index));
        m_databases[index].m_loader->addResource(resource, (unsigned char)resourceIndex);
    }
    SGLitDatabase &database = m_databases[index];
    if (!database.m_loader.get()) {
        GN_ASSERT(&traceOpen, GnError, 271, textLoaderNotNull, (textNoLoader));
        return false;
    }
    unsigned long long size = database.m_loader->getSize();
    if (size == 0) {
        GN_ASSERT(&traceOpen, GnWarning, 280, textAvailableSize, (textIncomplete));
        return true;
    }
    int result;
    CISLitDirectory *directory = openLitDirectory(database.m_loader.operator->(), heap, result, size);
    if (!(directory && result == DirectoryOk)) {
        if (directory)
            directory->release();
        if (result == DirectoryIncomplete) {
            GN_ASSERT(&traceOpen, GnWarning, 299, textDirectoryOpened, (textIncomplete));
            return true;
        }
        if (!(directory && result == DirectoryOk))
            GN_ASSERT(&traceOpen, GnError, 304, textDirectoryOpened, (textOpeningFailed, result));
        return false;
    }
    database.m_litDirectory.set(directory);
    directory->release();
    database.m_litTiles = createLitTiles(database.m_litDirectory.get(), heap);
    if (!database.m_litTiles.isValid()) {
        GN_ASSERT(&traceOpen, GnError, 318, textLitTiles, (textCanNotInitializeTiles));
        return false;
    }
    CHeapLock lock(m_mutex);
    if (m_databaseAmount >= MaximumLitDatabaseAmount) {
        GN_ASSERT(&traceOpen, GnError, 329, textNotTooManyDatabases, (textLateOverflow));
        return false;
    }
    database.m_firstLayer = m_nextLayer;
    database.m_layerAmount = getLayerAmount(database.m_litTiles.get());
    m_nextLayer += database.m_layerAmount;
    m_changed = 1;
    return true;
}

extern "C" char *strchr(const char *text, int character);

int getLayerType(const CISLitTiles *tiles, unsigned short layer) __asm__("FUN_08cdd5cc");
unsigned getLayerMaximumScale(const CISLitTiles *tiles, unsigned short layer) __asm__("FUN_08cdd5fc");
void getLayerArea(const CISLitTiles *tiles, unsigned short layer, CGBoundingBox &area) __asm__("FUN_08cdd6ac");
int getElementClassAmount(const CISLitTiles *tiles, unsigned short layer) __asm__("FUN_08cdd888");
const char *getElementClassNames(const CISLitTiles *tiles, unsigned short layer) __asm__("FUN_08cdd938");
int isUtf8(const CISLitTiles *tiles) __asm__("FUN_08c9c728");

enum { LitLayerType = 4, LitLayerHandle = 0x4000000, Utf8Layer = 0x40000 };

inline unsigned makeLitLayerHandle(unsigned char index, unsigned short layer)
{
    unsigned handle = index << 16 | LitLayerHandle;
    handle |= layer;
    return handle;
}

void CGLitController::getLayers(unsigned type, CHBList<CGLayerInfo> &layers)
{
    CGnTraceNull trace;
    if (type != LitLayerType)
        return;
    CHeapLock lock(m_mutex);
    for (unsigned char i = 0; i < m_databaseAmount; i++) {
        CISLitTilesReference tiles(m_databases[i].m_litTiles);
        if (tiles.isValid() && getLayerAmount(tiles.get()) > 0) {
            int count = layers.count();
            layers.resize(count + getLayerAmount(tiles.get()), CGLayerInfo());
            for (int j = 0; j < getLayerAmount(tiles.get()); j++) {
                if (getLayerType(tiles.get(), j) == 0) {
                    CGBoundingBox area;
                    getLayerArea(tiles.get(), j, area);
                    CGLayerInfo &layer = layers[count];
                    layer.m_type = CGLayerInfo::Tile;
                    layer.m_handle = makeLitLayerHandle(i, m_databases[i].m_firstLayer + j);
                    layer.m_tile.m_0 = 3;
                    layer.m_tile.m_bounding = area;
                    layer.m_tile.m_minimumScale = 0;
                    layer.m_tile.m_maximumScale = getLayerMaximumScale(tiles.get(), j);
                    layer.m_tile.m_1c = 16;
                    layer.m_tile.m_20.resize(getElementClassAmount(tiles.get(), j), CHBString());
                    const char *names = getElementClassNames(tiles.get(), j);
                    for (int k = 0; names && k < layer.m_tile.m_20.count(); k++) {
                        const char *end = strchr(names, '\n');
                        if (end) {
                            layer.m_tile.m_20[k] = CHBString(names, end - names);
                            names = end + 1;
                        } else {
                            layer.m_tile.m_20[k] = CHBString(names);
                            names = 0;
                        }
                    }
                    if (isUtf8(tiles.get()))
                        layer.m_tile.m_1c |= Utf8Layer;
                    count++;
                }
            }
            if (count < layers.count())
                layers.resize(count, CGLayerInfo());
        }
    }
    m_changed = 0;
}
