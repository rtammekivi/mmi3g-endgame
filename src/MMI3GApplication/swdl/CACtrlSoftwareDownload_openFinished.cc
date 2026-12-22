/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceOpenFinished __asm__("d_09ce3ab0");
extern const char sBRetryAfterCDErrorWhileReadingIsTrue[] __asm__("s_095b4150");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sSendOpenResultOpenFileTo[] __asm__("s_095b417c");
extern const char sSendOpenResultOpenSystemFileTo[] __asm__("s_095b41a8");
extern const char sRetryForGetBlock[] __asm__("s_095b41dc");

void CACtrlSoftwareDownload::processOpenFinished(int handle)
{
    CHBTrace trace(&traceOpenFinished);
    unsigned id = currentDevices()->idOfHandle(handle);
    if (m_states.stateOf(id) != 5 || currentDevices()->transferState(id) != 1 || m_ids->mmiId() == id)
        return;
    int size = 0;
    if (m_container->fileSize(id, handle, size) && size > 0) {
        currentDevices()->setFileSize(id, size);
        int isRetried = currentDevices()->isReadRetried(id);
        if (!isRetried)
            m_timers->stopFileProcessing(id);
        else
            trace.info(sBRetryAfterCDErrorWhileReadingIsTrue, sPrefix);
        currentDevices()->setTransferState(id, 2);
        if (!isRetried) {
            currentDevices()->setInstance(handle % 256, id);
            if (!currentDevices()->openMode(id)) {
                trace.info(sSendOpenResultOpenFileTo, sPrefix, id, handle % 256, size);
                m_stub->setOpenFileResult(id, handle % 256, size);
            } else {
                trace.info(sSendOpenResultOpenSystemFileTo, sPrefix, id, handle % 256, size);
                m_stub->setOpenSystemFileResult(id, handle % 256, size);
            }
        } else {
            m_processingCount = 0;
            int position = 0;
            int positionEx = 0;
            currentDevices()->getProgress(id, position, positionEx);
            if (positionEx != -1)
                position = positionEx;
            int blockSize = currentDevices()->blockSize(id);
            trace.info(sRetryForGetBlock, sPrefix);
            CASWDownloadCtrlDataContainer *container = m_container;
            if (!container->readBlock(id, handle, currentDevices()->uploadBuffer(id), currentDevices()->maxBlockSize(), position,
                                      blockSize)) {
                sendGetBlockError(id, 35);
                return;
            }
            currentDevices()->setTransferState(id, 3);
            currentDevices()->setReadRetried(id, 0);
        }
        currentDevices()->setEvent(id, 8, 1);
    } else {
        processOpenError(handle);
    }
}
