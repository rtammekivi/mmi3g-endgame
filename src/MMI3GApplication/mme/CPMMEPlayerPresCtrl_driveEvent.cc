/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12SDriveStatusC1ERKS_=0x08f6f90c _ZN12SDriveStatusD1Ev=0x08f6f8d8 */
#include "CHBTrace.h"
#include "CPMMEPlayerPresCtrl.h"

extern const CHBTraceInfo traceDriveEvent __asm__("d_09cf854c");
extern const char sInternalDrive[] __asm__("s_095ed43c");
extern const char sExternalDrive[] __asm__("s_095ed468");
extern const char sLoaderState[] __asm__("s_095ed494");
extern const char sStopPlayback[] __asm__("s_095ed4a4");
extern const char sInvalidLoaderState[] __asm__("s_095ed52c");
extern const char sNotConnected[] __asm__("s_095ed544");
extern const char sStartTimer[] __asm__("s_095ed56c");
extern const char sNormalOperation[] __asm__("s_095ed5a0");
extern const char sSoftReset[] __asm__("s_095ed5c4");
extern const char sDriveAvailable[] __asm__("s_095ed5e4");
extern const char sProductID[] __asm__("s_095ed610");
extern const char sProductVersion[] __asm__("s_095ed624");
extern const char sSerial[] __asm__("s_095ed638");
extern const char sSoftwareDate[] __asm__("s_095ed64c");
extern const char sSoftwareTime[] __asm__("s_095ed660");
extern const char sVendorID[] __asm__("s_095ed674");
extern const unsigned short retryIntervalFirst __asm__("s_095ffe04");
extern const unsigned short retryIntervalUnknown __asm__("s_095ffe06");
extern const int timerForever __asm__("s_093d7ab4");

const char *loaderStateName(int state) __asm__("FUN_08f704cc");

enum { DRIVE_INTERNAL, DRIVE_EXTERNAL };
enum { VALUE_VALID = 2 };
enum { LOADER_EJECTING = 3 };
enum { MODE_INTERNAL = 2, MODE_EXTERNAL = 7 };
enum { DRIVESTATE_UNKNOWN = 0, DRIVESTATE_NORMAL = 1, DRIVESTATE_SOFT_RESET = 12 };

void CPMMEPlayerPresCtrl::onDriveEvent(const SDriveEvent &event, const int drive)
{
    CHBTrace trace(&traceDriveEvent);
    CPMMEDevice *device;
    switch (drive) {
    case DRIVE_INTERNAL:
        trace.info(sInternalDrive);
        device = m_290;
        m_driveErrors.onDriveEvent(event, device);
        break;
    case DRIVE_EXTERNAL:
        trace.info(sExternalDrive);
        device = m_294;
        break;
    default:
        device = 0;
        break;
    }
    if (device) {
        switch (event.id) {
        case 0xc0000000:
        {
            const SLoaderStatus &loader = device->m_loader;
            if (device->m_d8 == VALUE_VALID) {
                int state = loader.state;
                if (trace.isEnabled(64))
                    trace.debug(sLoaderState, loaderStateName(state));
                if (drive == DRIVE_INTERNAL) {
                    if ((m_8dc == MODE_INTERNAL) & (state == LOADER_EJECTING)) {
                        trace.info(sStopPlayback);
                        m_7e0.stopPlayback();
                    }
                }
                if ((drive == DRIVE_EXTERNAL && m_8dc == MODE_EXTERNAL) || (drive == DRIVE_INTERNAL && m_8dc == MODE_INTERNAL))
                    applyState(state);
            } else {
                trace.warning(sInvalidLoaderState);
            }
            break;
        }
        case 0x80000000:
        {
            int discState = device->m_f8;
            int regionState = device->m_104;
            if (discState == VALUE_VALID) {
                if (regionState == VALUE_VALID)
                    s121(1);
            }
            break;
        }
        case 0xc0000001:
            if (drive == DRIVE_INTERNAL) {
                const SDriveStatus &status = device->m_ac;
                if (device->m_dc != VALUE_VALID)
                    break;
                setMaxDriveTemperature((int)device, &SDriveStatus(status).m_0);
                switch (status.m_4) {
                case DRIVESTATE_UNKNOWN:
                    trace.warning(sNotConnected);
                    if (!m_undervoltage) {
                        trace.info(sStartTimer);
                        m_retryTimer.start(retryIntervalUnknown, timerForever);
                    }
                    break;
                case DRIVESTATE_NORMAL:
                    trace.info(sNormalOperation);
                    m_retryTimer.stop();
                    m_retryInterval = retryIntervalFirst;
                    break;
                case DRIVESTATE_SOFT_RESET:
                    trace.info(sSoftReset);
                    m_retryTimer.stop();
                    m_retryInterval = retryIntervalFirst;
                    break;
                default:
                    m_retryTimer.stop();
                    m_retryInterval = retryIntervalFirst;
                    break;
                }
            }
            break;
        case 0xc0000003:
            if (device->m_e4 == VALUE_VALID) {
                const SDriveIdentity &identity = device->m_identity;
                if (trace.isEnabled(8)) {
                    trace.info(sDriveAvailable);
                    if (trace.isEnabled(64))
                        trace.debug(sProductID, identity.productID.c_str());
                    if (trace.isEnabled(64))
                        trace.debug(sProductVersion, identity.productVersion.c_str());
                    if (trace.isEnabled(64))
                        trace.debug(sSerial, identity.serial.c_str());
                    if (trace.isEnabled(64))
                        trace.debug(sSoftwareDate, identity.softwareDate.c_str());
                    if (trace.isEnabled(64))
                        trace.debug(sSoftwareTime, identity.softwareTime.c_str());
                    if (trace.isEnabled(64))
                        trace.debug(sVendorID, identity.vendorID.c_str());
                }
                s121(1);
            }
            break;
        }
    }
}
