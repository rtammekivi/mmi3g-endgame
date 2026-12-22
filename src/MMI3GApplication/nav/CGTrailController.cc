/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGTrailTileD1Ev=0x08cc48ec _ZN11CTrailMutexD1Ev=0x080847ec _ZN14CMostTrailListD1Ev=0x0805f374 _ZN15CMostTrackpointD1Ev=0x08e310dc _ZN17CGHydraControllerD2Ev=0x092466b0 _ZN17CGTrailControllerC1EP13CGHydraServer=0x08ca29e0 _ZN17CGTrailControllerD0Ev=0x08ca28dc _ZN17CGTrailControllerD1Ev=0x08ca2964 _ZTV17CGTrailController=0x09814100 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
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

void *operator new(unsigned size) throw();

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
        CGPRINT(CGTRACE_START, &versionInfo, (versionText));
        CGPRINT(CGTRACE_START, &versionInfo, (mainVersionText));
        CGPRINT(CGTRACE_START, &versionInfo, (accessVersionText));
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
