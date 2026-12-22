/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceReadString __asm__("d_09d03df0");
extern const char textStringTimer[] __asm__("s_096c9cb4");
extern const char textStringBusy[] __asm__("s_096c9cd0");
extern const char *logPrefix __asm__("d_09a50338");
extern const char *logName __asm__("d_09a50334");

void CIOCPresCtrlLinDevices::processReadStringLin(const long long &key, int queued)
{
    CHBTrace trace(&traceReadString);
    int id = (unsigned short)key;
    if ((!isBusy() || queued) && isConnected()) {
        m_key = key;
        m_operation = READ_STRING;
        m_busy = 1;
        trace.info(textStringTimer, logPrefix, logName);
        startTimer(RESPONSE_TIMER, 10000);
        CDiagBusData data;
        m_device->access()->setId(id);
        m_device->access()->setData(data);
        m_device->access()->send(1);
    } else {
        trace.info(textStringBusy, logPrefix, logName);
        SIOCRequest request;
        request.m_key = key;
        request.m_id = id;
        request.m_data.resize(0, 0);
        request.m_type = READ_REQUEST;
        enqueue(request);
    }
}
