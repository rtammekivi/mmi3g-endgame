/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringaSERKS_=0x080641d0 _ZNK9CHBStringeqERKS_=0x0806d7e8 strerror=0x080491bc _ZN18CMediaLauncherInfoC1ERKS_=0x089c3cf8 _ZN18CMediaLauncherInfoD1Ev=0x089c3cb8 _ZN13CUsbSdcDeviceC1Ev=0x089c19b4 _ZN13CUsbSdcDeviceD1Ev=0x089c1a38 _ZN16CUsbSdcDetectionC1Ev=0x089c18d0 _ZN16CUsbSdcDetectionD1Ev=0x089c18e6 */
#include "CSGUSBSDC.h"

extern "C" char *strerror(int error);
const char *getDeviceTypeName(const int &deviceType) __asm__("FUN_089c1ed8");
const char *getSubTypeName(const int &subType) __asm__("FUN_089c1f28");
const char *getErrorCodeName(const int &errorCode) __asm__("FUN_089c1fa4");

extern const CHBTraceInfo processMediaLauncherTrace __asm__("d_09d08bf8");
extern const char s_noDevice[] __asm__("d_0971c0fc");
extern const char s_yes[] __asm__("d_0971bf80");
extern const char s_no[] __asm__("d_0971bf84");
extern const char s_notConnected[] __asm__("s_0971c020");
extern const char s_connected[] __asm__("s_0971c05c");
extern const char s_problems[] __asm__("s_0971c084");
extern const char s_unplugged[] __asm__("s_0971c0c0");
extern const char s_unplugFailed[] __asm__("s_0971c100");
extern const char s_cancelled[] __asm__("s_0971c140");
extern const char s_detectionFinished[] __asm__("s_0971c174");
extern const char s_notStarted[] __asm__("s_0971c1d4");
extern const char s_noEntry[] __asm__("s_0971c214");
extern const char s_added[] __asm__("s_0971c27c");
extern const char s_removed[] __asm__("s_0971c284");
extern const char s_changed[] __asm__("s_0971c28c");
extern const char s_addDevice[] __asm__("s_0971c348");
extern const char s_found[] __asm__("s_0971c36c");
extern const char s_removeDevice[] __asm__("s_0971c388");
extern const char s_notFound[] __asm__("s_0971c3b0");
extern const char s_updated[] __asm__("s_0971c3e4");
extern const char s_additional[] __asm__("s_0971c438");
extern const char s_finished[] __asm__("s_0971c490");
extern const char s_furtherAdd[] __asm__("s_0971c4e4");

void CSGUSBSDC::processMediaLauncher(const CMediaLauncherMessage &message)
{
    CHBTrace trace(&processMediaLauncherTrace);
    const CMediaLauncherInfoList &infos = message.m_event.infos();
    int devicesChanged = 0;
    int detectionsChanged = 0;
    int count = infos.count();
    for (int i = 0; i < count; i++) {
        const CMediaLauncherInfo &source = infos.at(i);
        switch (source.m_status) {
        case 2:
            trace.warning(s_notConnected);
            m_launcherConnected = 0;
            m_connected = 0;
            responseConnected(0);
            break;
        case 3:
            trace.info(s_connected);
            m_launcherConnected = 1;
            m_connected = m_launcherConnected && m_powerConnected;
            responseConnected(m_connected);
            break;
        case 1:
            trace.warning(s_problems);
            m_launcherConnected = 0;
            m_connected = 0;
            responseConnected(0);
            break;
        case 4:
            if (trace.isEnabled(64))
                trace.debug(s_unplugged, m_deviceName.c_str());
            responseUnplug(1);
            m_deviceName = CHBString(s_noDevice);
            break;
        case 5:
            if (trace.isEnabled(64))
                trace.debug(s_unplugFailed, m_deviceName.c_str(), source.m_error, strerror(source.m_error));
            responseUnplug(0);
            m_deviceName = CHBString(s_noDevice);
            break;
        case 6: {
            trace.info(s_cancelled);
            CMediaLauncherInfo info(source);
            CUsbSdcDetectionList &running = detections();
            info.m_deviceType = 1;
            bool exists = false;
            int j;
            for (j = 0; j < running.count(); j++) {
                if (info.m_deviceType == running.at(j).m_deviceType) {
                    exists = true;
                    break;
                }
            }
            if (exists) {
                if (running.at(j).m_running) {
                    running.at(j).m_running--;
                    sendAttribute(0xc0000000);
                    if (trace.isEnabled(64))
                        trace.debug(s_detectionFinished, running.at(j).m_running, getDeviceTypeName(running.at(j).m_deviceType));
                } else {
                    trace.info(s_notStarted);
                }
            } else {
                if (trace.isEnabled(64))
                    trace.debug(s_noEntry, getDeviceTypeName(info.m_deviceType));
            }
            break;
        }
        default: {
            CMediaLauncherInfo info(source);
            if (info.m_event != 0) {
                int j;
                traceInfo(info);
                if (info.isAdded() || info.m_event == 2 || info.m_event == 4) {
                    int added = info.isAdded();
                    if (trace.isEnabled(64))
                        trace.debug(s_changed, added ? s_added : s_removed, getDeviceTypeName(info.m_deviceType), getSubTypeName(info.m_subType), info.m_mountPath.c_str(), getErrorCodeName(info.m_errorCode), strerror(info.m_error), info.m_slot, info.m_upstreamPort, info.m_upstreamDevice, info.m_writeProtected ? s_yes : s_no);
                    updateDevice(added, info.m_deviceType, info.m_subType, info.m_mountPath, info.m_errorCode, info.m_error, info.m_slot, info.m_upstreamPort, info.m_upstreamDevice, info.m_writeProtected);
                }
                if (info.isAdded()) {
                    trace.info(s_addDevice);
                    CUsbSdcDevice device;
                    info.copyTo(device);
                    m_devices.add(device);
                    devicesChanged = 1;
                } else if (info.isRemoved()) {
                    trace.info(s_removeDevice);
                    bool found = false;
                    CUsbSdcKnownDeviceList &devices = m_devices;
                    int deviceCount = devices.count();
                    for (j = 0; j < deviceCount; j++) {
                        CUsbSdcDevice &device = devices.at(j);
                        if (device.m_mountPath == info.m_mountPath && device.m_deviceType == info.m_deviceType && device.m_subType == info.m_subType && device.m_errorCode == info.m_errorCode && device.m_error == info.m_error && device.m_slot == info.m_slot) {
                            if (device.m_subType == 4) {
                                if (device.m_port == info.m_port && device.m_device == info.m_device)
                                    found = true;
                            } else {
                                found = true;
                            }
                            if (found) {
                                trace.info(s_found);
                                devices.remove(j, j);
                                devicesChanged = 1;
                                break;
                            }
                        }
                    }
                    if (!found)
                        trace.warning(s_notFound);
                }
                if (info.m_deviceType != 2) {
                    CUsbSdcDetectionList &running = detections();
                    info.m_deviceType = 1;
                    bool exists = false;
                    for (j = 0; j < running.count(); j++) {
                        if (info.m_deviceType == running.at(j).m_deviceType) {
                            exists = true;
                            break;
                        }
                    }
                    if (info.m_event == 5) {
                        if (exists) {
                            running.at(j).m_running++;
                            if (trace.isEnabled(64))
                                trace.debug(s_updated, running.at(j).m_running, getDeviceTypeName(running.at(j).m_deviceType));
                        } else {
                            CUsbSdcDetection detection;
                            detection.m_running++;
                            detection.m_deviceType = info.m_deviceType;
                            running.add(detection);
                            if (trace.isEnabled(64))
                                trace.debug(s_additional, detection.m_running, getDeviceTypeName(detection.m_deviceType));
                        }
                        detectionsChanged = 1;
                    } else if (info.isAdded()) {
                        if (exists) {
                            if (running.at(j).m_running) {
                                running.at(j).m_running--;
                                detectionsChanged = 1;
                                if (trace.isEnabled(64))
                                    trace.debug(s_finished, running.at(j).m_running, getDeviceTypeName(running.at(j).m_deviceType));
                            } else {
                                trace.info(s_furtherAdd);
                            }
                        } else {
                            if (trace.isEnabled(64))
                                trace.debug(s_noEntry, getDeviceTypeName(info.m_deviceType));
                        }
                    }
                }
            }
            break;
        }
        }
    }
    if (devicesChanged)
        sendAttribute(0xc0000002);
    if (detectionsChanged)
        sendAttribute(0xc0000000);
}
