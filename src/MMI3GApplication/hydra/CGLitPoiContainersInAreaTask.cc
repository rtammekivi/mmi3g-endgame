/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN14CHeapReferenceaSERKS_=0x08cc4914 _ZN24CISLitDirectoryReferenceC1Ev=0x08cc4df8 _ZN20CISLitTilesReferenceC1Ev=0x08cdd3f4 _ZN24CISLitDirectoryReferenceC1ERKS_=0x08cc4e1c _ZN20CISLitTilesReferenceC1ERKS_=0x08cdd418 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN7CHBListI7SGPointEC1ERKS1_=0x08c89c74 _ZN7CHBListI7SGPointED1Ev=0x08c89970 _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI18SGContainerElementED1Ev=0x08c87d0c _ZTV28CGLitPoiContainersInAreaTask=0x09812f0c _ZN28CGLitPoiContainersInAreaTaskC1EP15CGLitControlleriiRK7CHBListI7SGPointEjRK24CISLitDirectoryReferenceRK20CISLitTilesReferencet=0x08c9f760 _ZN28CGLitPoiContainersInAreaTaskD1Ev=0x08c9f70c _ZN28CGLitPoiContainersInAreaTaskD0Ev=0x08c9f6b0 _ZN7CHBListI18SGContainerElementE7reserveEi=0x08c8a8c8 _ZN7CHBListI18SGContainerElementE6resizeEiRKS0_=0x08c9f850 _ZN12CISLitParserC1EP21CISLitDirectoryReader=0x08ccea40 _ZN12CISLitParserD1Ev=0x0822c41c _ZN7CHBListI18SGContainerElementE6insertEiiPKS0_=0x08c8f5d4 _ZN7CHBListI7SGPointEixEi=0x08c8fbb0 memset=0x0804b7cc memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGLitTasks.h"

extern const CGnTraceContext traceComplete __asm__("d_098131cc");
extern const CGnTraceContext traceExecute __asm__("d_098131d8");
extern const char textFalse[] __asm__("s_098130e4");
extern const char textTooLarge[] __asm__("s_098130ec");
extern const char textMaximumSize[] __asm__("s_0981310c");
extern const char textLarge[] __asm__("s_09813134");
extern const char textAreaPoint[] __asm__("s_0981317c");
extern const char textEndlessLoop[] __asm__("s_098131a4");
extern const char textSentinel[] __asm__("s_098131bc");
extern const char textController[] __asm__("s_09812fb4");
extern const char textEmpty[] __asm__("d_09812fc4");

template <> CHBList<SGPoint>::CHBList(const CHBList<SGPoint> &other);
template <> CHBList<SGPoint>::~CHBList();
template <> SGPoint &CHBList<SGPoint>::operator[](int i);
template <> CHBList<SGContainerElement>::CHBList();
template <> CHBList<SGContainerElement>::~CHBList();
template <> void CHBList<SGContainerElement>::reserve(int n);
template <> void CHBList<SGContainerElement>::insert(int index, int n, const SGContainerElement *values);

struct SGLitArea : public SGArea {
    SGLitArea() {}
};

inline const int &getX(const SGPoint &point) { return point.m_x; }
inline const int &getY(const SGPoint &point) { return point.m_y; }

enum { MaximumAreaContainerAmount = 50, MaximumResultSetSize = 1000 };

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

template void CHBList<SGContainerElement>::resize(int n, const SGContainerElement &fill);

bool CGLitPoiContainersInAreaTask::execute()
{
    CGnTraceScope trace(&traceExecute);
    m_result = false;
    if (!(m_litDirectory.isValid() && m_litTiles.isValid() && m_layerIndex < getLayerAmount(m_litTiles.get()))) {
        GN_ASSERT(&traceExecute, GnError, 108, textFalse, (textEmpty));
        return true;
    }
    SGArea bounds;
    bounds.m_from.m_x = bounds.m_to.m_x = m_area[0].m_x;
    bounds.m_from.m_y = bounds.m_to.m_y = m_area[0].m_y;
    int j;
    for (j = 1; j < m_area.count(); j++) {
        if (bounds.m_from.m_x > m_area[j].m_x)
            bounds.m_from.m_x = m_area[j].m_x;
        if (bounds.m_from.m_y > m_area[j].m_y)
            bounds.m_from.m_y = m_area[j].m_y;
        if (bounds.m_to.m_x < m_area[j].m_x)
            bounds.m_to.m_x = m_area[j].m_x;
        if (bounds.m_to.m_y < m_area[j].m_y)
            bounds.m_to.m_y = m_area[j].m_y;
    }
    CISLitParser parser(m_litDirectory.get());
    m_containers.resize(0, SGContainerElement());
    int containers[MaximumAreaContainerAmount];
    SGLitArea areas[MaximumAreaContainerAmount];
    unsigned short tiles[MaximumAreaContainerAmount];
    short elements[MaximumAreaContainerAmount];
    unsigned amount;
    unsigned first = 0;
    int sentinel = 1000;
    do {
        amount = getLitContainersInArea(m_litTiles.get(), m_layerIndex, bounds, parser, first,
                                        MaximumAreaContainerAmount, containers, areas, tiles, elements);
        first += amount;
        m_containers.reserve(m_containers.count() + amount);
        for (unsigned i = 0; i < amount; i++) {
            SGContainerElement container;
            GN_DEBUG();
            container.m_layer = m_layer;
            container.m_area = areas[i];
            container.m_28 = 0;
            container.m_32 = 40;
            container.m_container = containers[i];
            if (tiles[i]) {
                container.m_container |= (unsigned long long)(unsigned)(elements[i] << 16 | tiles[i]) << 32;
                container.m_32 = elements[i] * 32 + 40;
            }
            getLitContainerInformation(m_litDirectory.get(), containers[i], &container.m_28, &container.m_32);
            if (container.m_28) {
                CISLitContainerReference reference = getLitContainerObject(m_litTiles.get(), containers[i]);
                if (reference.isValid())
                    container.m_32 += reference.get()->m_size;
                else
                    container.m_28 = 0;
            }
            m_containers.insert(m_containers.count(), 1, &container);
            if (m_containers.count() >= MaximumResultSetSize) {
                GN_ASSERT(&traceExecute, GnError, 183, textMaximumSize, (textTooLarge));
                return false;
            }
            if ((m_containers.count() & 127) == 0) {
                GN_TRACE(&traceExecute, GnInfo,
                         (textLarge, m_layerIndex, m_containers.count(), (unsigned)(container.m_container >> 32),
                          (unsigned)container.m_container));
                for (j = 0; j < m_area.count(); j++)
                    GN_TRACE(&traceExecute, GnInfo,
                             (textAreaPoint, j, m_area.count(), getX(m_area[j]), getY(m_area[j])));
            }
        }
        if (--sentinel <= 0) {
            GN_ASSERT(&traceExecute, GnError, 202, textSentinel, (textEndlessLoop));
            return false;
        }
    } while (amount == MaximumAreaContainerAmount);
    m_result = true;
    return true;
}
