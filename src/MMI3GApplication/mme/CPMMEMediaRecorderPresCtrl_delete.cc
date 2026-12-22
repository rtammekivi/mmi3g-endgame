/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SRecorderMessageC1Ev=0x0918eec0 _ZN16SRecorderMessageD1Ev=0x0918ef10 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceResponseMarkedCapacity __asm__("d_09cf7ed0");
extern const CHBTraceInfo traceContinueDeleting __asm__("d_09cf7e94");
extern const char msgFreeSpace[] __asm__("s_095e8df4");
extern const char msgDeleteFreeSpace[] __asm__("s_095e8e20");
extern const char msgNothingToDelete[] __asm__("s_095e8f48");
extern const char sqlDeleteFiles[] __asm__("s_095e8f70");
extern const char msgDeleting[] __asm__("s_095e8f98");

enum { TRACE_DEBUG = 64 };
enum { MESSAGE_IDLE = 0, MESSAGE_DELETING = 1, MESSAGE_DELETED = 2 };

static inline int isSet(const int &value)
{
    if (value)
        return 1;
    else
        return 0;
}

void CPMMEMediaRecorderPresCtrl::responseMarkedCapacity(const int &isAllSelected)
{
    CHBTrace trace(&traceResponseMarkedCapacity);
    if (m_requests.isPending()) {
        if (!m_hasCapacity) {
            m_dms.queryFreeSpace();
        } else {
            unsigned long long freeSpace = m_importFreeSpace;
            trace.info(msgFreeSpace, freeSpace, isSet(isAllSelected));
            responseCapacity(0, (long long)m_importFreeSpace, isAllSelected);
        }
    } else {
        const unsigned long long &freeSpace = m_deleteFreeSpace;
        trace.info(msgDeleteFreeSpace, freeSpace, isSet(isAllSelected));
        responseCapacity(0, (long long)m_deleteFreeSpace, isAllSelected);
    }
}

void CPMMEMediaRecorderPresCtrl::continueDeleting()
{
    CHBTrace trace(&traceContinueDeleting);
    if (m_progress.totalDeletes == 0) {
        TRACE_INFO(trace, msgNothingToDelete);
        SRecorderMessage message;
        message.reason = MESSAGE_DELETING;
        sendMessage(message);
        updateDeleteProgress(100);
        message.reason = MESSAGE_DELETED;
        sendMessage(message);
        message.reason = MESSAGE_IDLE;
        sendMessage(message);
        m_requests.clearImport();
        return;
    }
    m_requests.beginDelete();
    m_progress.doneDeletes = 0;
    removeDeletedFiles();
    SRecorderMessage message;
    message.reason = MESSAGE_DELETING;
    sendMessage(message);
    updateDeleteProgress(0);
    CHBString statement(sqlDeleteFiles);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgDeleting, statement.c_str());
    m_import->requestDeleteFiles(statement, 1);
}
