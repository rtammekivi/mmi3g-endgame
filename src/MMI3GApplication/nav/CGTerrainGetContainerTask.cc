/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGHydraTaskC2Ev=0x080b3c50 _ZN11CGHydraTaskD2Ev=0x080b3c60 _ZN18CHydraAccessorListC1Ev=0x08c898f0 _ZN18CHydraAccessorListD1Ev=0x08c87cec _ZN19CHydraContainerListC1Ev=0x083f97a4 _ZN19CHydraContainerListD1Ev=0x080afab8 _ZN25CGTerrainGetContainerTaskC1EP19CGTerrainController=0x08ca12d8 _ZN25CGTerrainGetContainerTaskD0Ev=0x08ca1328 _ZN25CGTerrainGetContainerTaskD1Ev=0x08ca13b4 _ZTV25CGTerrainGetContainerTask=0x09813d50 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#include "CGTerrainController.h"
#include "../hydra/CGnSystem.h"

extern const CGTraceInfo executeInfo __asm__("d_09814034");
extern const CGTraceInfo createInfo __asm__("d_09814040");
extern const char timeText[] __asm__("s_09813df4");
extern const char createCondition[] __asm__("s_09813fe8");
extern const char createErrorText[] __asm__("s_09814004");

void *operator new(unsigned size) throw();
double getProcessorSeconds() __asm__("FUN_080b554c");

CGTerrainGetContainerTask::CGTerrainGetContainerTask(CGTerrainController *controller)
    : m_controller(controller), m_isSingle(0), m_session(0), m_context(0), m_layer(0)
{
    CGHydraScope scope;
    m_isDone = 0;
}

CGTerrainGetContainerTask::~CGTerrainGetContainerTask()
{
    CGHydraScope scope;
    m_isSingle = 0;
    m_session = 0;
    m_context = 0;
    m_layer = 0;
    m_containers.clear();
    m_accessors.clear();
    m_isDone = 0;
}

int CGTerrainGetContainerTask::create(CGTerrainController &controller, int isSingle, int session, int context, int layer, const CHydraContainerList &containers, CGTerrainGetContainerTask *&task)
{
    CGTraceScope scope(&createInfo);
    task = new CGTerrainGetContainerTask(&controller);
    if (!task) {
        CGCHECK(2, &createInfo, 85, createCondition, (createErrorText));
        return 0;
    }
    task->m_isSingle = isSingle;
    task->m_session = session;
    task->m_context = context;
    task->m_layer = layer;
    task->m_containers = containers;
    return 1;
}

int CGTerrainGetContainerTask::execute()
{
    CGTraceScope scope(&executeInfo);
    double time = getSeconds();
    double processorTime = getProcessorSeconds();
    int result = m_controller->executeGetContainer(*this);
    time = getSeconds() - time;
    processorTime = getProcessorSeconds() - processorTime;
    if (cgIsTraceEnabled(CGTRACE_CALL)) {
        CGnTimeText text;
        CGnTimeText processorText;
        CGTraceEntry(&executeInfo).log(timeText, formatTime(time, text), formatTime(processorTime, processorText));
    }
    return result;
}
