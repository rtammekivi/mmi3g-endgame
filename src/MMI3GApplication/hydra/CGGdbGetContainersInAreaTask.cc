/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTaskC2Ev=0x080b3c50 _ZN6CGTaskD2Ev=0x080b3c60 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZTV28CGGdbGetContainersInAreaTask=0x0981045c _ZN28CGGdbGetContainersInAreaTaskC1EP15CGGdbControllerP13SGGdbDatabase=0x08c98270 _ZN28CGGdbGetContainersInAreaTaskD1Ev=0x08c9822c _ZN28CGGdbGetContainersInAreaTaskD0Ev=0x08c981e0 _ZN7CHBListI7SGPointEC1Ev=0x08c8b564 _ZN7CHBListI7SGPointED1Ev=0x08c89970 _ZN7CHBListI7SGPointEaSERKS1_=0x08c89d84 _ZN7CHBListI18SGContainerElementEC1Ev=0x08c89990 _ZN7CHBListI18SGContainerElementED1Ev=0x08c87d0c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbController.h"

extern const CGnTraceContext traceCreate __asm__("d_09810690");
extern const char textTaskNotNull[] __asm__("s_0981063c");
extern const char textCanNotInstantiate[] __asm__("s_0981065c");

template <> CHBList<SGPoint>::CHBList();
template <> CHBList<SGPoint>::~CHBList();
template <> CHBList<SGPoint> &CHBList<SGPoint>::operator=(const CHBList<SGPoint> &other);
template <> CHBList<SGContainerElement>::CHBList();
template <> CHBList<SGContainerElement>::~CHBList();

CGGdbGetContainersInAreaTask::~CGGdbGetContainersInAreaTask()
{
    CGnTraceNull trace;
    m_token = 0;
    m_client = 0;
    m_layer = 0;
    m_result = 0;
}

CGGdbGetContainersInAreaTask::CGGdbGetContainersInAreaTask(CGGdbController *controller, SGGdbDatabase *database)
    : m_controller(controller), m_database(database), m_token(0), m_client(0), m_layer(0), m_result(0)
{
    CGnTraceNull trace;
}

bool CGGdbGetContainersInAreaTask::create(CGGdbController *controller, SGGdbDatabase *database, int token, int client,
                                          unsigned layer, const CHBList<SGPoint> &area,
                                          CGGdbGetContainersInAreaTask *&task)
{
    CGnTraceScope trace(&traceCreate);
    task = new CGGdbGetContainersInAreaTask(controller, database);
    if (!task) {
        GN_ASSERT(&traceCreate, GnError, 77, textTaskNotNull, (textCanNotInstantiate));
        return false;
    }
    task->m_token = token;
    task->m_client = client;
    task->m_layer = layer;
    task->m_area = area;
    return true;
}
