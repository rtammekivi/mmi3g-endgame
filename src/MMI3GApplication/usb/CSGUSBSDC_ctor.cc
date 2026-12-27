/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBObjectC2Ev=0x08075388 _ZN13CSGUSBSDCStubC2Ev=0x089c2304 _ZN18CUsbDeviceListenerC2Ev=0x089c06d8 _ZN17CUsbPowerListenerC2Ev=0x089c06fc _ZN12CHBJobThreadC1EPKci=0x08c77d14 _ZTV9CSGUSBSDC=0x0971b940 _ZN9CSGUSBSDCC1Ev=0x089c07f8 */
#include "CSGUSBSDC.h"

extern const CHBTraceInfo usbSdcTrace __asm__("d_09d08c04");
extern const CHBJobId noJob __asm__("d_09d0ad54");
extern const char unplugJobs[] __asm__("s_0971bfb0");
extern const char switchPowerJobs[] __asm__("s_0971bfc0");
extern const char powerStateJobs[] __asm__("s_0971bfd0");
extern const char workerName[] __asm__("s_0971bfe4");
extern const char powerMonitorName[] __asm__("s_0971bff4");
unsigned short startUsbWorker(const char *name) __asm__("FUN_089c07b8");
unsigned short startPowerMonitor(const char *name) __asm__("FUN_089c07d8");

CSGUSBSDC::CSGUSBSDC()
    : m_worker(0x7fff), m_powerMonitor(0x7fff), m_unplugJobs(unplugJobs, 0), m_unplugJob(noJob), m_switchPowerJobs(switchPowerJobs, 0), m_switchPowerJob(noJob),
      m_powerStateJobs(powerStateJobs, 0), m_powerStateJob(noJob), m_deviceId(0), m_connected(0), m_launcherConnected(0), m_powerConnected(0)
{
    CHBTrace trace(&usbSdcTrace);
    setUnavailable(0xc0000000);
    setUnavailable(0xc0000001);
    setUnavailable(0xc0000003);
    startDevices(self());
    startPower(self());
    m_worker = startUsbWorker(workerName);
    m_powerMonitor = startPowerMonitor(powerMonitorName);
}
