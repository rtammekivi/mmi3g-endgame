/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CHBVariant64C1Ev=0x08328cc4 _ZN12CHBVariant64D1Ev=0x08305d40 _ZN9CMediaRowC1Ev=0x08f5b518 _ZN9CMediaRowD1Ev=0x08f5b550 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN7SDeviceC1Ev=0x0918c594 _ZN7SDeviceD1Ev=0x0918c5fc */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo traceDevices __asm__("d_09cf7930");
extern const char sDevicesFailed[] __asm__("s_095e7534");
extern const char sGotDevices[] __asm__("s_095e756c");
extern const char sPlaysForSure[] __asm__("s_095e758c");
extern const char sNoSlots[] __asm__("s_095e759c");

enum {
    SLOT_COLUMN_DEVICE = 1,
    SLOT_COLUMN_USB,
    SLOT_COLUMN_DRIVE,
    SLOT_COLUMN_PLAYER,
    SLOT_COLUMN_CHANGER,
    SLOT_COLUMN_TUNER,
    SLOT_COLUMN_AUX,
    SLOT_COLUMN_JUKEBOX,
    SLOT_COLUMN_BLUETOOTH
};

enum { DEVICE_UNKNOWN = 8, DEVICE_BLOCKED = 8 };

inline int isFailed(const int &result) { return result != 0; }

void CPMediaListCtrl::onDevices(const int &result, CMediaResultSet *const rows)
{
    CHBTrace trace(&traceDevices);
    if (isFailed(result)) {
        if (trace.isEnabled(2))
            trace.critical(sDevicesFailed, result);
    } else {
        trace.info(sGotDevices);
    }
    unsigned count = rows->rowCount();
    if (count != 0) {
        CMediaRow row;
        CHBVariant64 value;
        CHBString protocol;
        SDevice device;
        CDeviceList &devices = m_devices;
        devices.clear();
        for (unsigned i = 0; i < count; i++) {
            rows->row(i, row);
            device.m_16 = 1;
            device.flags = 1;
            value = row.get(0);
            device.id = value.toUInt64();
            value = row.get(2);
            protocol = value.toString();
            value = row.get(1);
            device.slot = value.toInt();
            switch (value.toInt64()) {
            case SLOT_COLUMN_DEVICE:
                device.type = 2;
                break;
            case SLOT_COLUMN_USB:
                device.type = 3;
                break;
            case SLOT_COLUMN_DRIVE:
                device.type = 0;
                break;
            case SLOT_COLUMN_PLAYER:
                if (protocol == CHBString(sPlaysForSure))
                    device.type = 2;
                else
                    device.type = DEVICE_UNKNOWN;
                break;
            case SLOT_COLUMN_CHANGER:
                device.type = 5;
                break;
            case SLOT_COLUMN_TUNER:
                device.type = 5;
                break;
            case SLOT_COLUMN_AUX:
                device.type = 5;
                if (m_auxAvailable == 1)
                    device.flags &= ~DEVICE_BLOCKED;
                else
                    device.flags |= DEVICE_BLOCKED;
                break;
            case SLOT_COLUMN_JUKEBOX:
                device.type = 1;
                break;
            case SLOT_COLUMN_BLUETOOTH:
                device.type = 10;
                break;
            default:
                device.type = DEVICE_UNKNOWN;
                break;
            }
            switch (device.type) {
            case 0:
            case 2:
            case 3:
                if (m_isAudioFailed)
                    device.flags |= DEVICE_BLOCKED;
                else
                    device.flags &= ~DEVICE_BLOCKED;
                break;
            }
            devices.append(device);
        }
        device.slot = 0;
        device.id = 0;
        device.type = DEVICE_UNKNOWN;
        device.m_12 = 0;
        device.m_16 = 1;
        device.flags = 1;
        devices.append(device);
        updateDevices(0);
        notify(0xc0000002);
    } else {
        trace.error(sNoSlots);
    }
}
