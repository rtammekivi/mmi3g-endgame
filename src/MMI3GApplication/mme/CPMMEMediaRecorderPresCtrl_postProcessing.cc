/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SRecorderMessageC1Ev=0x0918eec0 _ZN16SRecorderMessageD1Ev=0x0918ef10 */
#include "CHBTraceMacros.h"
#include "CPMMEMediaRecorderPresCtrl.h"

extern const CHBTraceInfo tracePostProcessing __asm__("d_09cf7d08");
extern const char msgImport[] __asm__("s_095e94cc");
extern const char msgImportStep[] __asm__("s_095e94ec");
extern const char msgSyncMediaStep[] __asm__("s_095e9524");
extern const char msgImportInvalidStep[] __asm__("s_095e9560");
extern const char msgDelete[] __asm__("s_095e9594");
extern const char msgDeleteInvalidStep[] __asm__("s_095e95b0");
extern const char msgDeleteIdle[] __asm__("s_095e95e4");
extern const char msgUpdate[] __asm__("s_095e9620");

void CPMMEMediaRecorderPresCtrl::doPostProcessing(int step, const int &job)
{
    CHBTrace trace(&tracePostProcessing);
    switch (job) {
    case JOB_IMPORT:
        trace.info(msgImport);
        switch (step) {
        case POSTPROCESSING_IMPORT:
            trace.info(msgImportStep);
            showProgress(80, 0);
            m_requests.setSyncing();
            m_service->requestSync(this, JOB_IMPORT);
            break;
        case POSTPROCESSING_SYNCMEDIA:
            trace.info(msgSyncMediaStep);
            m_requests.clearSyncing();
            showProgress(90, 0);
            showProgress(100, 1);
            if (m_progress.state == IMPORT_STATE_DONE) {
                m_progress.state = IMPORT_STATE_NONE;
                updateProgress(m_progress);
            }
            break;
        default:
            m_requests.clearSyncing();
            trace.warning(msgImportInvalidStep);
            break;
        }
        break;
    case JOB_DELETE:
        trace.info(msgDelete);
        if (m_deleteState != 0) {
            switch (step) {
            case POSTPROCESSING_DELETE:
                updateDeleteProgress(80);
                clearDeleteSelection();
                m_requests.setSyncing();
                m_service->requestSync(this, JOB_DELETE);
                break;
            case POSTPROCESSING_SYNCMEDIA: {
                m_requests.clearSyncing();
                updateDeleteProgress(90);
                updateDeleteProgress(100);
                SRecorderMessage message;
                message.reason = 0;
                sendMessage(message);
                break;
            }
            default:
                m_requests.clearSyncing();
                trace.warning(msgDeleteInvalidStep);
                break;
            }
        } else {
            trace.info(msgDeleteIdle);
        }
        break;
    case JOB_UPDATE:
        trace.info(msgUpdate);
        break;
    }
}
