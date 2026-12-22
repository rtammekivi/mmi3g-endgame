/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN15CGTaskQueueBaseC1Ev=0x080b3890 _ZN15CGTaskQueueBaseD1Ev=0x080b3698 _ZN15CGTaskQueueBaseD2Ev=0x080b35f0 _ZN15CGTaskQueueBaseD0Ev=0x080b3740 _ZTV15CGTaskQueueBase=0x093dd8c0 _ZN19CGTaskEventReceiverC1Ev=0x080b3870  _ZN15CGTaskEventBaseC2EP6CGTask=0x080b359c memcpy=0x08049910 _ZN9CHBStringD1Ev=0x08077774 _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN12CHBMutexPairD1Ev=0x080847ec _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CGTask.h"
#include "CGTaskQueue.h"
#include "CGTaskWorkerThread.h"

extern "C" void *memcpy(void *to, const void *from, unsigned size);

class CGTaskEventBase {
public:
    CGTaskEventBase(CGTask *task);
    void send() __asm__("FUN_080b39ec");

    CGTask *m_task;
};

class CGTaskEvent : public CGTaskEventBase {
public:
    CGTaskEvent(CGTask *task) : CGTaskEventBase(task) {}
};

extern const CGnTraceContext traceExecute __asm__("d_093ddad0");

extern CGTaskEventReceiver *taskEventReceiver __asm__("d_09a318bc");
extern int taskEventReceiverUsers __asm__("d_09a318c0");

CGTaskQueueBase::CGTaskQueueBase() : m_mutex(1, 0), m_threadIds(), m_threadAmount(0), m_waitingAmount(0), m_taskAmount(0)
{
    CGnTraceNull trace;
    for (unsigned i = 0; i < 4; i++) {
        m_threadIds[i] = InvalidThreadId;
        m_waitingThreads[i] = 0;
    }
    for (unsigned i = 0; i < 256; i++)
        m_tasks[i] = 0;
    if (taskEventReceiverUsers == 0) {
        taskEventReceiver = new CGTaskEventReceiver;
        taskEventReceiver->start();
    }
    taskEventReceiverUsers++;
}

CGTaskQueueBase::~CGTaskQueueBase()
{
    CGnTraceNull trace;
    if (--taskEventReceiverUsers == 0) {
        taskEventReceiver->stop();
        delete taskEventReceiver;
        taskEventReceiver = 0;
    }
    for (unsigned i = 0; i < 4; i++) {
        m_threadIds[i] = InvalidThreadId;
        m_waitingThreads[i] = 0;
    }
    m_threadAmount = 0;
    m_waitingAmount = 0;
    for (unsigned i = 0; i < 256; i++)
        m_tasks[i] = 0;
    m_taskAmount = 0;
}

void CGTaskQueueBase::execute(CGTaskWorkerThread *thread)
{
    CGnTraceScope trace(&traceExecute);
    do {
        lockMutex(&m_mutex);
        if (m_taskAmount > 0) {
            CGTask *task = m_tasks[0];
            m_taskAmount--;
            if (m_taskAmount > 0)
                memcpy(&m_tasks[0], &m_tasks[1], m_taskAmount * sizeof(m_tasks[0]));
            m_tasks[m_taskAmount] = 0;
            unlockMutex(&m_mutex);
            if (task->execute()) {
                CGTaskEvent(task).send();
            } else {
                task->destroy();
            }
            thread->resume();
        } else {
            m_waitingThreads[m_waitingAmount] = thread;
            m_waitingAmount++;
            unlockMutex(&m_mutex);
        }
    } while (thread->CGWorkerThread::wait(-1));
}
