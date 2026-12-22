/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CTrailMutexD1Ev=0x080847ec _ZN14CMostTrailListD1Ev=0x0805f374 _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN15CMostTrackpointD1Ev=0x08e310dc _ZN17CGHydraControllerD2Ev=0x092466b0 _ZN17CGTrailControllerD0Ev=0x08ca28dc _ZN17CGTrailControllerD1Ev=0x08ca2964 _ZTV17CGTrailController=0x09814100 _ZdlPv=0x0807e414 */
#include "CGTrailController.h"

extern const CGTraceInfo operabilityInfo __asm__("d_09815178");
extern const CGTraceInfo connectionInfo __asm__("d_09815184");
extern const char operableText[] __asm__("s_09814e90");
extern const char connectedText[] __asm__("s_09814ee8");
extern const char noPrefix[] __asm__("s_09814c78");
extern const char notPrefix[] __asm__("s_09814e88");
extern const char disPrefix[] __asm__("s_09814ee4");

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
