/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 memcpy=0x08049910 memset=0x0804b7cc _ZN16CGMmeEventThreadC2ERK9CHBStringS2_ii=0x08f95000 _ZN21CGMmeGlobalPollWorkerC1EP12CGMmeDevCtrlRK9CHBString=0x083e3d24 _ZTV21CGMmeGlobalPollWorker=0x094fddfc _ZN21CMediaCopyStatusEventC1ERK16CMediaCopyStatus=0x083e30a8 _ZN21CMediaCopyStatusEventD1Ev=0x083e30ec */
#include "CHBTrace.h"
#include "CGMmeDevCtrl.h"
#include "CGMmeGlobalEventWorker.h"

extern const CHBTraceInfo tracePolling __asm__("d_09cda798");
extern const char sGlobalPoll[] __asm__("s_094fde6c");
extern const char sTimeStatus[] __asm__("s_094fde78");
extern const char sByteStatus[] __asm__("s_094fded4");
extern const char sUnknownUnits[] __asm__("s_094fdf28");
extern const char sGetStatusFailed[] __asm__("s_094fdf78");

extern "C" void *memset(void *destination, int value, unsigned size);

CGMmeGlobalPollWorker::CGMmeGlobalPollWorker(CGMmeDevCtrl *devCtrl, const CHBString &path)
    : CGMmeEventThread(path, sGlobalPoll, devCtrl->config()->mmePriority(), 1)
{
    memset(&m_lastStatus, 0, sizeof(m_lastStatus));
}

int CGMmeGlobalPollWorker::processPolling()
{
    CHBTrace trace(&tracePolling);
    CMediaCopyStatus status;
    int result = m_api.getMediaCopyStatus(&status);
    if (!result) {
        if (status != m_lastStatus) {
            switch (status.m_units) {
            case 1:
                trace.info(sTimeStatus, status.m_queueId, status.m_sourceFileId, status.m_destinationFileId,
                           status.m_position, status.m_length);
                break;
            case 2:
                trace.info(sByteStatus, status.m_queueId, status.m_sourceFileId, status.m_destinationFileId,
                           status.m_position, status.m_length);
                break;
            default:
                trace.info(sUnknownUnits, status.m_queueId, status.m_sourceFileId, status.m_destinationFileId);
                break;
            }
            CMediaCopyStatusEvent event(status);
            event.post();
        }
    } else {
        trace.error(sGetStatusFailed, m_name.c_str(), apiResultName(result));
    }
    m_lastStatus = status;
    return result;
}
