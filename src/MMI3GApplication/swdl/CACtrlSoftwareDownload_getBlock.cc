/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN15CSwdlCodeVectorC1Eii=0x0865ae90 _ZN15CSwdlCodeVectorD1Ev=0x0865ae40 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"

extern const CHBTraceInfo traceDescription __asm__("d_09ce38d0");
extern const CHBTraceInfo traceGetBlock __asm__("d_09ce3978");
extern const CSwdlString mmiName __asm__("d_09ce4e1c");
extern const char sNotAllowedForDevice[] __asm__("s_095b4d58");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sThereIsNoOpenFileOrCurrently[] __asm__("s_095b4e90");
extern const char sWrongFileHandle[] __asm__("s_095b4ed0");
extern const char sOutOfRange[] __asm__("s_095b4ef0");
extern const char sBlocksize0[] __asm__("s_095b4f0c");
extern const char sGetBlockResultSet0Size[] __asm__("s_095b4f20");
extern const char sGetBlockExResultSet0Size[] __asm__("s_095b4c58");
extern const char sFilesizePosBlk[] __asm__("s_095b4f3c");
extern const char sErrorFunctionReturnedFalse[] __asm__("s_095b4f64");
extern const char sText[] __asm__("s_095b3c40");
extern const char sProcessGetBlockStartResultCommon[] __asm__("s_095b4f8c");

void CACtrlSoftwareDownload::processGetBlockStartResultCommon(int handle, int position, unsigned id)
{
    CHBTrace trace(&traceGetBlock);
    CSwdlDevice *device = currentDescription(id);
    if (!currentDevices()->isKeepAliveRunning(id) || m_states.stateOf(id) != 5 || !device) {
        trace.info(sNotAllowedForDevice, sPrefix, id);
        m_states.setAborted(id);
        sendGetBlockError(id, 1);
        return;
    }
    if (currentDevices()->transferState(id) != 2) {
        trace.info(sThereIsNoOpenFileOrCurrently, sPrefix);
        sendGetBlockError(id, 37);
        return;
    }
    int openHandle = currentDevices()->idOfInstance(id);
    int instance = currentDevices()->handleOf(id);
    if (handle != instance) {
        trace.info(sWrongFileHandle, sPrefix, handle, openHandle % 256);
        sendGetBlockError(id, 38);
        return;
    }
    int size = currentDevices()->fileSize(id);
    if (position > size) {
        trace.info(sOutOfRange, sPrefix, position, size);
        sendGetBlockError(id, 39);
        return;
    }
    int blockSize = size - position;
    int maximum = m_blockSizes.valueAt(m_blockSizes.find(id));
    if (blockSize > maximum)
        blockSize = maximum;
    if (blockSize == 0) {
        trace.info(sBlocksize0, sPrefix);
        CSwdlCodeVector data(0, 4);
        int current;
        int currentEx;
        current = currentEx = 0;
        currentDevices()->getProgress(id, current, currentEx);
        if (currentEx == -1) {
            trace.info(sGetBlockResultSet0Size, sPrefix);
            m_stub->setGetBlockResult(id, 0, data, device->isFlagSet());
        } else {
            trace.info(sGetBlockExResultSet0Size, sPrefix, instance, currentEx);
            m_stub->setGetBlockExResult(id, instance, currentEx, data, device->isFlagSet());
        }
        return;
    }
    currentDevices()->setBlockSize(id, blockSize);
    trace.info(sFilesizePosBlk, size, instance, openHandle, position, blockSize);
    m_processingCount = 0;
    if (!m_container->readBlock(id, openHandle, currentDevices()->uploadBuffer(id), currentDevices()->maxBlockSize(), position,
                                blockSize)) {
        trace.info(sErrorFunctionReturnedFalse, sPrefix);
        sendGetBlockError(id, 35);
        return;
    }
    m_timers->startGetBlock(id);
    currentDevices()->setTransferState(id, 3);
    trace.info(sText, sPrefix, sProcessGetBlockStartResultCommon);
}
