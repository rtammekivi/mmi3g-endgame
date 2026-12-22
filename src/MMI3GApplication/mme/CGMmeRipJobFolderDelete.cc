/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN13CGMmeJobEventC1E9EJobEventRK8CHBJobId10EJobResulty=0x083e97f4 _ZN13CGMmeJobEventD1Ev=0x083e9854 */
#include "CGMmeRipDeleteJob.h"

extern const CHBTraceInfo traceFolderDelete __asm__("d_09cdaaec");
extern const char sTrue[] __asm__("s_094ff868");
extern const char sFalse[] __asm__("s_094ff870");
extern const char sExecute[] __asm__("s_094ff878");
extern const char sUnknownState[] __asm__("s_094ff8b4");
extern const char sCancelled[] __asm__("s_094ff8e8");
extern const char sJobResult[] __asm__("s_094ff938");

static inline int isFinished(int result)
{
    return result == DELETE_FOLDER_OK || result == DELETE_FOLDER_FAILED;
}

static inline int isRefused(int result)
{
    int notEmpty = result == DELETE_FOLDER_NOT_EMPTY;
    int missing = result == DELETE_FOLDER_DOES_NOT_EXIST;
    return notEmpty | missing;
}

int CGMmeRipJobFolderDelete::execute()
{
    CHBTrace trace(&traceFolderDelete);
    trace.info(sExecute, stateName(m_state), isCancelled() ? sTrue : sFalse);
    EJobResult result = JOB_RESULT_OK_COMPLETE;
    int done = 0;
    int deleteResult = DELETE_FOLDER_FAILED;
    if (!isCancelled()) {
        switch (m_state) {
        case STATE_START:
            deleteResult = m_helper->deleteFolder(m_path, m_deleteMode);
            if (deleteResult == DELETE_FOLDER_CONTINUE)
                m_state = STATE_CONTINUE;
            else if (deleteResult == DELETE_FOLDER_NOT_EMPTY)
                result = JOB_RESULT_ERROR_FOLDER_NOT_EMPTY;
            else if (deleteResult == DELETE_FOLDER_FAILED)
                result = JOB_RESULT_ERROR_UNRECOVERABLE;
            else if (deleteResult == DELETE_FOLDER_DOES_NOT_EXIST)
                result = JOB_RESULT_ERROR_FOLDER_DOES_NOT_EXIST;
            break;
        case STATE_CONTINUE:
            deleteResult = m_helper->deleteFolderContinue(2000000000ull, 50);
            if (deleteResult == DELETE_FOLDER_FAILED) {
                result = JOB_RESULT_ERROR_UNRECOVERABLE;
                deleteResult = m_helper->deleteFolderAbort();
                done = 1;
            }
            break;
        default:
            trace.error(sUnknownState, m_state);
            result = JOB_RESULT_ERROR_COMPLETE;
            done = 1;
            break;
        }
        if (isFinished(deleteResult) || isRefused(deleteResult))
            done = 1;
    }
    if (isCancelled() && !done) {
        trace.info(sCancelled);
        result = JOB_RESULT_ABORTED;
        m_helper->deleteFolderAbort();
        done = 1;
    }
    if (done) {
        trace.info(sJobResult, result);
        CGMmeJobEvent event(JOB_EVENT_DELETE_FOLDER, m_id, result, 0);
        event.send();
    }
    return done;
}
