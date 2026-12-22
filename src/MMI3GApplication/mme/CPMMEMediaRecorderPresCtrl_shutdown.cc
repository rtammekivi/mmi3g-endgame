/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo traceClearImportQueue __asm__("d_09cf7d38");
extern const char msgShuttingDown[] __asm__("s_095e93ec");
extern const char msgShuttingDownNow[] __asm__("s_095e9400");
extern const char msgPrehandleImport[] __asm__("s_095e9414");
extern const char msgPrehandleDelete[] __asm__("s_095e9438");
extern const char msgClearQueue[] __asm__("s_095e945c");

enum { SYNC_REASON_SHUTDOWN = 7 };

void CPMMEMediaRecorderPresCtrl::clearImportQueue(int isShuttingDown)
{
    CHBTrace trace(&traceClearImportQueue);
    trace.info(msgShuttingDown, isShuttingDown);
    if (isShuttingDown) {
        trace.info(msgShuttingDownNow);
    } else if (m_requests.isUserAbort()) {
        if (m_requests.isImporting()) {
            trace.info(msgPrehandleImport);
            m_syncMachine.cancel(SYNC_REASON_SHUTDOWN);
            m_requests.abortImport();
            m_progress.totalTracks = 0;
            m_importFolder = 0;
        }
        if (m_requests.isDeleting()) {
            trace.info(msgPrehandleDelete);
            m_requests.abortDelete();
        }
        trace.info(msgClearQueue);
        m_import->requestClearRipCmdQueue();
    }
}
