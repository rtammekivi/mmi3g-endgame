/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN11CGTaskQueueC1Ev=0x080b0080 _Znwj=0x0807e738 _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#define CHBSTRING_CAPACITY_CTOR
#include "CGTaskQueue.h"

extern const CGnTraceContext traceTaskQueueCreate __asm__("d_093dc758");
extern const char s_createTaskQueue[] __asm__("s_093dbe74");
extern const char s_noTaskQueue[] __asm__("s_093dbeac");
extern const char s_taskQueueNotNull[] __asm__("s_093dbecc");
extern const char s_tooManyThreads[] __asm__("s_093dbee0");
extern const char s_threadAmountInRange[] __asm__("s_093dbef4");
extern const char s_threadPrefix[] __asm__("s_093dbf2c");
extern const char s_threadSuffix[] __asm__("s_093dbf34");
extern const char s_noThread[] __asm__("s_093dbf48");
extern const char s_threadIdValid[] __asm__("s_093dbf78");

inline void appendText(CHBString &string, const char *text)
{
    if (*text)
        string += text;
}

bool CGTaskQueue::create(const CHBString &name, unsigned threadAmount, CGTaskQueue *&taskQueue)
{
    CGnTraceScope trace(&traceTaskQueueCreate);
    char letter[2];
    GN_TRACE(&traceTaskQueueCreate, GnInfo, (s_createTaskQueue, name.c_str(), threadAmount));
    taskQueue = new CGTaskQueue;
    if (!taskQueue) {
        GN_ASSERT(&traceTaskQueueCreate, GnFatal, 345, s_taskQueueNotNull, (s_noTaskQueue));
        return false;
    }
    taskQueue->m_name = name;
    if (threadAmount > 4) {
        GN_ASSERT(&traceTaskQueueCreate, GnError, 354, s_threadAmountInRange, (s_tooManyThreads));
        threadAmount = 4;
    }
    taskQueue->m_threadAmount = threadAmount;
    letter[1] = 0;
    int length = name.length() + 23;
    for (unsigned i = 0; i < taskQueue->m_threadAmount; i++) {
        CHBString threadName(length);
        letter[0] = 'A' + i;
        appendText(threadName, s_threadPrefix);
        if (name.length())
            threadName += name;
        appendText(threadName, s_threadSuffix);
        if (*letter)
            threadName += letter;
        taskQueue->m_threadIds[i] = CGTaskWorkerThreadLauncher::create(taskQueue, threadName.c_str());
        if (taskQueue->m_threadIds[i] == InvalidThreadId)
            GN_ASSERT(&traceTaskQueueCreate, GnError, 377, s_threadIdValid, (s_noThread, threadName.c_str()));
    }
    return true;
}
