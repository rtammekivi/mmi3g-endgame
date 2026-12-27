/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGTrailTileC1ERKS_=0x08cf0c4c _ZN11CGTrailTileC1Ev=0x08cf0c28 _ZN11CGTrailTileD1Ev=0x08cc48ec _ZN11CTrailMutexC1Eii=0x080847d8 _ZN11CTrailMutexD1Ev=0x080847ec _ZN12CTrailBoundsC1Ev=0x08ca1598 _ZN14CMostTrailListC2Ev=0x0805f2ec _ZN14CMostTrailListD2Ev=0x0805f374 _ZN15CMostTrackpointC1Ev=0x08e310a8 _ZN15CMostTrackpointD1Ev=0x08e310dc _ZN17CGHydraControllerC2EP13CGHydraServer=0x0924669c _ZN17CGHydraControllerD2Ev=0x092466b0 _ZN17CGTrailControllerC1EP13CGHydraServer=0x08ca29e0 _ZN17CGTrailControllerD0Ev=0x08ca28dc _ZN17CGTrailControllerD1Ev=0x08ca2964 _ZTV17CGTrailController=0x09814100 _ZdlPv=0x0807e414 _Znwj=0x0807e738 memcpy=0x08049910 memset=0x0804b7cc */
#include "CGTrailController.h"

extern const CGTraceInfo operabilityInfo __asm__("d_09815178");
extern const CGTraceInfo connectionInfo __asm__("d_09815184");
extern const CGTraceInfo versionInfo __asm__("d_098150b8");
extern const CGTraceInfo allocInfo __asm__("d_098150dc");
extern const CGTraceInfo syncInfo __asm__("d_09815130");
extern const CGTraceInfo destroyInfo __asm__("d_09815190");
extern const CGTraceInfo createInfo __asm__("d_0981519c");
extern const char operableText[] __asm__("s_09814e90");
extern const char connectedText[] __asm__("s_09814ee8");
extern const char noPrefix[] __asm__("s_09814c78");
extern const char notPrefix[] __asm__("s_09814e88");
extern const char disPrefix[] __asm__("s_09814ee4");
extern const char versionText[] __asm__("s_0981420c");
extern const char mainVersionText[] __asm__("s_09814220");
extern const char accessVersionText[] __asm__("s_09814248");
extern const char syncText[] __asm__("s_09814848");
extern const char destroyText[] __asm__("s_09814f24");
extern const char createText[] __asm__("s_09814f5c");
extern const char createErrorText[] __asm__("s_09814f74");
extern const char createCondition[] __asm__("s_09814f9c");

extern const CGTraceInfo memoryInfo __asm__("d_09815148");
extern const CGTraceInfo sizeInfo __asm__("d_09815154");
extern const char memoryText[] __asm__("s_098149ec");
extern const char differenceText[] __asm__("s_09814a28");
extern const char noSizeText[] __asm__("s_09814ab8");
extern const char sizeText[] __asm__("s_09814af4");

extern const CGTraceInfo cloneInfo __asm__("d_09815100");
extern const CGTraceInfo freeInfo __asm__("d_098150d0");
extern const char cloneCondition[] __asm__("s_09814584");
extern const char cloneErrorText[] __asm__("s_0981459c");

void *operator new(unsigned size) throw();
void *clearMemory(void *data, int value, unsigned size) __asm__("memset");
void *copyMemory(void *target, const void *source, unsigned size) __asm__("memcpy");
int absoluteValue(int value) __asm__("FUN_0804cdac");

CGTrailController::CGTrailController(CGHydraServer *server) : CGHydraController(server), m_mutex(1, 0)
{
    CGHydraScope scope;
    m_isOpen = 0;
    m_isConnected = 0;
    m_isOperable = 0;
    m_count = 0;
    m_start = 0;
    m_tileSize = 0;
    m_capacity = 0;
    m_readPosition = 10;
    m_writePosition = 10;
    clearMemory(m_updates, 0, sizeof(m_updates));
    m_184 = 0;
    m_isUpdating = 0;
    m_200 = 0;
    m_204 = 0;
    m_188 = 0;
    m_192 = 0;
    m_bufferSize = 0;
    resetLatest();
    resetTrackpoints();
    m_startIndex = 1000;
    m_maximumDifference = 10;
    m_minimumStart = 25;
    m_56 = 10000;
    m_60 = 25;
    setBufferSize(200000);
}

CGTrailController::~CGTrailController()
{
    CGHydraScope scope;
    releaseTrackpoints();
}

int CGTrailController::requestMemoryUtilisation(int size)
{
    int isRequested = 1;
    for (unsigned short i = 0; i < m_trails.size(); i++) {
        if (!m_trails.at(i)->requestMemoryUtilisation(size))
            isRequested = 0;
    }
    return isRequested;
}

int CGTrailController::requestTrackpoints(int first, int count)
{
    int isRequested = 1;
    for (unsigned short i = 0; i < m_trails.size(); i++) {
        if (!m_trails.at(i)->requestTrackpoints(first, count))
            isRequested = 0;
    }
    return isRequested;
}

void CGTrailController::detachTrails()
{
    for (unsigned short i = 0; i < m_trails.size(); i++)
        m_trails.at(i)->detach();
}

void CGTrailController::attachTrails()
{
    for (unsigned short i = 0; i < m_trails.size(); i++)
        m_trails.at(i)->attach();
}

void CGTrailController::updateTrails()
{
    if (m_isConnected)
        attachTrails();
    else
        detachTrails();
}

void CGTrailController::notifyLogDevOperabilityChanged(int isOperable)
{
    CGTraceScope scope(&operabilityInfo);
    if (isOperable == m_isConnected)
        return;
    m_isOperable = isOperable;
    CGTRACE(CGTRACE_CALL, &operabilityInfo, (operableText, m_isOperable ? noPrefix : notPrefix));
    updateTrails();
}

void CGTrailController::notifyLogDevConnectionChanged(int isConnected)
{
    CGTraceScope scope(&connectionInfo);
    if (isConnected == m_isConnected)
        return;
    m_isConnected = isConnected;
    if (!isConnected)
        m_isOperable = 0;
    CGTRACE(CGTRACE_CALL, &connectionInfo, (connectedText, m_isConnected ? noPrefix : disPrefix));
    updateTrails();
}

int CGTrailController::create(CGHydraServer *server, CGTrailController *&controller)
{
    CGTraceScope scope(&createInfo);
    CGTRACE(CGTRACE_START, &createInfo, (createText));
    controller = new CGTrailController(server);
    if (!controller) {
        CGCHECK(2, &createInfo, 138, createCondition, (createErrorText));
        return 0;
    }
    controller->printVersionInformation(13);
    CGMostTrailSotCom *trail = 0;
    if (CGMostTrailSotCom::create(*controller, trail))
        controller->m_trails.add(trail);
    return 1;
}

void CGTrailController::destroy()
{
    CGTraceScope scope(&destroyInfo);
    CGTRACE(CGTRACE_START, &destroyInfo, (destroyText));
    m_server->deregisterController(reinterpret_cast<CHydraController *>(this));
    for (;;) {
        int count = m_trails.size();
        if (!count)
            break;
        m_trails.at(count - 1)->device3();
        m_trails.removeLast();
    }
    releaseTrackpoints();
    delete this;
}

void CGTrailController::printVersionInformation(int kind)
{
    if (kind == 13) {
        CGTraceScope scope(&versionInfo);
        CGTRACE(CGTRACE_START, &versionInfo, (versionText));
        CGTRACE(CGTRACE_START, &versionInfo, (mainVersionText));
        CGTRACE(CGTRACE_START, &versionInfo, (accessVersionText));
    }
}

void CGTrailController::resetTrackpoints()
{
    CGHydraScope scope;
    CGHydraScope trackScope;
    m_552 = 0;
    m_556 = 0;
    m_560 = 0;
    m_564 = 0;
    m_568 = 0;
}

void CGTrailController::setBufferSize(unsigned size)
{
    m_bufferSize = size;
    m_capacity = size / 48;
}

void CGTrailController::allocTrackpointBuffer()
{
    CGTraceScope scope(&allocInfo);
    m_tile.clear();
    m_nextTile.clear();
    if (!m_count)
        return;
    int size = m_count + m_start;
    if (size > (int)m_capacity)
        size = m_capacity;
    m_tileSize = size - m_start;
    m_tile = CGTrailTile::create(size, m_server->containerHeap());
    m_nextTile = m_tile;
}

void CGTrailController::completeSyncWithNavi()
{
    CGTraceScope scope(&syncInfo);
    if (m_startIndex == -1)
        return;
    CGTRACE(CGTRACE_CALL, &syncInfo, (syncText));
    pushTrackpointUpdate(m_startIndex, -1, 0, 1);
    doTrackpointUpdates(0);
}

void CGTrailController::clearTrackpoints()
{
    m_readPosition = 10;
    m_writePosition = 10;
    clearMemory(m_updates, 0, sizeof(m_updates));
    m_isUpdating = 0;
    if (!m_tile.isValid())
        return;
    m_tile->setLastIndex(-1);
    CTrailBounds bounds;
    m_tile->setBounds(bounds);
    unsigned size = m_tile->pointsSize();
    clearMemory(m_tile->points(), 0, size);
}

void CGTrailController::extendBounds(int x, int y)
{
    if (!m_tile.isValid())
        return;
    CTrailBounds &bounds = m_tile->bounds();
    if (bounds.m_isValid) {
        if (x < bounds.m_minX)
            bounds.m_minX = x;
        if (x > bounds.m_maxX)
            bounds.m_maxX = x;
        if (y < bounds.m_minY)
            bounds.m_minY = y;
        if (y > bounds.m_maxY)
            bounds.m_maxY = y;
    } else {
        bounds.m_minX = x;
        bounds.m_minY = y;
        bounds.m_maxX = x;
        bounds.m_maxY = y;
        bounds.m_isValid = 1;
    }
}

void CGTrailController::notifyMemoryUtilizationInfos(unsigned trackpoints, unsigned used, unsigned level, unsigned tracks, unsigned points, unsigned free)
{
    CGTraceScope scope(&memoryInfo);
    m_200 = 0;
    if (trackpoints != m_startIndex)
        return;
    m_560 = tracks;
    m_564 = points;
    m_552 = used;
    m_568 = free;
    m_556 = level;
    CGTRACE(CGTRACE_CALL, &memoryInfo, (memoryText, m_552, m_556, m_560, m_564, m_568));
    if (!m_tile.isValid())
        return;
    unsigned difference = absoluteValue(m_552 - m_tile->lastIndex() - 1);
    if (difference > m_maximumDifference) {
        CGTRACE(CGTRACE_CALL, &memoryInfo, (differenceText, difference));
        completeSyncWithNavi();
    }
    m_184 = 0;
    m_188 = 0;
}

void CGTrailController::notifyNaviBufferSizeChanged(unsigned size)
{
    CGTraceScope scope(&sizeInfo);
    if (!size) {
        CGTRACE(CGTRACE_CALL, &sizeInfo, (noSizeText));
        return;
    }
    if (size == m_count)
        return;
    CGTRACE(CGTRACE_CALL, &sizeInfo, (sizeText, size));
    m_count = size;
    m_start = size * 5 / 100;
    if (m_start < m_minimumStart)
        m_start = m_minimumStart;
    allocTrackpointBuffer();
    clearTrackpoints();
    completeSyncWithNavi();
}

void CGTrailController::cloneTrackpointBuffer()
{
    CGTraceScope scope(&cloneInfo);
    CGTrailTile oldTile(m_tile);
    CGTrailTile newTile = CGTrailTile::create(oldTile->size(), m_server->containerHeap());
    if (!newTile.isValid()) {
        if (newTile.isNull())
            CGCHECK(2, &cloneInfo, 1230, cloneCondition, (cloneErrorText, oldTile->size()));
        return;
    }
    copyMemory(newTile->points(), oldTile->points(), newTile->pointsSize());
    newTile->setBounds(oldTile->bounds());
    newTile->setLastIndex(oldTile->lastIndex());
    m_tile = newTile;
}

void CGTrailController::notifyBounds(long long position, long long destination)
{
    CGHydraScope scope;
    CGHydraScope rangeScope;
    if (!m_isOpen || !m_tile.isValid())
        return;
    SHydraTrailRange range;
    range.m_count = 3;
    range.m_layer = 0x0d000000;
    range.m_position = position;
    range.m_destination = destination;
    range.m_minX = m_tile->bounds().m_minX;
    range.m_minY = m_tile->bounds().m_minY;
    range.m_maxX = m_tile->bounds().m_maxX;
    range.m_maxY = m_tile->bounds().m_maxY;
    m_server->vf18(&range);
}

void CGTrailController::addLayers(CHydraTypeList &types, CHydraLayerList &layers)
{
    for (int i = 0; i < types.count(); i++) {
        if (types[i] == 8) {
            layers.append(0x0d000000);
            break;
        }
    }
}

void CGTrailController::requestFreeContainer(const CHydraAccessor &accessor)
{
    CGTraceScope scope(&freeInfo);
    if (accessor.m_kind == 13 &&
        accessor.m_address < m_server->pool().size() &&
        accessor.m_end < m_server->pool().size() &&
        !(accessor.m_address & 3) &&
        !(accessor.m_end & 3)) {
        CTrailTile *tile = reinterpret_cast<CTrailTile *>(m_server->pool().base() + accessor.m_address - reinterpret_cast<int>(&reinterpret_cast<CTrailTile *>(0)->bounds()));
        char *end = reinterpret_cast<char *>(m_server->pool().base() + accessor.m_end);
        if (reinterpret_cast<char *>(tile) == end - 72 && *reinterpret_cast<const unsigned char *>(end - 57) == 20 && tile->isUsed())
            CTrailTile::release(tile);
    }
}
