/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _ZN23COrionContainerReceiverC2Ev=0x08cdf788 _ZN23COrionContainerReceiverD2Ev=0x08cdf794 _ZN30CGAtlasGetContainersInAreaTaskC1EP17CGAtlasControllerP15SGAtlasDatabaseRK7CHBListI7SGPointE=0x08c8f8cc _ZN30CGAtlasGetContainersInAreaTaskD1Ev=0x08c8faf8 _ZN30CGAtlasGetContainersInAreaTaskD0Ev=0x08c8fa28 _ZTV30CGAtlasGetContainersInAreaTask=0x0980c79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN7CHBListI7SGPointEC1ERKS1_=0x08c89c74 _ZN7CHBListI7SGPointED1Ev=0x08c89970 _ZN7CHBListI7SGPointE6removeEii=0x08c8f1e4 _ZN7CHBListI7SGPointEixEi=0x08c8fbb0 _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI18SGContainerElementED1Ev=0x08c87d0c _ZN7CHBListI18SGContainerElementE6removeEii=0x08c8f248 memcpy=0x08049910 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGAtlasTasks.h"

extern const CGnTraceContext traceCreate __asm__("d_0980ca20");
extern const char textTaskNotNull[] __asm__("s_0980c920");
extern const char textCanNotInstantiate[] __asm__("s_0980c944");

template <> CHBList<SGPoint>::CHBList(const CHBList<SGPoint> &other);
template <> CHBList<SGPoint>::~CHBList();
template <> void CHBList<SGPoint>::remove(int first, int last);
template <> CHBList<SGContainerElement>::~CHBList();
template <> void CHBList<SGContainerElement>::remove(int first, int last);

CGAtlasGetContainersInAreaTask::CGAtlasGetContainersInAreaTask(CGAtlasController *controller,
    SGAtlasDatabase *database, const CHBList<SGPoint> &area)
    : m_controller(controller), m_database(database), m_token(0), m_client(0), m_layer(0), m_area(area), m_minimum(0),
      m_maximum(0), m_result(0)
{
    CGnTraceNull trace;
    m_bounds.clear();
}

bool CGAtlasGetContainersInAreaTask::create(CGAtlasController *controller, SGAtlasDatabase *database, int token,
    int client, unsigned layer, const CHBList<SGPoint> &area, CGAtlasGetContainersInAreaTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGAtlasGetContainersInAreaTask(controller, database, area);
    if (!task) {
        GN_ASSERT(&traceCreate, GnError, 101, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    task->m_token = token;
    task->m_client = client;
    task->m_layer = layer;
    return true;
}

CGAtlasGetContainersInAreaTask::~CGAtlasGetContainersInAreaTask()
{
    CGnTraceNull trace;
    m_token = 0;
    m_client = 0;
    m_layer = 0;
    removeAll(m_area);
    m_bounds.clear();
    m_minimum = 0;
    m_maximum = 0;
    removeAll(m_containers);
    m_result = 0;
}
