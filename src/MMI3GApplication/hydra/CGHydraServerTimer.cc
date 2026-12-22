/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
#include "CGHydraServer.h"
#include "CGFileResourceAdministrator.h"
#include "CGnSystem.h"
#include "CGnTrace.h"
#include "CHeapObject.h"
#include "CMutex.h"

extern int mutexTableCount __asm__("d_09a318e4");
extern CMutex *mutexTable[256] __asm__("d_09a6bd10");
extern const CGnTraceContext traceResourceTimer __asm__("d_093dc764");
extern const CGnTraceContext traceHeapStatistic __asm__("d_093dc770");
extern const CGnTraceContext traceBusyTimer __asm__("d_093dc77c");
extern const char textUpdatePatterns[] __asm__("s_093dc078");
extern const char textRubbish[] __asm__("s_093dc094");
extern const char textMutex[] __asm__("s_093dc09c");
extern const char textLocked[] __asm__("s_093dc0c8");
extern const char textUsed[] __asm__("s_093dc0f8");
extern const char textSizes[] __asm__("s_093dc150");

void CGHydraServer::processTimerEvent(CHBTimerEvent *event)
{
    if (*event->m_timer == m_resourceTimer) {
        CGnTraceScope trace(&traceResourceTimer);
        m_resourceVersion = 0;
        notifyAttribute(0xc0000004);
        GN_TRACE(&traceResourceTimer, GnInfo, (textUpdatePatterns));
        for (int i = 0; i < m_resourceAdministrators.count(); i++)
            m_resourceAdministrators[i]->updateResourceNamePatterns();
    } else if (*event->m_timer == m_heapStatistic.m_timer) {
        CGnTraceScope trace(&traceHeapStatistic);
        m_heapStatistic.m_count++;
        if (m_heapManagement && isTraceEnabled(GnStatus)) {
            bool isComplete = false;
            if (m_heapStatistic.m_count == 6 || m_heapStatistic.m_count % 90 == 0) {
                isComplete = true;
                printThreads();
                for (unsigned i = 0; i < LayerHandlerAmount; i++) {
                    if (m_layerHandlers[i])
                        m_layerHandlers[i]->onVersion(i);
                }
            }
            for (int i = 0; (i < mutexTableCount) & (i < 256); i++) {
                CMutex *mutex = mutexTable[i];
                if (mutex) {
                    const char *name = mutex->m_name == mutex->m_copyOfName ? mutex->m_name : textRubbish;
                    int threadId = mutex->m_threadId;
                    int lockCounter = mutex->m_lockCounter;
                    if (lockCounter != 0 || isComplete)
                        GN_TRACE(&traceHeapStatistic, GnStatus, (textMutex, i, lockCounter, threadId, name));
                }
            }
            int amount = m_heapStatistic.m_count + 1;
            if (amount > SGHeapStatistic::TimeAmount)
                amount = SGHeapStatistic::TimeAmount;
            int i;
            for (i = amount - 1; i > 0; i--)
                m_heapStatistic.m_times[i] = m_heapStatistic.m_times[i - 1];
            m_heapStatistic.m_times[0] = getHeapTime();
            unsigned sizes[SGHeapStatistic::TimeAmount];
            int counts[SGHeapStatistic::TimeAmount];
            m_heapManagement->getAllocatedMemorySize(amount, m_heapStatistic.m_times, sizes, counts);
            GN_TRACE(&traceHeapStatistic, GnStatus, (textLocked, m_heapStatistic.m_count, sizes[0], counts[0]));
            unsigned sum = sizes[0];
            for (i = 1; (i <= m_heapStatistic.m_count) & (i < SGHeapStatistic::TimeAmount); i++) {
                sum += sizes[i];
                GN_TRACE(&traceHeapStatistic, GnStatus,
                         (textUsed, m_heapStatistic.m_count, sizes[i], counts[i], (i - 1) * 10, i * 10,
                          m_heapStatistic.m_times[i], sum));
            }
            int freeCounts[16];
            unsigned freeSizes[16];
            m_heapManagement->getFreeMemorySize(freeCounts, freeSizes);
            GN_TRACE(&traceHeapStatistic, GnStatus,
                     (textSizes, freeSizes[15], freeSizes[14], freeSizes[13], freeSizes[12], freeSizes[11], freeSizes[10],
                      freeSizes[9], freeSizes[8], freeSizes[7], freeSizes[6], freeSizes[5], freeSizes[4], freeSizes[3],
                      freeSizes[2], freeSizes[1], freeSizes[0]));
        }
    } else if (*event->m_timer == m_busyTimer) {
        CGnTraceScope trace(&traceBusyTimer);
        bool isExpired = false;
        if (m_isBusy && getMilliseconds() >= m_busyEnd)
            isExpired = true;
        for (unsigned i = FirstBusyHandler; i <= LastBusyHandler; i++) {
            CGLayerHandler *handler = m_layerHandlers[i];
            if (handler) {
                handler->checkBusy();
                if (isExpired)
                    handler->releaseMemory();
            }
        }
        if (isExpired)
            m_isBusy = 0;
    }
}
