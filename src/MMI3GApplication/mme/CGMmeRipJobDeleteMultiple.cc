/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 _ZN13CGMmeJobEventC1E9EJobEventRK8CHBJobId10EJobResulty=0x083e97f4 _ZN13CGMmeJobEventD1Ev=0x083e9854 _ZN6CHBJobC2Ev=0x08c78038 _ZN7CMmeApiC1ERK9CHBStringS2_ijj=0x08f95a20 _ZTV25CGMmeRipJobDeleteMultiple=0x094ff510 _ZN25CGMmeRipJobDeleteMultipleC1EP10CMmeConfigP13CReMoveHelperP17CGMmeRipDmsAccessji=0x083e8cc4 */
#include "CGMmeRipDeleteJob.h"

extern const CHBTraceInfo traceDeleteMultiple __asm__("d_09cdaae0");
extern const char sJobName[] __asm__("s_094ff564");
extern const char sTrue[] __asm__("s_094ff578");
extern const char sFalse[] __asm__("s_094ff580");
extern const char sExecute[] __asm__("s_094ff588");
extern const char sConnectFailed[] __asm__("s_094ff5d4");
extern const char sClockFailed[] __asm__("s_094ff610");
extern const char sStartTime[] __asm__("s_094ff640");
extern const char sDeleteFile[] __asm__("s_094ff694");
extern const char sSyncFileFailed[] __asm__("s_094ff6e4");
extern const char sTimeDifference[] __asm__("s_094ff74c");
extern const char sCancelled[] __asm__("s_094ff798");

CGMmeRipJobDeleteMultiple::CGMmeRipJobDeleteMultiple(CMmeConfig *const config, CReMoveHelper *helper,
                                                     CGMmeRipDmsAccess *dmsAccess, const unsigned viewSize,
                                                     int skipSync)
    : m_api(CHBString(config->m_mmeDevice.c_str()), CHBString(sJobName), config->mmePriority(), 0, 0),
      m_helper(helper), m_dmsAccess(dmsAccess), m_config(config), m_viewSize(viewSize), m_index(0),
      m_skipSync(skipSync)
{
}

int CGMmeRipJobDeleteMultiple::execute()
{
    CHBTrace trace(&traceDeleteMultiple);
    trace.info(sExecute, m_index, m_viewSize, isCancelled() ? sTrue : sFalse);
    int done = 0;
    EJobResult result = JOB_RESULT_OK_CONTINUE;
    if (!m_api.isConnected() && m_api.open(0)) {
        trace.error(sConnectFailed);
        done = 1;
        result = JOB_RESULT_ERROR_COMPLETE;
    }
    if (!isCancelled() && m_api.isConnected()) {
        CHBString root;
        int loops = 50;
        unsigned long long start = 0;
        if (!hbClockTime(&start))
            trace.error(sClockFailed);
        trace.info(sStartTime, 2000000000ull, loops, start);
        while (hasMore(loops) && hbElapsed(start) < 2000000000ull) {
            unsigned long long mediaId;
            unsigned long long fileId;
            CHBString mountPath;
            CHBString basePath;
            CHBString fileName;
            if (m_dmsAccess->getPathAndNameFromView(m_index, mediaId, fileId, mountPath, basePath, fileName)) {
                CHBString path = mountPath + basePath + fileName;
                CHBString name;
                EJobEvent type = JOB_EVENT_DELETE_FILE_DELETED;
                int error = m_helper->removeFile(path);
                trace.info(sDeleteFile, path.c_str(), error, m_index);
                if (error) {
                    result = JOB_RESULT_ERROR_CONTINUE;
                    type = JOB_EVENT_DELETE_FILE_FAILED;
                } else if (!m_skipSync) {
                    int syncId;
                    int apiResult = m_api.syncFile(mediaId, root, 0, syncId);
                    if (apiResult || syncId) {
                        result = JOB_RESULT_ERROR_CONTINUE;
                        type = JOB_EVENT_DELETE_FILE_FAILED;
                        trace.warning(sSyncFileFailed, mediaId, path.c_str(), apiResultName(apiResult), syncId);
                        if (apiResult == 2) {
                            CGMmeJobEvent event(JOB_EVENT_MME_DEAD, m_id, JOB_RESULT_ERROR_UNRECOVERABLE, mediaId);
                            event.send();
                        }
                    }
                }
                if (m_config->m_reportDeletedFiles) {
                    CGMmeJobEvent event(type, m_id, result, mediaId);
                    event.send();
                }
            }
            m_index++;
            loops--;
        }
        trace.info(sTimeDifference, start, hbElapsed(start), loops);
    }
    if (isCancelled() && m_index < m_viewSize) {
        trace.info(sCancelled);
        result = JOB_RESULT_ABORTED;
        done = 1;
    } else if (m_index == m_viewSize) {
        if (result == JOB_RESULT_OK_CONTINUE)
            result = JOB_RESULT_OK_COMPLETE;
        else if (result == JOB_RESULT_ERROR_CONTINUE)
            result = JOB_RESULT_ERROR_COMPLETE;
        done = 1;
    }
    if (done) {
        CGMmeJobEvent event(JOB_EVENT_DELETE_MULTIPLE_FILES, m_id, result, 0);
        event.send();
    }
    return done;
}
