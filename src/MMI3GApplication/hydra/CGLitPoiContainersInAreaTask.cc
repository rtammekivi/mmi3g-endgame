/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN24CISLitDirectoryReferenceC1Ev=0x08cc4df8 _ZN20CISLitTilesReferenceC1Ev=0x08cdd3f4 _ZN24CISLitDirectoryReferenceC1ERKS_=0x08cc4e1c _ZN20CISLitTilesReferenceC1ERKS_=0x08cdd418 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN7CHBListI7SGPointEC1ERKS1_=0x08c89c74 _ZN7CHBListI7SGPointED1Ev=0x08c89970 _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI18SGContainerElementED1Ev=0x08c87d0c _ZTV28CGLitPoiContainersInAreaTask=0x09812f0c _ZN28CGLitPoiContainersInAreaTaskC1EP15CGLitControlleriiRK7CHBListI7SGPointEjRK24CISLitDirectoryReferenceRK20CISLitTilesReferencet=0x08c9f760 _ZN28CGLitPoiContainersInAreaTaskD1Ev=0x08c9f70c _ZN28CGLitPoiContainersInAreaTaskD0Ev=0x08c9f6b0 _ZN7CHBListI18SGContainerElementE7reserveEi=0x08c8a8c8 _ZN7CHBListI18SGContainerElementE6resizeEiRKS0_=0x08c9f850 memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGLitTasks.h"

extern const CGnTraceContext traceComplete __asm__("d_098131cc");
extern const char textController[] __asm__("s_09812fb4");
extern const char textEmpty[] __asm__("d_09812fc4");

template <> CHBList<SGPoint>::CHBList(const CHBList<SGPoint> &other);
template <> CHBList<SGPoint>::~CHBList();
template <> CHBList<SGContainerElement>::CHBList();
template <> CHBList<SGContainerElement>::~CHBList();

void CGLitPoiContainersInAreaTask::complete()
{
    CGnTraceScope trace(&traceComplete);
    if (m_controller)
        m_controller->responseGetContainersInArea(m_token, m_client, m_containers, m_result);
    else
        GN_ASSERT(&traceComplete, GnError, 224, textController, (textEmpty));
    m_litDirectory.release();
    m_litTiles.release();
}

CGLitPoiContainersInAreaTask::~CGLitPoiContainersInAreaTask()
{
    CGnTraceNull trace;
    m_controller = 0;
}

CGLitPoiContainersInAreaTask::CGLitPoiContainersInAreaTask(CGLitController *controller, int token, int client,
                                                           const CHBList<SGPoint> &area, unsigned layer,
                                                           const CISLitDirectoryReference &litDirectory,
                                                           const CISLitTilesReference &litTiles,
                                                           unsigned short layerIndex)
    : m_controller(controller), m_token(token), m_client(client), m_area(area), m_layer(layer),
      m_litDirectory(litDirectory), m_litTiles(litTiles), m_layerIndex(layerIndex), m_result(0)
{
    CGnTraceNull trace;
}

CGLitPoiContainersInAreaTask *CGLitPoiContainersInAreaTask::create(CGLitController *controller, int token, int client,
                                                                   const CHBList<SGPoint> &area, unsigned layer,
                                                                   const CISLitDirectoryReference &litDirectory,
                                                                   const CISLitTilesReference &litTiles,
                                                                   unsigned short layerIndex)
{
    CGnTraceNull trace;
    return new CGLitPoiContainersInAreaTask(controller, token, client, area, layer, litDirectory, litTiles, layerIndex);
}

template <> void CHBList<SGContainerElement>::reserve(int n);
template void CHBList<SGContainerElement>::resize(int n, const SGContainerElement &fill);
