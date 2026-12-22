/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 _ZN13CGSceneryData12hasNewImagesEv=0x08d12a68 _ZN13CGSceneryData13takeContainerEv=0x08d13b80 _ZN13CGSceneryData14isLimitReachedEi=0x08d13424 _ZN13CGSceneryData16hasNewContainersEv=0x08d12a28 _ZN13CGSceneryData9setCentreERK12CScreenPoint=0x08d12ac8 _ZN13CGSceneryData9takeImageEv=0x08d13ff8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6removeEii=0x08d136e8 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6resizeEiRKS2_=0x08d13a90 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEixEi=0x08d13534 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6removeEii=0x08d137cc _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6resizeEiRKS2_=0x08d13f08 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEixEi=0x08d13568 _ZN7CHBListIP23CGSceneryImageContainerEixEi=0x08d13644 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN13CGSceneryData13clientCreatedEP13CGHydraClient=0x08d18f8c _ZN13CGSceneryData14cancelRequestsEi=0x08d14af0 _ZN13CGSceneryData14freeContainersEv=0x08d14ee8 _ZN13CGSceneryData18containersReleasedEv=0x08d17ec0 _ZN13CGSceneryData18takeCurrentRequestEP11CScreenRect=0x08d14bbc _ZN13CGSceneryData21discardCurrentRequestEv=0x08d17f28 _ZN7CHBListI16CGSceneryRequestE6removeEii=0x08d14a5c _ZN7CHBListI16CGSceneryRequestEixEi=0x08d1359c _ZN13CGSceneryData14cancelRequestsEj=0x08d14af0 _ZThn12_N13CGSceneryData18containersReleasedEv=0x08d17eb4 _ZThn4_N13CGSceneryData13clientCreatedEP13CGHydraClient=0x08d18f80 _ZN13CGSceneryData18takeCurrentRequestEP16CGSceneryRequest=0x08d14bbc _ZN13CGSceneryData11requestNextEv=0x08d17b70 _ZN11CHBMapEntryIjjEC1ERKjS2_=0x08073f18 _ZN11CHBMapEntryIjjED1Ev=0x08052edc _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CGSceneryData12requestAreasEv=0x08d17fac _ZN13CGSceneryData12updateLayersEv=0x08d18ca0 _ZN13CGSceneryDataC1Eijj=0x08d151d4 _ZN13CHBSortedListI11CHBMapEntryIjjE17CHBCompareEntriesIS1_14CHBCompareKeysIjEEE12insertSortedERKS1_=0x0807520c _ZN13CHBSortedListIP23CGSceneryImageContainer21CGCompareContainerIdsEC1Ei=0x08d12e9c _ZN7CHBListI11CHBMapEntryIjjEE6resizeEiRKS1_=0x08d18c1c _ZN7CHBListI16CGSceneryRequestEC2Ev=0x08d12c58 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEC1Ev=0x08d12fc8 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEC1Ev=0x08d12fe0 _ZN7CHBListIiE4swapERS0_=0x080d6ba8 _ZN7CHBListIiE6insertEiiPKi=0x0806bdc8 _ZN7CHBListIiEC2Ei=0x08069378 _ZN7CHBListIiEC2Ev=0x08073e7c _ZN7CHBListIiED2Ev=0x0804d504 _ZN7CHBListIiEixEi=0x0806baf8 _ZTV13CGSceneryData=0x098309ec _ZTV17CGSceneryProvider=0x0956e7e0 _ZTV21CGHydraClientListener=0x09830b98 _ZTV21CGHydraResultListener=0x09830ba4 */
#include "CGSceneryData.h"

extern const CHBTraceInfo d_cancelRequests __asm__("d_09d0cc14");
extern const CHBTraceInfo d_takeCurrentRequest __asm__("d_09d0cc38");
extern const CHBTraceInfo d_containersReleased __asm__("d_09d0cc08");
extern const CHBTraceInfo d_clientCreated __asm__("d_09d0cd34");
extern const char s_cancelling[] __asm__("s_09830c44");
extern const char s_gotTile[] __asm__("s_09830c64");
extern const char s_clientCreated[] __asm__("s_098310f8");
extern const unsigned long long g_invalidTile __asm__("d_09830ac0");

void CGSceneryData::cancelRequests(unsigned layer)
{
    CHBTrace trace(&d_cancelRequests);
    for (int i = 0; i < m_requests.count(); i++) {
        if (layer == m_requests[i].m_id.m_layer) {
            trace.info(s_cancelling, m_requests[i].id().m_layer, m_requests[i].id().m_tile);
            m_requests.remove(i, i);
            if (i == m_currentRequest)
                m_currentRequest = -1;
            else if (i < m_currentRequest)
                m_currentRequest--;
            i--;
        }
    }
}

CGHydraTileId CGSceneryData::takeCurrentRequest(CGSceneryRequest *taken)
{
    CHBTrace trace(&d_takeCurrentRequest);
    if (m_currentRequest >= 0) {
        CGSceneryRequest request(m_requests[m_currentRequest]);
        taken->m_bounds = request.m_bounds;
        trace.info(s_gotTile, request.m_id.m_layer, request.m_id.m_tile, request.m_type);
        m_requests.remove(m_currentRequest, m_currentRequest);
        m_currentRequest = -1;
        return request.m_id;
    }
    hbAssertFailed(1669, s_CGSceneryData_cpp);
    CGHydraTileId invalid(0, g_invalidTile);
    return invalid;
}

void CGSceneryData::containersReleased()
{
    CHBTrace trace(&d_containersReleased);
    CGSceneryLock lock(&m_mutex);
    freeContainers();
    if (!m_isRequesting)
        requestNext();
}

void CGSceneryData::discardCurrentRequest()
{
    if (m_requests.count() == 0) {
        hbAssertFailed(943, s_CGSceneryData_cpp);
    } else if (m_currentRequest < 0) {
        hbAssertFailed(943, s_CGSceneryData_cpp);
    } else {
        m_requests.remove(m_currentRequest, m_currentRequest);
        m_currentRequest = -1;
    }
    if (m_isRequesting != 1)
        hbAssertFailed(961, s_CGSceneryData_cpp);
    requestNext();
}

void CGSceneryData::clientCreated(CGHydraClient *client)
{
    CHBTrace trace(&d_clientCreated);
    CGSceneryLock lock(&m_mutex);
    m_client = client;
    if (client) {
        trace.info(s_clientCreated);
        m_client->addListener(0xc0000000, (CGHydraListener *)this);
        updateLayers();
    }
}
