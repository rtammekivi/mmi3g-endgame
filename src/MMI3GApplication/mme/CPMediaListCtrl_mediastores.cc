/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CMediumListC1Ev=0x0876da4c _ZN11CMediumListD1Ev=0x0876e40c _ZN7SMediumC1Ev=0x0918c44c _ZN7SMediumD1Ev=0x0918c478 */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo traceMediastores __asm__("d_09cf7924");
extern const char sMediastoresFailed[] __asm__("s_095e6ff8");
extern const char sGotMediastores[] __asm__("s_095e7030");
extern const char sDeviceCount[] __asm__("s_095e7054");
extern const char sMediumInfo[] __asm__("s_095e7074");

inline int isFailed(const int &result) { return result != 0; }

void CPMediaListCtrl::onMediastores(const int &result, CMediaResultSet *const rows)
{
    CHBTrace trace(&traceMediastores);
    m_driveIndex = -1;
    m_usbIndex = -1;
    if (isFailed(result)) {
        if (trace.isEnabled(2))
            trace.critical(sMediastoresFailed, result);
    } else {
        trace.info(sGotMediastores);
    }
    CMediumList media;
    const CDeviceList &devices = m_devices;
    trace.info(sDeviceCount, devices.size());
    for (int d = 1; d <= devices.size(); d++) {
        const SDevice &device = devices[d - 1];
        for (int i = 0; i < device.m_16; i++) {
            SMedium medium;
            int readResult = readMedium(rows, device, i, medium);
            if (readResult == 1) {
                trace.info(sMediumInfo, medium.msid, medium.deviceId, i, medium.flags, medium.isPlayable);
            }
            updateMedium(medium, i, readResult);
            if (medium.slotType == 2) {
                m_driveIndex = media.size();
            } else if (medium.slotType == 7) {
                if (m_usbIndex == -1)
                    m_usbIndex = media.size();
            }
            media.append(medium);
        }
    }
    copyFlags(media);
    publish(media);
    updateSyncs();
}
