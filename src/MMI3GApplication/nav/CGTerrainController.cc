/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CSoarReferenceC1EPv=0x08cc48a0 _ZN14CSoarReferenceD1Ev=0x08cc48ec _ZN17CGHydraControllerC2EP13CGHydraServer=0x0924669c _ZN17CGHydraControllerD2Ev=0x092466b0 _ZN18CSoarTerrainHeaderC1Ev=0x08cf0340 _ZN19CGTerrainControllerC1EP13CGHydraServer=0x08ca09e8 _ZN19CGTerrainControllerD0Ev=0x08ca08ec _ZN19CGTerrainControllerD1Ev=0x08ca0970 _ZN19CHydraContainerListC1ERKS_=0x080aff70 _ZN19CHydraContainerListC1Ev=0x083f97a4 _ZN19CHydraContainerListD1Ev=0x080afab8 _ZN23CSoarContainerReferenceD1Ev=0x08cc48ec _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV19CGTerrainController=0x098132c4 _ZdlPv=0x0807e414 _Znwj=0x0807e738 */
#include "CGTerrainController.h"

extern const CGTraceInfo multipleInfo __asm__("d_09813cfc");
extern const CGTraceInfo freeInfo __asm__("d_09813d08");
extern const CGTraceInfo createInfo __asm__("d_09813d20");
extern const CGTraceInfo singleInfo __asm__("d_09813d2c");
extern const char noResource[] __asm__("s_098136fc");
extern const char createText[] __asm__("s_098139d8");
extern const char createErrorText[] __asm__("s_098139f4");
extern const char createCondition[] __asm__("s_09813a1c");
extern const char queueName[] __asm__("s_09813a38");
extern const char queueErrorText[] __asm__("s_09813a4c");
extern const char statusCondition[] __asm__("s_09813410");
extern const char requestText[] __asm__("s_09813b1c");
extern const char singleErrorText[] __asm__("s_09813b38");
extern const char taskText[] __asm__("s_09813b58");
extern const char queuedText[] __asm__("s_09813b88");
extern const CGTraceInfo executeInfo __asm__("d_09813d38");
extern const CGTraceInfo completeInfo __asm__("d_09813d14");
extern const char successText[] __asm__("s_09813784");
extern const char failureText[] __asm__("s_098137a8");
extern const char accessorText[] __asm__("s_09813c00");
extern const char addedText[] __asm__("s_09813c2c");
extern const char noAccessorText[] __asm__("s_09813c50");

void *operator new(unsigned size) throw();

CGTerrainController::CGTerrainController(CGHydraServer *server) : CGHydraController(server), m_queue(0), m_loader(0)
{
    CGHydraScope scope;
    for (unsigned i = 0; i < 16; i++) {
        m_resources[i].m_id = 0;
        m_resources[i].m_name = CHBString(noResource);
    }
}

CGTerrainController::~CGTerrainController()
{
    CGHydraScope scope;
    m_loader.clear();
    m_terrain.clear();
}

int CGTerrainController::create(CGHydraServer *server, CGTerrainController *&controller)
{
    CGTraceScope scope(&createInfo);
    CGTRACE(CGTRACE_START, &createInfo, (createText));
    controller = new CGTerrainController(server);
    if (!controller) {
        CGCHECK(2, &createInfo, 85, createCondition, (createErrorText));
        return 0;
    }
    if (!CGTaskQueue::create(CHBString(queueName), 2, controller->m_queue)) {
        CGCHECK(2, &createInfo, 94, statusCondition, (queueErrorText));
        delete controller;
        controller = 0;
        return 0;
    }
    return 1;
}

void CGTerrainController::requestGetSingleContainer(int session, int context, int layer, unsigned long long container)
{
    CGTraceScope scope(&singleInfo);
    CGTerrainGetContainerTask *task;
    CHydraContainerList containers;
    CGTRACE(CGTRACE_CHANGE, &singleInfo, (requestText, container));
    containers.append(container);
    if (!CGTerrainGetContainerTask::create(*this, 1, session, context, layer, containers, task)) {
        CGTRACE(CGTRACE_CHANGE, &singleInfo, (singleErrorText));
        m_server->errorGetSingleContainer(session);
        return;
    }
    CGTRACE(CGTRACE_CHANGE, &singleInfo, (taskText, container));
    if (!m_queue->add(task)) {
        CGTRACE(CGTRACE_CHANGE, &singleInfo, (singleErrorText));
        m_server->errorGetSingleContainer(session);
        return;
    }
    CGTRACE(CGTRACE_CHANGE, &singleInfo, (queuedText, container));
}

void CGTerrainController::requestGetMultipleContainers(int session, int context, int layer, CHydraContainerList containers)
{
    CGTraceScope scope(&multipleInfo);
    CGTerrainGetContainerTask *task;
    if (!CGTerrainGetContainerTask::create(*this, 0, session, context, layer, containers, task)) {
        m_server->errorGetMultipleContainers(session);
        return;
    }
    if (!m_queue->add(task)) {
        m_server->errorGetMultipleContainers(session);
        return;
    }
}

void CGTerrainController::requestFreeContainer(const CHydraAccessor &accessor)
{
    CGTraceScope scope(&freeInfo);
    if (accessor.m_kind == 12 && accessor.m_address < m_server->pool().size())
        CHydraPool::release(m_server->pool().base() + accessor.m_address - 28);
}

int CGTerrainController::executeGetContainer(CGTerrainGetContainerTask &task)
{
    CGTraceScope scope(&executeInfo);
    const CHydraContainerList &containers = task.m_containers;
    for (int i = 0; i < containers.count(); i++) {
        CSoarContainerReference container;
        CHydraAccessor accessor;
        container = m_terrain.terrain()->container(containers[i]);
        CGTRACE(CGTRACE_CHANGE, &executeInfo, (accessorText, containers[i]));
        if (container.object()) {
            container.object()->addReference();
            accessor.m_kind = 12;
            int address = reinterpret_cast<int>(container.object() + 1);
            accessor.m_address = address - m_server->pool().base();
            CGTRACE(CGTRACE_CHANGE, &executeInfo, (addedText, containers[i]));
            task.m_accessors.append(accessor);
        } else {
            CGTRACE(CGTRACE_CHANGE, &executeInfo, (noAccessorText, containers[i]));
        }
    }
    task.m_isDone = 1;
    return 1;
}

void CGTerrainController::completeGetContainer(CGTerrainGetContainerTask &task)
{
    const CGTraceInfo *info = &completeInfo;
    CGTraceScope scope(&completeInfo);
    if (task.m_isSingle) {
        if (task.m_isDone && task.m_accessors.count() > 0) {
            CHydraContainerList containers(task.m_containers);
            for (int i = 0; i < containers.count(); i++)
                CGTRACE(CGTRACE_CHANGE, info, (successText, containers[i]));
            int session = task.session();
            int context = task.context();
            const CHydraAccessor &accessor = task.m_accessors[0];
            m_server->responseSingleContainer(session, context, reinterpret_cast<const CHydraIdList &>(accessor));
        } else {
            CGTRACE(CGTRACE_CHANGE, info, (failureText));
            m_server->errorGetSingleContainer(task.session());
        }
    } else {
        if (task.m_isDone)
            m_server->responseMultipleContainers(task.session(), task.context(), reinterpret_cast<const CHydraIdList &>(task.m_accessors));
        else
            m_server->errorGetMultipleContainers(task.session());
    }
}
