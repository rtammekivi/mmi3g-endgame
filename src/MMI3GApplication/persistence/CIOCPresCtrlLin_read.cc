/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11SIOCRequestC1Ev=0x09078d98 _ZN11SIOCRequestD1Ev=0x09078d6c _ZN12CDiagBusDataC1Ev=0x0807dd08 _ZN12CDiagBusDataD1Ev=0x0807d524 */
#include "CIOCPresCtrlDevices.h"

extern const CHBTraceInfo traceReadBuffer __asm__("d_09d03de4");
extern const char textBufferTimer[] __asm__("s_096c9c1c");
extern const char textBufferBusy[] __asm__("s_096c9c38");
extern const char *const logPrefix __asm__("d_09a50338");
extern const char *const logName __asm__("d_09a50334");

void CIOCPresCtrlLinDevices::processReadBufferLin(const long long &key, int queued)
{
    CHBTrace trace(&traceReadBuffer);
    int id = (unsigned short)key;
    if ((!isBusy() || queued) && isConnected()) {
        m_key = key;
        m_operation = READ_BUFFER;
        m_busy = 1;
        CDiagBusData data;
        switch (id) {
        case 16:
        case 17:
        case 18: {
            char command[3];
            command[0] = 0;
            command[1] = 0x73;
            command[2] = 1;
            data.stream().write(command, 3);
            m_received = 1;
            m_expected = 2;
            break;
        }
        default:
            m_received = 3;
            break;
        case 7:
        case 8:
        case 9:
            m_received = 1;
            break;
        }
        trace.info(textBufferTimer, logPrefix, logName);
        startTimer(RESPONSE_TIMER, 10000);
        m_device->access()->setId(id);
        m_device->access()->setData(data);
        m_device->access()->send(1);
    } else {
        trace.info(textBufferBusy, logPrefix, logName);
        SIOCRequest request;
        request.m_key = key;
        request.m_id = id;
        request.m_data.resize(0, 0);
        request.m_type = READ_REQUEST;
        enqueue(request);
    }
}
