/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fomit-frame-pointer -fcheck-new -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN14CHeapReferenceC1ERKS_=0x08cc4888 _ZN14CHeapReferenceC2ERKS_=0x08cc4888 _ZN14CHeapReferenceD1Ev=0x08cc48ec _ZN14CHeapReferenceD2Ev=0x08cc48ec _ZN22CGGdbRawRouteReferenceC1Ev=0x08c90248 _ZN7CHBListI20SGGdbRouteConversionEixEi=0x08c9216c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGGdbRouteConversionTask.h"

template <> SGGdbRouteConversion &CHBList<SGGdbRouteConversion>::operator[](int i);

extern const CGnTraceContext traceHandleConversions __asm__("d_0980e2ec");
extern const char textFalse[] __asm__("s_0980d224");
extern const char textNotRunning[] __asm__("s_0980dc94");
extern const char textAlreadyActive[] __asm__("s_0980dcac");
extern const char textSuspended[] __asm__("s_0980dccc");
extern const char textGdbOpen[] __asm__("s_0980dce8");
extern const char textGdbNotAvailable[] __asm__("s_0980dd0c");
extern const char textRemoving[] __asm__("s_0980dd38");
extern const char textCanNotAddTask[] __asm__("s_0980dd98");
extern const char textCreateReturned[] __asm__("s_0980ddcc");
extern const char textNewTask[] __asm__("s_0980de04");
extern const char textTaskQueuePointer[] __asm__("s_0980de0c");
extern const char textConvertTaskQueue[] __asm__("s_0980de34");
extern const char textEndlessLoop[] __asm__("s_0980de48");
extern const char textSentinel[] __asm__("s_0980de60");

int isOpen(const CGGdbDatabase *gdb) __asm__("FUN_08c90256");

void CGGdbRouteController::handleConversionTasks()
{
    CGnTraceScope trace(&traceHandleConversions);
    CGnTraceNull startTrace;
    if (m_isConversionRunning) {
        GN_ASSERT(&traceHandleConversions, GnError, 797, textNotRunning, (textAlreadyActive));
        return;
    }
    if (m_server->isBusy(1)) {
        GN_TRACE(&traceHandleConversions, GnInfo, (textSuspended));
        return;
    }
    CGGdbDatabaseReference gdb = m_gdbController->getDatabase(0);
    if (!(!gdb.isNull() && isOpen(gdb.get()))) {
        if (!(!gdb.isNull() && isOpen(gdb.get())))
            GN_ASSERT(&traceHandleConversions, GnError, 811, textGdbOpen, (textGdbNotAvailable));
        return;
    }
    int sentinel = m_conversions.count() + 1;
    do {
        sentinel--;
        int next = -1;
        int level = -1;
        for (int i = 0; i < m_conversions.count(); i++) {
            if ((unsigned)m_conversions[i].m_startTime < getMilliseconds()
                && (next < 0 || m_conversions[i].m_0 < level)) {
                next = i;
                level = m_conversions[i].m_0;
            }
        }
        if (next < 0)
            return;
        SGGdbRouteConversion &conversion = m_conversions[next];
        CGnTraceNull conversionTrace;
        CGGdbRawRouteReference rawRoute;
        getRoute(conversion.m_key, rawRoute);
        int route = findRoute(conversion.m_key);
        if (route < 0 || !rawRoute.isValid() || rawRoute->m_path.getRouteId() != conversion.m_rawRouteId
            || rawRoute->m_path.isTransferring() || rawRoute->m_path.isObsolete()) {
            GN_TRACE(&traceHandleConversions, GnInfo,
                     (textRemoving, next, conversion.m_level, conversion.m_rawRouteId, level, route,
                      rawRoute.isValid() ? rawRoute->m_path.getRouteId() : 0, conversion.m_rawRouteId,
                      rawRoute.isValid() ? rawRoute->m_path.m_isTransferring : -1,
                      rawRoute.isValid() ? rawRoute->m_path.m_isObsolete : -1));
            removeConversionTask(next);
        } else {
            CGnTraceNull taskTrace;
            CGTask *task = CGGdbRouteConversionTask::create(conversion, rawRoute, gdb, this);
            if (task && m_convertTaskQueue) {
                if (m_convertTaskQueue->addTask(task)) {
                    m_isConversionRunning = 1;
                } else {
                    GN_ASSERT(&traceHandleConversions, GnError, 877, textFalse, (textCanNotAddTask));
                    task->destroy();
                }
            } else {
                if (!task)
                    GN_ASSERT(&traceHandleConversions, GnError, 883, textNewTask, (textCreateReturned));
                if (!m_convertTaskQueue)
                    GN_ASSERT(&traceHandleConversions, GnError, 884, textConvertTaskQueue,
                              (textTaskQueuePointer));
            }
        }
    } while (!isConversionRunning() && sentinel >= 0);
    if (sentinel < 0)
        GN_ASSERT(&traceHandleConversions, GnError, 891, textSentinel, (textEndlessLoop));
}
