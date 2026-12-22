/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN7CHBListI11CGLayerInfoE6resizeEiRKS0_=0x080b151c _ZN7CHBListI11CGLayerInfoEixEi=0x080b034c _ZN9CHBStringC1EPKcj=0x08078018 memcpy=0x08049910 _ZN12CGControllerC2EP13CGHydraServer=0x0924669c _ZN12CGControllerD2Ev=0x092466b0 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CHBStringListC1Ev=0x080642b0 _ZN13CHBStringListD1Ev=0x0804d4b0 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN12CHBMutexPairD1Ev=0x080847ec _ZTV15CGGdbController=0x0980e334 _ZN15CGGdbControllerC1EP13CGHydraServer=0x08c94760 _ZN15CGGdbControllerD1Ev=0x08c94628 _ZN15CGGdbControllerD0Ev=0x08c944e8 */
#define CHBSTRING_SIZED_CTOR
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbController.h"
#include "CGGdbHeapContainers.h"

extern const CGnTraceContext traceDestroy __asm__("d_0980f100");
extern const CGnTraceContext traceVersion __asm__("d_0980f10c");
extern const CGnTraceContext traceGetContainersInArea __asm__("d_0980f118");
extern const CGnTraceContext traceCompleteArea __asm__("d_0980f124");
extern const CGnTraceContext traceGetSingleContainer __asm__("d_0980f130");
extern const CGnTraceContext traceCompleteSingle __asm__("d_0980f13c");
extern const CGnTraceContext traceFreeContainer __asm__("d_0980f148");
extern const CGnTraceContext traceCreate __asm__("d_0980f154");
extern const CGnTraceContext traceGetLayers __asm__("d_0980f16c");
extern const CGnTraceContext traceStyles __asm__("d_0980f178");
extern const char textDestroy[] __asm__("s_0980e3fc");
extern const char textInformation[] __asm__("s_0980e440");
extern const char textVersion[] __asm__("s_0980e450");
extern const char textDatabase[] __asm__("s_0980e478");
extern const char textResource[] __asm__("s_0980e4d4");
extern const char textFalse[] __asm__("s_0980e610");
extern const char textIndexOverflow[] __asm__("s_0980e618");
extern const char textDatabaseReady[] __asm__("s_0980e630");
extern const char textNotReady[] __asm__("s_0980e660");
extern const char textFalseCondition[] __asm__("s_0980e678");
extern const char textCanNotStart[] __asm__("s_0980e680");
extern const char textIndexInRange[] __asm__("s_0980e718");
extern const char textStatus[] __asm__("s_0980e750");
extern const char textCanNotCreateTask[] __asm__("s_0980e758");
extern const char textCanNotAddTask[] __asm__("s_0980e784");
extern const char textCreate[] __asm__("s_0980eb68");
extern const char textCanNotInstantiate[] __asm__("s_0980eb80");
extern const char textControllerNotNull[] __asm__("s_0980eba4");
extern const char textQueueName[] __asm__("s_0980ebbc");
extern const char textCanNotCreateQueue[] __asm__("s_0980ebcc");
extern const char textLevelNotNull[] __asm__("s_0980eca8");
extern const char textNoLevel[] __asm__("s_0980ecb8");
extern const char textStyle[] __asm__("s_0980ed3c");

template <> void CHBList<CGLayerInfo>::resize(int n, const CGLayerInfo &fill);
template <> CGLayerInfo &CHBList<CGLayerInfo>::operator[](int i);

void CGGdbController::destroy()
{
    CGnTraceScope trace(&traceDestroy);
    GN_TRACE(&traceDestroy, GnStatus, (textDestroy));
    m_server->deregisterController(this);
    lockMutex(&m_mutex);
    for (unsigned i = 0; i < m_databaseAmount; i++) {
        SGGdbDatabase *const database = &m_databases[i];
        if (database->m_state == SGGdbDatabase::Ready) {
            database->m_state = SGGdbDatabase::Closing;
            while (database->m_requestCount > 0) {
                unlockMutex(&m_mutex);
                delayThread(100);
                lockMutex(&m_mutex);
            }
            unlockMutex(&m_mutex);
            database->m_database.release();
            database->m_loader.release();
            database->m_8 = 0;
            database->m_state = SGGdbDatabase::Closed;
        }
    }
    m_taskQueue->destroy();
    m_taskQueue = 0;
    delete this;
}

void CGGdbController::printVersionInformation(int type)
{
    if (type == 1) {
        CGnTraceScope trace(&traceVersion);
        GN_TRACE(&traceVersion, GnStatus, (textInformation));
        GN_TRACE(&traceVersion, GnStatus, (textVersion));
        unsigned char i;
        lockMutex(&m_mutex);
        for (i = 0; i < MaximumDatabaseAmount; i++) {
            SGGdbDatabase *database = &m_databases[i];
            if (database->m_state == SGGdbDatabase::Ready && database->m_database.m_object
                && database->m_loader.m_object) {
                GN_TRACE(&traceVersion, GnStatus,
                         (textDatabase, i, database->m_database.get()->getId(), database->m_database.get()->getVersion(),
                          database->m_database.get()->getXacName(), database->m_database.get()->getXacId(),
                          database->m_database.get()->getLevelAmount(), database->m_database.get()->getLeft(),
                          database->m_database.get()->getTop(), database->m_database.get()->getRight(),
                          database->m_database.get()->getBottom()));
                for (unsigned char j = 0; j < 16; j++) {
                    CGResource *resource = database->m_loader.get()->getResource(j);
                    if (resource)
                        GN_TRACE(&traceVersion, GnStatus, (textResource, j, resource->m_name.c_str()));
                }
            }
        }
        unlockMutex(&m_mutex);
    }
}

bool CGGdbController::isInRaster(const SGPoint &point)
{
    bool result = false;
    lockMutex(&m_mutex);
    for (unsigned i = 0; i < m_databaseAmount && !result; i++) {
        SGGdbDatabase *database = &m_databases[i];
        if (database->m_state == SGGdbDatabase::Ready && database->m_rasterBlob.m_object
            && database->m_rasterBlob.contains(point.m_x, point.m_y) > 0)
            result = true;
    }
    unlockMutex(&m_mutex);
    return result;
}

void CGGdbController::requestGetContainersInArea(int token, int client, unsigned layer, const CHBList<SGPoint> &area)
{
    CGnTraceScope trace(&traceGetContainersInArea);
    unsigned char index = layer >> 16;
    if (index >= MaximumDatabaseAmount) {
        GN_ASSERT(&traceGetContainersInArea, GnError, 591, textFalse, (textIndexOverflow));
        m_server->errorGetContainersInArea(token);
        return;
    }
    SGGdbDatabase *database = &m_databases[index];
    lockMutex(&m_mutex);
    if (database->m_state != SGGdbDatabase::Ready) {
        GN_ASSERT(&traceGetContainersInArea, GnError, 602, textDatabaseReady, (textNotReady));
        unlockMutex(&m_mutex);
        m_server->errorGetContainersInArea(token);
        return;
    }
    database->m_requestCount++;
    unlockMutex(&m_mutex);
    CGGdbGetContainersInAreaTask *task = 0;
    CGGdbGetContainersInAreaTask::create(this, database, token, client, layer, area, task);
    if (task == 0 || !m_taskQueue->addTask(task)) {
        GN_ASSERT(&traceGetContainersInArea, GnError, 615, textFalseCondition, (textCanNotStart));
        m_server->errorGetContainersInArea(token);
        return;
    }
}

void CGGdbController::completeGetContainersInArea(CGGdbGetContainersInAreaTask *task)
{
    CGnTraceScope trace(&traceCompleteArea);
    SGGdbDatabase *database = task->m_database;
    lockMutex(&m_mutex);
    database->m_requestCount--;
    unlockMutex(&m_mutex);
    if (task->m_result)
        m_server->responseContainersInArea(task->getToken(), task->getClient(), task->m_containers);
    else
        m_server->errorGetContainersInArea(task->getToken());
}

void CGGdbController::requestGetSingleContainer(int token, int client, unsigned layer, unsigned long long container)
{
    CGnTraceScope trace(&traceGetSingleContainer);
    unsigned char index = layer >> 16;
    SGGdbDatabase *database;
    CGGdbGetSingleContainerTask *task;
    bool status;
    if (!(index < MaximumDatabaseAmount)) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 873, textIndexInRange, (textIndexOverflow));
        goto failed;
    }
    database = &m_databases[index];
    lockMutex(&m_mutex);
    if (!(database->m_state == SGGdbDatabase::Ready)) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 885, textDatabaseReady, (textNotReady));
        goto notReady;
    }
    database->m_requestCount++;
    unlockMutex(&m_mutex);
    status = CGGdbGetSingleContainerTask::create(this, database, token, client, layer, container, task);
    if (!status) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 900, textStatus, (textCanNotCreateTask));
        goto notStarted;
    }
    status = m_taskQueue->addTask(task);
    if (!status) {
        GN_ASSERT(&traceGetSingleContainer, GnError, 910, textStatus, (textCanNotAddTask));
        goto notAdded;
    }
    return;
notAdded:
    task->destroy();
notStarted:
    lockMutex(&m_mutex);
    database->m_requestCount++;
notReady:
    unlockMutex(&m_mutex);
failed:
    m_server->errorGetSingleContainer(token);
}

void CGGdbController::completeGetSingleContainer(CGGdbGetSingleContainerTask *task)
{
    CGnTraceScope trace(&traceCompleteSingle);
    SGGdbDatabase *database = task->m_database;
    lockMutex(&m_mutex);
    database->m_requestCount--;
    unlockMutex(&m_mutex);
    if (task->m_result)
        m_server->responseSingleContainer(task->getToken(), task->getClient(), task->m_container);
    else
        m_server->errorGetSingleContainer(task->getToken());
}

CGGdbDatabaseReference CGGdbController::getDatabase(int *index)
{
    CGnTraceNull trace;
    CGGdbDatabaseReference result;
    lockMutex(&m_mutex);
    for (unsigned i = 0; i < MaximumDatabaseAmount && !result.isValid(); i++) {
        if (m_databases[i].m_state == SGGdbDatabase::Ready) {
            result = m_databases[i].m_database;
            if (index)
                *index = i;
            break;
        }
    }
    unlockMutex(&m_mutex);
    return result;
}

CGGdbDatabaseReference CGGdbController::getFirstLevel(int *level, unsigned *layer)
{
    int index = 0;
    CGGdbDatabaseReference result = getDatabase(&index);
    if (result.isValid() && result.get()->m_levelAmount > 0) {
        *level = 0;
        *layer = makeLayerHandle(index, m_databases[index].m_firstLayer);
    } else {
        *level = 0;
        *layer = 0;
    }
    return result;
}

CGGdbDatabaseReference CGGdbController::getPreferredLevel(int *level, unsigned *layer)
{
    int index = 0;
    CGGdbDatabaseReference result = getDatabase(&index);
    if (result.isValid() && result.get()->m_levelAmount > 0) {
        int preferred = result.get()->findLevel(getPreferredScale(m_server));
        *level = preferred;
        *layer = makeLayerHandle(index, m_databases[index].m_firstLayer + preferred);
    } else {
        *level = 0;
        *layer = 0;
    }
    return result;
}

CGGdbController::~CGGdbController()
{
    CGnTraceNull trace;
    m_taskQueue = 0;
    for (unsigned i = 0; i < m_databaseAmount; i++)
        m_databases[i].reset();
    m_nextLayer = 0;
}

CGGdbController::CGGdbController(CGHydraServer *server)
    : CGController(server), m_mutex(1, 0), m_taskQueue(0), m_nextLayer(0), m_routeController(0), m_databaseAmount(0)
{
    CGnTraceNull trace;
    for (unsigned i = 0; i < MaximumDatabaseAmount; i++)
        m_databases[i].reset();
}

bool CGGdbController::create(CGHydraServer *server, CGGdbController *&controller)
{
    CGnTraceScope trace(&traceCreate);
    GN_TRACE(&traceCreate, GnStatus, (textCreate));
    controller = new CGGdbController(server);
    if (!controller) {
        GN_ASSERT(&traceCreate, GnError, 164, textControllerNotNull, (textCanNotInstantiate));
        return false;
    }
    bool status = CGTaskQueue::create(CHBString(textQueueName), 2, controller->m_taskQueue);
    if (!status) {
        GN_ASSERT(&traceCreate, GnError, 173, textStatus, (textCanNotCreateQueue));
        delete controller;
        controller = 0;
        return false;
    }
    controller->m_nextLayer = 1;
    controller->printVersionInformation(1);
    return true;
}

void CGGdbController::getLayers(unsigned type, CHBList<CGLayerInfo> &layers)
{
    CGnTraceScope trace(&traceGetLayers);
    if (type == 1) {
        unsigned i;
        lockMutex(&m_mutex);
        for (i = 0; i < MaximumDatabaseAmount; i++) {
            SGGdbDatabase &database = m_databases[i];
            if (database.m_state == SGGdbDatabase::Ready) {
                CGGdbDatabase *gdb = database.m_database.get();
                for (int j = 0; j < gdb->m_levelAmount; j++) {
                    CGGdbLevel *level = gdb->getLevel(j);
                    if (!level) {
                        GN_ASSERT(&traceGetLayers, GnError, 1054, textLevelNotNull, (textNoLevel));
                    } else {
                        int count = layers.count();
                        layers.resize(count + 1, CGLayerInfo());
                        CGLayerInfo &layer = layers[count];
                        layer.m_type = CGLayerInfo::Tile;
                        layer.m_handle = makeLayerHandle(i, database.m_firstLayer + j);
                        layer.m_tile.m_0 = 3;
                        layer.m_tile.m_bounding.m_left = gdb->getLeft();
                        layer.m_tile.m_bounding.m_top = gdb->getTop();
                        layer.m_tile.m_bounding.m_right = gdb->getRight();
                        layer.m_tile.m_bounding.m_bottom = gdb->getBottom();
                        layer.m_tile.m_minimumScale = level->m_minimumScale;
                        layer.m_tile.m_maximumScale = level->m_maximumScale;
                        layer.m_tile.m_1c = 0x1000f;
                        if (level->m_labelAmount > 0)
                            layer.m_tile.m_1c = 0x1001f;
                        if (gdb->m_flags >> 1 & 1)
                            layer.m_tile.m_1c |= 0x40000;
                        if (gdb->m_version > 35)
                            layer.m_tile.m_1c |= 0x20000;
                        layer.m_tile.m_40 = database.m_areaStyles;
                        layer.m_tile.m_30 = database.m_lineStyles;
                        layer.m_tile.m_20 = database.m_pointStyles;
                        layer.m_tile.m_50 = database.m_roadIcons;
                    }
                }
                if (!database.m_bounding.isEmpty()) {
                    SGArea &area = m_server->m_navigableArea;
                    if (!(area == database.m_bounding)) {
                        area = database.m_bounding;
                        m_server->notifyAttribute(0xc0000003);
                    }
                }
            }
        }
        unlockMutex(&m_mutex);
        m_changed = 0;
    }
}

void CGGdbController::getStylesFromProperty(const CGGdbDatabaseReference &database, const char *property,
                                            CHBStringList &styles)
{
    CGnTraceScope trace(&traceStyles);
    unsigned short size;
    styles.clear();
    const char *data;
    if (database.get()->getProperty(property, &data, &size)) {
        const char *end = data + size;
        while (data < end) {
            const char *start = data;
            while (data < end) {
                if (*data == 0)
                    break;
                data++;
            }
            unsigned length = data - start;
            data++;
            styles.append(CHBString(start, length));
            GN_TRACE(&traceStyles, GnInfo, (textStyle, property, styles[styles.count() - 1].c_str()));
        }
    }
}

void CGGdbController::requestFreeContainer(const SGSingleContainer &container)
{
    CGnTraceScope trace(&traceFreeContainer);
    if (container.m_type == SGGdbContainer::Tile && container.m_offset < m_server->m_heapBaseHint &&
        container.m_layer < m_server->m_heapBaseHint && (container.m_offset & 3) == 0 && (container.m_layer & 3) == 0) {
        CGGdbTileContainer *tile = (CGGdbTileContainer *)((char *)m_server->m_heapBase + container.m_offset - sizeof(CHeapObject));
        CGGdbTileAttributesContainer *attributes =
            (CGGdbTileAttributesContainer *)((char *)m_server->m_heapBase + container.m_layer - sizeof(CHeapObject));
        if ((isType(tile->m_type, HeapTileSmall) || isType(tile->m_type, HeapTileLarge)) &&
            attributes->m_type == HeapTileAttributes && tile->isInUse() && attributes->isInUse()) {
            releaseContainer(tile);
            releaseContainer(attributes);
        }
    }
}
