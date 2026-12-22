/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN24CISLitDirectoryReferenceC1Ev=0x08cc4df8 _ZN20CISLitTilesReferenceC1Ev=0x08cdd3f4 _ZN24CISLitDirectoryReferenceC1ERKS_=0x08cc4e1c _ZN20CISLitTilesReferenceC1ERKS_=0x08cdd418 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN7CHBListI17SGSingleContainerEC1Ev=0x08c898f0 _ZN12CISLitParserC1EP21CISLitDirectoryReader=0x08ccea40 _ZN12CISLitParserD1Ev=0x0822c41c _ZN7CHBListI17SGSingleContainerE6insertEiiPKS0_=0x08c8e500 memset=0x0804b7cc _ZN7CHBListIyEixEi=0x08407628 _ZTV24CGLitPoiGetContainerTask=0x09812d10 _ZN24CGLitPoiGetContainerTaskC1EP15CGLitControlleriiijPKytRK24CISLitDirectoryReferenceRK20CISLitTilesReferencetPv=0x08c9f070 _ZN7CHBListI17SGSingleContainerE7reserveEi=0x08c8a9b0 _ZN7CHBListI17SGSingleContainerE6resizeEiRKS0_=0x08c9f1d0 memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGLitTasks.h"

extern const CGnTraceContext traceComplete __asm__("d_09812ef4");
extern const CGnTraceContext traceExecute __asm__("d_09812f00");
extern const char textValid[] __asm__("s_09812e48");
extern const char textResult[] __asm__("s_09812ea4");
extern const char textController[] __asm__("s_09812da8");
extern const char textEmpty[] __asm__("d_09812db8");

double getThreadSeconds() __asm__("FUN_080b554c");

template <> CHBList<SGSingleContainer>::CHBList();
template <> void CHBList<SGSingleContainer>::reserve(int n);
template <> void CHBList<SGSingleContainer>::resize(int n, const SGSingleContainer &fill);
template <> void CHBList<SGSingleContainer>::insert(int index, int n, const SGSingleContainer *values);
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

bool CGLitPoiGetContainerTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    double seconds = getSeconds();
    double threadSeconds = getThreadSeconds();
    if (!(m_litDirectory.isValid() && m_litTiles.isValid() && m_layerIndex < getLayerAmount(m_litTiles.get())
          && m_controller)) {
        if (!(m_litDirectory.isValid() && m_litTiles.isValid() && m_layerIndex < getLayerAmount(m_litTiles.get())
              && m_controller))
            GN_ASSERT(&traceExecute, GnError, 144, textValid, (textEmpty));
        return true;
    }
    CISLitParser parser(m_litDirectory.get());
    if (m_multiple) {
        m_containers.resize(0, SGSingleContainer());
        m_containers.reserve(m_handleAmount);
    }
    for (unsigned short i = 0; i < m_handleAmount; i++) {
        unsigned container = getLow(m_handles[i]);
        unsigned short tile = getTile(m_handles[i]);
        short element = getElement(m_handles[i]);
        CISLitContainerReference reference = getLitContainer(m_litTiles.get(), container, parser,
                                                             m_litDirectory->getDatabase());
        if (reference.isValid()) {
            addReference(reference.get());
            m_container.m_type = 4;
            m_container.m_offset = (const char *)getContainerData(reference.get()) - (const char *)m_heapBase;
            m_container.m_litPosition.m_0 = 0;
            m_container.m_litPosition.m_tile = tile;
            m_container.m_litPosition.m_element = element;
            if (m_multiple)
                m_containers.insert(m_containers.count(), 1, &m_container);
            m_result = true;
        }
    }
    if (m_result) {
        CGnTimeText text;
        CGnTimeText threadText;
        seconds = getSeconds() - seconds;
        threadSeconds = getThreadSeconds() - threadSeconds;
        GN_TRACE(&traceExecute, GnInfo,
                 (textResult, m_layer, (unsigned)(m_handles[0] >> 32), (unsigned)m_handles[0], m_handleAmount,
                  formatTime(seconds, text), formatTime(threadSeconds, threadText)));
    } else {
        delayThread(500);
    }
    return true;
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
