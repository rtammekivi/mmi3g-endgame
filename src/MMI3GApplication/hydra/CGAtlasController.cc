/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN12CGControllerC2EP13CGHydraServer=0x0924669c _ZN12CGControllerD2Ev=0x092466b0 _ZN17CGAtlasControllerC1EP13CGHydraServer=0x08c8d6cc _ZN17CGAtlasControllerD1Ev=0x08c8d604 _ZN17CGAtlasControllerD0Ev=0x08c8d534 _ZTV17CGAtlasController=0x0980ae10 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN12CHBMutexPairD1Ev=0x080847ec _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7CHBListIyEC1Ev=0x083f97a4 _ZN7CHBListIyED1Ev=0x080afab8 _ZN7CHBListIyE6insertEiiPKy=0x083fb7c4 _ZN7CHBListI17SGSingleContainerEixEi=0x08c8d774 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGAtlasTasks.h"

extern const CGnTraceContext traceDestroy __asm__("d_0980b9b0");
extern const CGnTraceContext traceVersion __asm__("d_0980b9bc");
extern const CGnTraceContext traceClose __asm__("d_0980b9c8");
extern const CGnTraceContext traceGetContainersInArea __asm__("d_0980b9d4");
extern const CGnTraceContext traceGetMultipleContainers __asm__("d_0980b9e0");
extern const CGnTraceContext traceOpenModules __asm__("d_0980b9ec");
extern const CGnTraceContext traceComplete __asm__("d_0980ba04");
extern const CGnTraceContext traceCreate __asm__("d_0980ba10");
extern const CGnTraceContext traceGetSingleContainer __asm__("d_0980ba1c");
extern const CGnTraceContext traceInitialize __asm__("d_0980ade4");
extern const char textPattern[] __asm__("s_0980ada0");
extern const char textControllerNotNull[] __asm__("s_0980ada8");
extern const char textCanNotCreateController[] __asm__("s_0980adc0");
extern const char textDestroy[] __asm__("s_0980afcc");
extern const char textInformation[] __asm__("s_0980b014");
extern const char textDatabase[] __asm__("s_0980b028");
extern const char textResource[] __asm__("s_0980b048");
extern const char textIndexInRange[] __asm__("s_0980b148");
extern const char textIndexOverflow[] __asm__("s_0980b180");
extern const char textDatabaseReady[] __asm__("s_0980b198");
extern const char textNotReady[] __asm__("s_0980b1c8");
extern const char textStatus[] __asm__("s_0980b1e0");
extern const char textCanNotCreateAreaTask[] __asm__("s_0980b1e8");
extern const char textCanNotCreateSurfaceAreaTask[] __asm__("s_0980b218");
extern const char textCanNotAddTask[] __asm__("s_0980b250");
extern const char textCanNotCreateTask[] __asm__("s_0980b2cc");
extern const char textCanNotCreateSurfaceTask[] __asm__("s_0980b2f4");
extern const char textOpeningSlot[] __asm__("s_0980b388");
extern const char textCanNotCreateDatabase[] __asm__("s_0980b3a8");
extern const char textSurfaceCreated[] __asm__("s_0980b3c8");
extern const char textSoarTerrainCreated[] __asm__("s_0980b3f4");
extern const char textFalse[] __asm__("s_0980b5c4");
extern const char textUnsuccessful[] __asm__("s_0980b67c");
extern const char textCreateController[] __asm__("s_0980b8bc");
extern const char textCanNotInstantiate[] __asm__("s_0980b8d4");
extern const char textInstanceNotNull[] __asm__("s_0980b8fc");
extern const char textQueueName[] __asm__("s_0980b918");
extern const char textCanNotCreateQueue[] __asm__("s_0980b928");

template <> CHBList<unsigned long long>::CHBList();
template <> CHBList<unsigned long long>::~CHBList();
template <> void CHBList<unsigned long long>::insert(int index, int n, const unsigned long long *values);
template <> SGSingleContainer &CHBList<SGSingleContainer>::operator[](int i);

void initializeAtlasServer(CGHydraServer *server) __asm__("FUN_08c8c440");

void initializeAtlasServer(CGHydraServer *server)
{
    CGnTraceScope trace(&traceInitialize);
    CGAtlasController *controller;
    if (CGAtlasController::create(server, controller)) {
        server->registerController(controller, 8);
        server->registerController(controller, 9);
        server->registerController(controller, 10);
        server->registerController(controller, 11);
        GN_DEBUG();
        server->addResourceNamePattern(CHBString(textPattern));
    } else if (!controller) {
        GN_ASSERT(&traceInitialize, GnError, 58, textControllerNotNull, (textCanNotCreateController));
    }
}

void CGAtlasController::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnStatus, (textDestroy));
    m_server->deregisterController(this);
    m_taskQueue->destroy();
    m_taskQueue = 0;
    delete this;
    closeOrion();
}

void CGAtlasController::printVersionInformation(int type)
{
    if (type == 8) {
        CGnTraceScope trace(&traceVersion);
        GN_TRACE(&traceVersion, GnStatus, (textInformation));
        lockMutex(&m_mutex);
        for (unsigned char i = 0; i < MaximumDatabaseAmount; i++) {
            if (m_databases[i].m_state == SGAtlasDatabase::Ready && m_databases[i].m_database.m_object
                && m_databases[i].m_loader.m_object) {
                SGAtlasDatabase &database = m_databases[i];
                GN_TRACE(&traceVersion, GnStatus, (textDatabase, i, database.m_timestamp));
                for (unsigned char j = 0; j < MaximumResourceAmount; j++) {
                    CGResource *resource = database.loader()->getResource(j);
                    if (resource)
                        GN_TRACE(&traceVersion, GnStatus, (textResource, j, resource->m_name.c_str()));
                }
            }
        }
        unlockMutex(&m_mutex);
    }
}

bool CGAtlasController::close(CGFileResource *resource)
{
    CGnTraceScope trace(&traceClose);
    lockMutex(&m_mutex);
    SGAtlasDatabase *database;
    unsigned char i = 0;
    while (true) {
        database = &m_databases[i];
        if ((m_databases[i].m_state == SGAtlasDatabase::Opening || m_databases[i].m_state == SGAtlasDatabase::Ready)
            && static_cast<CGLoader *>(m_databases[i].m_loader.m_object)->hasResource(resource))
            break;
        if (++i >= MaximumDatabaseAmount) {
            unlockMutex(&m_mutex);
            return false;
        }
    }
    database->m_state = SGAtlasDatabase::Closing;
    while (database->m_requestCount > 0) {
        unlockMutex(&m_mutex);
        delayThread(100);
        lockMutex(&m_mutex);
    }
    CHeapReference &loader = database->m_loader;
    static_cast<CGLoader *>(loader.m_object)->removeResources();
    unlockMutex(&m_mutex);
    m_changed = 1;
    database->m_database.release();
    loader.release();
    database->m_surface.release();
    database->m_soarTerrain.release();
    database->m_state = SGAtlasDatabase::Closed;
    return true;
}

void CGAtlasController::requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area)
{
    CGnTraceScope trace(&traceGetContainersInArea);
    unsigned type = layer >> 24;
    unsigned char index = layer >> 16;
    SGAtlasDatabase *database;
    CGTask *task;
    bool status;
    if (!(index < MaximumDatabaseAmount)) {
        GN_ASSERT(&traceGetContainersInArea, GnError, 522, textIndexInRange, (textIndexOverflow));
        goto failed;
    }
    database = &m_databases[index];
    lockMutex(&m_mutex);
    if (!(database->m_state == SGAtlasDatabase::Ready)) {
        GN_ASSERT(&traceGetContainersInArea, GnError, 534, textDatabaseReady, (textNotReady));
        goto notReady;
    }
    database->m_requestCount++;
    unlockMutex(&m_mutex);
    if (type == 8 || type == 9) {
        status = CGAtlasGetContainersInAreaTask::create(this, database, token, client, layer, area, (CGAtlasGetContainersInAreaTask *&)task);
        if (!(status)) {
            GN_ASSERT(&traceGetContainersInArea, GnError, 551, textStatus, (textCanNotCreateAreaTask));
            goto notStarted;
        }
    } else if (type == 10) {
        status = CGAtlasGetSurfaceContainersInAreaTask::create(this, database, token, client, layer, area, (CGAtlasGetSurfaceContainersInAreaTask *&)task);
        if (!(status)) {
            GN_ASSERT(&traceGetContainersInArea, GnError, 562, textStatus, (textCanNotCreateSurfaceAreaTask));
            goto notStarted;
        }
    } else {
        goto notStarted;
    }
    status = m_taskQueue->addTask(task);
    if (!(status)) {
        GN_ASSERT(&traceGetContainersInArea, GnError, 577, textStatus, (textCanNotAddTask));
        goto notAdded;
    }
    return;
notAdded:
    task->destroy();
notStarted:
    lockMutex(&m_mutex);
    database->m_requestCount--;
notReady:
    unlockMutex(&m_mutex);
failed:
    m_server->errorGetContainersInArea(token);
}

void CGAtlasController::completeGetContainersInArea(CGAtlasGetContainersInAreaTask *task)
{
    CGnTraceNull trace;
    SGAtlasDatabase *database = task->m_database;
    lockMutex(&m_mutex);
    database->m_requestCount--;
    unlockMutex(&m_mutex);
    if (task->m_result)
        m_server->responseContainersInArea(task->getToken(), task->getClient(), task->m_containers);
    else
        m_server->errorGetContainersInArea(task->getToken());
}

void CGAtlasController::completeGetSurfaceContainersInArea(CGAtlasGetSurfaceContainersInAreaTask *task)
{
    CGnTraceNull trace;
    SGAtlasDatabase *database = task->m_database;
    lockMutex(&m_mutex);
    database->m_requestCount--;
    unlockMutex(&m_mutex);
    if (task->m_result)
        m_server->responseContainersInArea(task->getToken(), task->getClient(), task->m_containers);
    else
        m_server->errorGetContainersInArea(task->getToken());
}

void CGAtlasController::requestGetMultipleContainers(int token, int client, unsigned layer,
    CHBList<unsigned long long> containers)
{
    CGnTraceScope trace(&traceGetMultipleContainers);
    unsigned type = layer >> 24;
    unsigned char index = layer >> 16;
    SGAtlasDatabase *database;
    CGTask *task;
    bool status;
    int hasContainers;
    if (!(index < MaximumDatabaseAmount)) {
        GN_ASSERT(&traceGetMultipleContainers, GnError, 798, textIndexInRange, (textIndexOverflow));
        goto failed;
    }
    database = &m_databases[index];
    lockMutex(&m_mutex);
    if (!(database->m_state == SGAtlasDatabase::Ready)) {
        GN_ASSERT(&traceGetMultipleContainers, GnError, 810, textDatabaseReady, (textNotReady));
        unlockMutex(&m_mutex);
        goto failed;
    }
    database->m_requestCount++;
    unlockMutex(&m_mutex);
    hasContainers = type == 8 || type == 9 || type == 11;
    if (hasContainers) {
        status = CGAtlasGetContainerTask::create(this, database, false, token, client, layer, containers, (CGAtlasGetContainerTask *&)task);
        if (!(status)) {
            GN_ASSERT(&traceGetMultipleContainers, GnError, 829, textStatus, (textCanNotCreateTask));
            goto notStarted;
        }
    } else if (type == 10) {
        status = CGAtlasGetSurfaceContainerTask::create(this, database, false, token, client, layer, containers, (CGAtlasGetSurfaceContainerTask *&)task);
        if (!(status)) {
            GN_ASSERT(&traceGetMultipleContainers, GnError, 840, textStatus, (textCanNotCreateSurfaceTask));
            goto notStarted;
        }
    } else {
        goto notStarted;
    }
    status = m_taskQueue->addTask(task);
    if (!(status)) {
        GN_ASSERT(&traceGetMultipleContainers, GnError, 855, textStatus, (textCanNotAddTask));
        goto notAdded;
    }
    return;
notAdded:
    task->destroy();
notStarted:
    lockMutex(&m_mutex);
    database->m_requestCount--;
    unlockMutex(&m_mutex);
failed:
    m_server->errorGetMultipleContainers(token);
}

void CGAtlasController::requestFreeContainer(const SGSingleContainer &container)
{
    CGnTraceNull trace;
    if (container.m_type == 8) {
        if (container.m_offset < m_server->m_heapBaseHint)
            ((CHeapObject *)((char *)m_server->m_heapBase + container.m_offset - 36))->release();
    } else if (container.m_type == 9) {
        if (container.m_offset < m_server->m_heapBaseHint)
            ((CHeapObject *)((char *)m_server->m_heapBase + container.m_offset - 36))->release();
    } else if (container.m_type == 10) {
        if (container.m_offset < m_server->m_heapBaseHint)
            ((CHeapObject *)((char *)m_server->m_heapBase + container.m_offset - 28))->release();
    } else if (container.m_type == 11) {
        if (container.m_offset < m_server->m_heapBaseHint)
            ((CHeapObject *)((char *)m_server->m_heapBase + container.m_offset - 36))->release();
    }
}

bool CGAtlasController::openModules(CHeapManagement *heap, SGAtlasDatabase *database)
{
    CGnTraceScope trace(&traceOpenModules);
    GN_TRACE(&traceOpenModules, GnStatus, (textOpeningSlot, database->m_index));
    bool status = createDatabase(heap, database->loader(), database->m_database);
    if (!status) {
        GN_ASSERT(&traceOpenModules, GnError, 1142, textStatus, (textCanNotCreateDatabase));
        goto failed;
    }
    database->loader()->setValid();
    if (createSurfaceModule(heap, database->m_database, database->m_surface))
        GN_TRACE(&traceOpenModules, GnChange, (textSurfaceCreated));
    else
        database->m_surface.release();
    if (createSoarTerrainModule(heap, database->m_database, database->m_soarTerrain))
        GN_TRACE(&traceOpenModules, GnChange, (textSoarTerrainCreated));
    else
        database->m_soarTerrain.release();
    return true;
failed:
    database->m_database.release();
    return false;
}

CGAtlasController::~CGAtlasController()
{
    CGnTraceNull trace;
    m_taskQueue = 0;
    for (unsigned char i = 0; i < MaximumDatabaseAmount; i++) {
        SGAtlasDatabase &database = m_databases[i];
        database.m_index = 0;
        database.m_state = SGAtlasDatabase::Closed;
        database.m_requestCount = 0;
        database.m_timestamp = 0;
        database.m_loader.release();
        database.m_database.release();
        database.m_surface.release();
        database.m_soarTerrain.release();
    }
}

CGAtlasController::CGAtlasController(CGHydraServer *server) : CGController(server), m_mutex(1, 0), m_taskQueue(0)
{
    CGnTraceNull trace;
    for (unsigned char i = 0; i < MaximumDatabaseAmount; i++) {
        SGAtlasDatabase &database = m_databases[i];
        database.m_state = SGAtlasDatabase::Closed;
        database.m_index = i;
        database.m_requestCount = 0;
        database.m_timestamp = 0;
        database.m_loader.release();
        database.m_database.release();
        database.m_surface.release();
        database.m_soarTerrain.release();
    }
}

void CGAtlasController::completeGetSurfaceContainer(CGAtlasGetSurfaceContainerTask *task)
{
    CGnTraceNull trace;
    SGAtlasDatabase *database = task->m_database;
    lockMutex(&m_mutex);
    database->m_requestCount--;
    unlockMutex(&m_mutex);
    if (task->m_single) {
        if (task->m_result && task->m_containers.count() > 0) {
            int token = task->m_token;
            int client = task->m_client;
            const SGSingleContainer &container = task->m_containers[0];
            m_server->responseSingleContainer(token, client, container);
        } else {
            m_server->errorGetSingleContainer(task->getToken());
        }
    } else {
        if (task->m_result)
            m_server->responseMultipleContainers(task->getToken(), task->getClient(), task->m_containers);
        else
            m_server->errorGetMultipleContainers(task->getToken());
    }
}

void CGAtlasController::completeGetContainer(CGAtlasGetContainerTask *task)
{
    CGnTraceScope trace(&traceComplete);
    SGAtlasDatabase *database = task->m_database;
    lockMutex(&m_mutex);
    database->m_requestCount--;
    unlockMutex(&m_mutex);
    if (task->m_single) {
        if (task->m_result && task->m_containers.count() > 0) {
            int token = task->m_token;
            int client = task->m_client;
            const SGSingleContainer &container = task->m_containers[0];
            m_server->responseSingleContainer(token, client, container);
        } else {
            GN_ASSERT(&traceComplete, GnError, 903, textFalse, (textUnsuccessful));
            m_server->errorGetSingleContainer(task->getToken());
        }
    } else {
        if (task->m_result) {
            m_server->responseMultipleContainers(task->getToken(), task->getClient(), task->m_containers);
        } else {
            GN_ASSERT(&traceComplete, GnError, 916, textFalse, (textUnsuccessful));
            m_server->errorGetMultipleContainers(task->getToken());
        }
    }
}

bool CGAtlasController::create(CGHydraServer *server, CGAtlasController *&controller)
{
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnStatus, (textCreateController));
    openOrion();
    controller = new CGAtlasController(server);
    if (!controller) {
        GN_ASSERT(&traceCreate, GnError, 136, textInstanceNotNull, (textCanNotInstantiate));
    } else {
        bool status = CGTaskQueue::create(CHBString(textQueueName), 2, controller->m_taskQueue);
        if (!status) {
            GN_ASSERT(&traceCreate, GnError, 145, textStatus, (textCanNotCreateQueue));
        } else {
            controller->printVersionInformation(8);
            return true;
        }
        delete controller;
        controller = 0;
    }
    closeOrion();
    return false;
}

void CGAtlasController::requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container)
{
    CGnTraceScope trace(&traceGetSingleContainer);
    CHBList<unsigned long long> containers;
    containers.insert(containers.count(), 1, &container);
    unsigned type = layer >> 24;
    unsigned char index = layer >> 16;
    SGAtlasDatabase *database;
    CGTask *task;
    bool status;
    int hasContainers;
    if (!(index < MaximumDatabaseAmount)) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 688, textIndexInRange, (textIndexOverflow));
        goto failed;
    }
    database = &m_databases[index];
    lockMutex(&m_mutex);
    if (!(database->m_state == SGAtlasDatabase::Ready)) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 700, textDatabaseReady, (textNotReady));
        unlockMutex(&m_mutex);
        goto failed;
    }
    database->m_requestCount++;
    unlockMutex(&m_mutex);
    hasContainers = type == 8 || type == 9 || type == 11;
    if (hasContainers) {
        status = CGAtlasGetContainerTask::create(this, database, true, token, client, layer, containers, (CGAtlasGetContainerTask *&)task);
        if (!(status)) {
            GN_ASSERT(&traceGetSingleContainer, GnError, 719, textStatus, (textCanNotCreateTask));
            goto notStarted;
        }
    } else if (type == 10) {
        status = CGAtlasGetSurfaceContainerTask::create(this, database, true, token, client, layer, containers, (CGAtlasGetSurfaceContainerTask *&)task);
        if (!(status)) {
            GN_ASSERT(&traceGetSingleContainer, GnError, 730, textStatus, (textCanNotCreateSurfaceTask));
            goto notStarted;
        }
    } else {
        goto notStarted;
    }
    status = m_taskQueue->addTask(task);
    if (!(status)) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 745, textStatus, (textCanNotAddTask));
        goto notAdded;
    }
    return;
notAdded:
    task->destroy();
notStarted:
    lockMutex(&m_mutex);
    database->m_requestCount--;
    unlockMutex(&m_mutex);
failed:
    m_server->errorGetSingleContainer(token);
}
