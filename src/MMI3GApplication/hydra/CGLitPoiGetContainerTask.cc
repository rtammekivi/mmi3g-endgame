/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN24CISLitDirectoryReferenceC1Ev=0x08cc4df8 _ZN20CISLitTilesReferenceC1Ev=0x08cdd3f4 _ZN24CISLitDirectoryReferenceC1ERKS_=0x08cc4e1c _ZN20CISLitTilesReferenceC1ERKS_=0x08cdd418 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN7CHBListI17SGSingleContainerEC1Ev=0x08c898f0 _ZN7CHBListIyEixEi=0x08407628 _ZTV24CGLitPoiGetContainerTask=0x09812d10 _ZN24CGLitPoiGetContainerTaskC1EP15CGLitControlleriiijPKytRK24CISLitDirectoryReferenceRK20CISLitTilesReferencetPv=0x08c9f070 _ZN7CHBListI17SGSingleContainerE7reserveEi=0x08c8a9b0 _ZN7CHBListI17SGSingleContainerE6resizeEiRKS0_=0x08c9f1d0 memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGLitTasks.h"

extern const CGnTraceContext traceComplete __asm__("d_09812ef4");
extern const char textController[] __asm__("s_09812da8");
extern const char textEmpty[] __asm__("d_09812db8");

template <> CHBList<SGSingleContainer>::CHBList();
template <> void CHBList<SGSingleContainer>::reserve(int n);
template <> unsigned long long &CHBList<unsigned long long>::operator[](int i);

void CGLitPoiGetContainerTask::complete()
{
    CGnTraceScope trace(&traceComplete);
    if (m_controller) {
        if (m_multiple)
            m_controller->responseGetMultipleContainers(m_token, m_client, m_containers, m_result);
        else
            m_controller->responseGetSingleContainer(m_token, m_client, m_container, m_result);
    } else {
        GN_ASSERT(&traceComplete, GnError, 221, textController, (textEmpty));
    }
    m_litDirectory.release();
    m_litTiles.release();
}

CGLitPoiGetContainerTask::CGLitPoiGetContainerTask(CGLitController *controller, int token, int client, int multiple,
                                                   unsigned layer, const unsigned long long *containers,
                                                   unsigned short containerAmount,
                                                   const CISLitDirectoryReference &litDirectory,
                                                   const CISLitTilesReference &litTiles, unsigned short layerIndex,
                                                   void *heapBase)
    : m_controller(controller), m_token(token), m_client(client), m_multiple(multiple), m_layer(layer),
      m_handleAmount(0), m_litDirectory(litDirectory), m_litTiles(litTiles), m_layerIndex(layerIndex),
      m_heapBase(heapBase), m_result(0)
{
    for (unsigned short i = 0; (i < containerAmount & i < MaximumLitContainerAmount) && containers; i++) {
        m_handles[i] = containers[i];
        m_handleAmount = i + 1;
    }
}

CGLitPoiGetContainerTask *CGLitPoiGetContainerTask::create(CGLitController *controller, int token, int client,
                                                           unsigned layer, unsigned long long container,
                                                           const CISLitDirectoryReference &litDirectory,
                                                           const CISLitTilesReference &litTiles,
                                                           unsigned short layerIndex, void *heapBase)
{
    CGnTraceNull trace;
    return new CGLitPoiGetContainerTask(controller, token, client, 0, layer, &container, 1, litDirectory, litTiles,
                                        layerIndex, heapBase);
}

CGLitPoiGetContainerTask *CGLitPoiGetContainerTask::create(CGLitController *controller, int token, int client,
                                                           unsigned layer, CHBList<unsigned long long> containers,
                                                           const CISLitDirectoryReference &litDirectory,
                                                           const CISLitTilesReference &litTiles,
                                                           unsigned short layerIndex, void *heapBase)
{
    CGnTraceNull trace;
    return new CGLitPoiGetContainerTask(controller, token, client, 1, layer, &containers[0], containers.count(),
                                        litDirectory, litTiles, layerIndex, heapBase);
}

template void CHBList<SGSingleContainer>::resize(int n, const SGSingleContainer &fill);
