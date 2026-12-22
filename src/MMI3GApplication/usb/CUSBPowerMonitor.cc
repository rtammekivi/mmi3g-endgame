/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c open=0x0804cc5c devctl=0x0804acdc strerror=0x080491bc close=0x0804d12c memset=0x0804b7cc _ZN14CUSBPowerEventC1ERKi=0x089c33ee _ZN14CUSBPowerEventC1ERKiiii=0x089c340c _ZN14CUSBPowerEventC1ERKi14EUSBPowerState=0x089c344a _ZN14CUSBPowerEventC1ERKii=0x089c342c _ZN14CUSBPowerEventD1Ev=0x089c3468 _ZN19CUSBPowerEventC1ERKii=0x089c342c _ZN19CUSBPowerEventD1Ev=0x089c3468 */
#include "CUSBPowerMonitor.h"

extern "C" int open(const char *path, int flags, ...);
extern "C" int devctl(int fd, int command, void *data, unsigned size, int *info);
extern "C" int close(int fd);
extern "C" char *strerror(int error);
extern "C" void *memset(void *data, int value, unsigned size);

void traceDebugInfo(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

extern const CHBTraceInfo requestPowerStateTrace __asm__("d_09d08c18");
extern const CHBTraceInfo switchPowerTrace __asm__("d_09d08c28");
extern const char s_stateDevice[] __asm__("s_0971c9d0");
extern const char s_stateRequested[] __asm__("s_0971c9e8");
extern const char s_stateFailed[] __asm__("s_0971ca1c");
extern const char s_stateNoDevice[] __asm__("s_0971ca58");
extern const char s_waitDevice[] __asm__("s_0971cae8");
extern const char s_switchDevice[] __asm__("s_0971cb1c");
extern const char s_on[] __asm__("d_0971cb34");
extern const char s_off[] __asm__("d_0971cb38");
extern const char s_switched[] __asm__("s_0971cb3c");
extern const char s_switchFailed[] __asm__("s_0971cb68");
extern const char s_switchNoDevice[] __asm__("s_0971cba0");
extern int requestingPowerState __asm__("d_09a504b8");
extern int switchingPower __asm__("d_09a504bc");

int CUSBPowerMonitor::requestPowerState()
{
    int sent = 0;
    CHBTrace trace(&requestPowerStateTrace);
    if (!requestingPowerState) {
        requestingPowerState = 1;
        int device = open(s_stateDevice, 2);
        if (device != -1) {
            int state = 0;
            int error = devctl(device, 0x40040504, &state, sizeof(state), 0);
            if (error == 0) {
                sent = 1;
                trace.info(s_stateRequested);
                CUSBPowerEvent event(4, state == 1 ? USB_POWER_ON : USB_POWER_OFF);
                event.send();
            } else {
                if (trace.isEnabled(32))
                    traceDebugInfo(&trace, s_stateFailed, error, strerror(error));
                CUSBPowerEvent event(5, error);
                event.send();
            }
            close(device);
        } else {
            trace.warning(s_stateNoDevice);
        }
        requestingPowerState = 0;
    }
    return isStopped() || sent;
}

int CUSBPowerMonitor::waitForOvercurrent()
{
    int result;
    if (m_device != -1) {
        result = 0;
        CUSBOvercurrentStatus status;
        memset(&status, 0, sizeof(status));
        result = devctl(m_device, 0x400c0503, &status, sizeof(status), 0);
        if (result == 0) {
            CUSBPowerEvent event(8, status.m_overcurrent == 1, status.m_port, status.m_value);
            event.send();
        } else {
            CUSBPowerEvent event(9, result);
            event.send();
            close(m_device);
            m_device = -1;
            result = 1000;
        }
    } else {
        m_device = open(s_waitDevice, 2);
        if (m_device != -1) {
            result = 0;
            CUSBPowerEvent event(3);
            event.send();
        } else {
            result = 1000;
            CUSBPowerEvent event(2);
            event.send();
        }
    }
    return result;
}

int CUSBPowerMonitor::switchPower()
{
    int sent = 0;
    CHBTrace trace(&switchPowerTrace);
    if (!switchingPower) {
        switchingPower = 1;
        int device = open(s_switchDevice, 2);
        if (device != -1) {
            int error = devctl(device, m_powerOn ? 0x80040501 : 0x80040502, 0, 0, 0);
            if (error == 0) {
                trace.info(s_switched, m_powerOn ? s_on : s_off);
                sent = 1;
                CUSBPowerEvent event(6);
                event.send();
            } else {
                if (trace.isEnabled(32))
                    traceDebugInfo(&trace, s_switchFailed, error, strerror(error));
                CUSBPowerEvent event(7, error);
                event.send();
            }
            close(device);
        } else {
            trace.warning(s_switchNoDevice);
        }
        switchingPower = 0;
    }
    return isStopped() || sent;
}
