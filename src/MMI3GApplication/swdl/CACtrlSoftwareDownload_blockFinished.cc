/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN15CSwdlCodeVectorC1Eii=0x0865ae90 _ZN15CSwdlCodeVectorD1Ev=0x0865ae40 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CACtrlSoftwareDownload.h"
#include "CASWDLSummaryContainer.h"

extern const CHBTraceInfo traceSetInfo __asm__("d_09ce37ec");
extern const CHBTraceInfo traceDescriptionSet __asm__("d_09ce399c");
extern const CHBTraceInfo traceDescriptionGet __asm__("d_09ce39a8");
extern const CHBTraceInfo traceBlockFinished __asm__("d_09ce396c");
extern const char sInternalUnitTest[] __asm__("s_095b4c2c");
extern const char sBlockResult[] __asm__("s_095b4c40");
extern const char sPrefix[] __asm__("s_095b3c34");
extern const char sBlockExResult[] __asm__("s_095b4c58");

static inline int inverted(int value)
{
    return value ^ 1;
}

void CACtrlSoftwareDownload::processGetBlockFinished(int handle)
{
    CHBTrace trace(&traceBlockFinished);
    unsigned id = currentDevices()->idOfHandle(handle);
    CSwdlDevice *device = currentDescription(id);
    if (m_states.stateOf(id) != 5 || currentDevices()->transferState(id) != 3 || m_ids->mmiId() == id || !device)
        return;
    int size = currentDevices()->clientSize(id);
    m_timers->stopFileProcessing(id);
    currentDevices()->setTransferState(id, 2);
    int position = 0;
    int positionEx = 0;
    currentDevices()->getProgress(id, position, positionEx);
    int instance = currentDevices()->handleOf(id);
    if (m_ids->mmiAddress() == (int)(id & 0xffff) && inverted(currentDevices()->containsName(CSwdlString(sInternalUnitTest)))) {
        CSwdlCodeVector data(4, 1);
        char *cache = currentDevices()->cache(id);
        int offset = position != -1 ? position : positionEx;
        offset &= 0x7ffff;
        int address = (int)cache + offset;
        data.append((unsigned char)address);
        data.append((unsigned char)((address & 0xff00) >> 8));
        data.append((unsigned char)((address & 0xff0000) >> 16));
        data.append((unsigned char)((address & 0xff000000) >> 24));
        int length = currentDevices()->cachedSize(id) - offset;
        data.append((unsigned char)length);
        data.append((unsigned char)((length & 0xff00) >> 8));
        data.append((unsigned char)((length & 0xff0000) >> 16));
        data.append((unsigned char)((length & 0xff000000) >> 24));
        if (positionEx == -1) {
            trace.info(sBlockResult, sPrefix);
            m_stub->setGetBlockResult(id, size, data, device->isFlagSet());
        } else {
            trace.info(sBlockExResult, sPrefix, instance, positionEx);
            m_stub->setGetBlockExResult(id, instance, positionEx, data, device->isFlagSet());
        }
    } else {
        CSwdlCodeVector data(size, 1);
        const char *buffer = currentDevices()->uploadBuffer(id);
        for (unsigned i = 0; i < (unsigned)size; i++)
            data.append((unsigned char)*buffer++);
        if (positionEx == -1) {
            trace.info(sBlockResult, sPrefix);
            m_stub->setGetBlockResult(id, size, data, device->isFlagSet());
        } else {
            trace.info(sBlockExResult, sPrefix, instance, positionEx);
            m_stub->setGetBlockExResult(id, instance, positionEx, data, device->isFlagSet());
        }
    }
}
