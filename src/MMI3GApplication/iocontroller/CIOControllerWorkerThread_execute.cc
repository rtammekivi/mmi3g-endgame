/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataC1ERKS_=0x084442e8 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CIOControllerPresCtrl.h"

extern const CHBTraceInfo traceExecute __asm__("d_09d0196c");
extern const char workerDevicePath[] __asm__("s_096a5f7c");
extern const char textCannotOpen[] __asm__("s_096a5f8c");
extern const char textReadResult[] __asm__("s_096a5fc0");
extern const char textByte[] __asm__("s_096a6018");

int CIOControllerWorkerThread::execute()
{
    CHBTrace trace(&traceExecute);
    if (!m_ipc.isOpen() && !m_ipc.open(workerDevicePath, 1))
        trace.error(textCannotOpen, workerDevicePath);
    while (m_ipc.isOpen()) {
        char buffer[8];
        int result = m_ipc.read(buffer, sizeof(buffer), -1);
        if (trace.isEnabled(64))
            trace.debug(textReadResult, result, sizeof(buffer), m_ipc.lastError());
        if (trace.isEnabled(8)) {
            for (int i = 0; i < result; i++)
                trace.info(textByte, i, (unsigned char)buffer[i]);
        }
        if (result > 0) {
            CIoctrlMessage message;
            message.m_domain = buffer[0];
            message.m_opType = buffer[2];
            message.m_id = buffer[3];
            for (int i = 0; i < result; i++)
                message.m_data.append(char(buffer[i]));
            publish(message);
        }
    }
    return 0;
}
