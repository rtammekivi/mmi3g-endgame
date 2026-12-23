/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo traceUpdateNames __asm__("d_09cf78ac");
extern const CHBString emptyName __asm__("d_09a6b4c0");
extern const char sRevision[] __asm__("s_095e6b64");
extern const char sExternalDrive[] __asm__("s_095e6570");
extern const char sInternalDrive[] __asm__("s_095e60c0");
extern const char sRevisionSdc[] __asm__("s_095e6b88");
extern const char sSdcFound[] __asm__("s_095e6bdc");
extern const char sTrue[] __asm__("s_095e6c3c");
extern const char sFalse[] __asm__("s_095e6c44");
extern const char sRevisionUsb[] __asm__("s_095e6c4c");
extern const char sOverCurrent[] __asm__("s_095e6ca8");
extern const char sResetUnreadable[] __asm__("s_095e6cec");
extern const char sSettingLoading[] __asm__("s_095e6d2c");
extern const char sUsbFound[] __asm__("s_095e6d58");
extern const char sMsd[] __asm__("s_095e6d98");
extern const char sMtp[] __asm__("s_095e6d9c");
extern const char sPfs[] __asm__("s_095e6da0");
extern const char sEth[] __asm__("s_095e6da4");
extern const char sSer[] __asm__("s_095e6da8");
extern const char sHub[] __asm__("s_095e6dac");
extern const char sUnknown[] __asm__("s_095e5c64");
extern const char sUnsupported[] __asm__("s_095e6db0");
extern const char sError[] __asm__("s_095e6dbc");
extern const char sUnsupportedType[] __asm__("s_095e6dc4");
extern const char sSuppressing[] __asm__("s_095e6e04");
extern const char sMarkUnreadable[] __asm__("s_095e6e44");
extern const char sStorageUpdate[] __asm__("s_095e6e78");
extern const char sCdcHandling[] __asm__("s_095e6ed4");
extern const char sCdcNoContent[] __asm__("s_095e6f04");
extern const char sCdcClear[] __asm__("s_095e6f44");

const char *slotTypeText(int slotType) __asm__("FUN_08f74c08");
void addVirtualDevice(CPMediaListCtrl *ctrl, CMediumList &media) __asm__("FUN_0876ffbc");
void traceUsbDevices(CPMediaListCtrl *ctrl) __asm__("FUN_0876edc4");
unsigned mediumFlags(CPMediaListCtrl *ctrl, SMedium &medium, unsigned flags) __asm__("FUN_0876d87c");

enum {
    USB_MSD = 1,
    USB_ETH = 2,
    USB_SER = 3,
    USB_HUB = 4,
    USB_MTP = 5,
    USB_PFS = 6,
    USB_UNKNOWN = 7,
    USB_UNSUPPORTED = 8
};

enum {
    MEDIATYPE_LOADING = 7,
    MEDIATYPE_NOMEDIUM = 10,
    MEDIATYPE_UNREADABLE = 11,
    MEDIATYPE_UNSUPPORTED = 14,
    MEDIATYPE_OVERCURRENT = 15
};

enum { SLOTTYPE_DRIVE = 2, SLOTTYPE_CDC = 5, SLOTTYPE_EXTERNAL = 7, STORAGETYPE_UPDATE = 18 };

struct CUsbDevice {
    int m_deviceType;
    int m_deviceSubType;
    unsigned char m_busNumber;
    unsigned char m_deviceNumber;
    int m_vendorId;
    int m_deviceId;
    CHBString m_vendor;
    CHBString m_device;
    CHBString m_serial;
    CHBString m_mountedAs;
    CHBString m_partition;
    CHBString m_filesystem;
    int m_errorCode;
    int m_errno;
    unsigned char m_slotNumber;
};

class CUsbDevices {
public:
    int count() const { return m_count; }
    CUsbDevice &operator[](int index) __asm__("FUN_0876ed8c");

private:
    int m_count;
};

class CUsbDetector {
public:
    CUsbDevices &devices() { return m_124; }

private:
    int m_0[31];
    CUsbDevices m_124;
};

static inline unsigned playableFlags(const SMedium &medium, unsigned flags)
{
    if (!medium.isPlayable)
        flags |= 1;
    return flags;
}

static inline void resetMedium(SMedium &medium)
{
    medium.instance = 0;
    medium.access = 0;
    medium.slot = 0;
    medium.fileSystem = 0;
    medium.msid = 0;
    medium.flags = 0;
    medium.path = emptyName;
    medium.name = emptyName;
    medium.type = MEDIATYPE_NOMEDIUM;
}

void CPMediaListCtrl::updateNames(CMediumList &media)
{
    CHBTrace trace(&traceUpdateNames);
    addVirtualDevice(this, media);
    int i;
    CUsbDevices &usbDevices = m_usbDetector->devices();
    const CDeviceList &devices = m_devices;
    int sdcSlot = 1;
    int usbLoading = 0;
    int driveIndex = 0;
    int sdcIndex = 0;
    traceUsbDevices(this);
    trace.info(sRevision);
    for (i = 0; i < media.size(); i++) {
        SMedium &medium = media[i];
        switch (medium.slotType) {
        case SLOTTYPE_EXTERNAL: {
            driveIndex++;
            medium.path = m_names[driveIndex - 1];
            unsigned flags = mediumFlags(this, medium, m_usbFlags[driveIndex - 1]);
            applyFlags(medium, flags);
            traceFlags(flags, m_usbFlags[driveIndex - 1], sExternalDrive);
            m_usbFlags[driveIndex - 1] = flags;
            medium.instance = 2;
            break;
        }
        case SLOTTYPE_DRIVE: {
            unsigned flags = mediumFlags(this, medium, m_driveFlags);
            applyFlags(medium, flags);
            traceFlags(flags, m_driveFlags, sInternalDrive);
            m_driveFlags = flags;
            break;
        }
        }
        int deviceId = medium.deviceId;
        int type = 0;
        for (int j = 0; j < devices.size(); j++) {
            if (devices[j].id == deviceId) {
                type = devices[j].type;
                int slot = devices[j].slot;
                if (type == 1) {
                    sdcIndex++;
                    trace.info(sRevisionSdc, sdcSlot, deviceId, medium.msid, type, slotTypeText(slot));
                    if (medium.msid == 0) {
                        medium.flags &= ~0x800;
                        medium.type = MEDIATYPE_NOMEDIUM;
                        if (sdcIndex <= SLOT_COUNT)
                            m_slotFlags[sdcIndex - 1] = 0;
                    } else if (sdcIndex <= SLOT_COUNT && ((m_slotFlags[sdcIndex - 1] >> 2) & 1)) {
                        medium.type = MEDIATYPE_UNREADABLE;
                    }
                    for (int k = 0; k < usbDevices.count(); k++) {
                        CUsbDevice &usb = usbDevices[k];
                        if (usb.m_deviceType == 2 && sdcSlot == usb.m_slotNumber) {
                            trace.info(sSdcFound, k);
                            medium.type = MEDIATYPE_LOADING;
                            if (medium.msid == 0) {
                                medium.slot |= usb.m_errorCode == 0 ? 2 : 0;
                                medium.flags = usb.m_errorCode != 0 ? 0x800 : 0;
                            }
                            break;
                        }
                    }
                    sdcSlot++;
                    break;
                } else if ((type == 2) & (slot == 1)) {
                    trace.info(sRevisionUsb, deviceId, type, medium.msid, slotTypeText(slot), m_isAuxHidden ? sTrue : sFalse);
                    if (m_isAuxHidden) {
                        resetMedium(medium);
                    } else if (m_516) {
                        trace.info(sOverCurrent);
                        medium.type = MEDIATYPE_OVERCURRENT;
                    } else if (medium.msid == 0) {
                        trace.info(sResetUnreadable);
                        m_auxFlags = 0;
                        if (usbLoading < m_auxCount && m_cableCode != 1) {
                            trace.info(sSettingLoading, 0);
                            medium.slot = 2;
                            usbLoading++;
                        } else {
                            medium.slot &= ~2;
                        }
                        medium.flags &= ~0x800;
                        medium.type = MEDIATYPE_NOMEDIUM;
                        for (int k = 0; k < usbDevices.count(); k++) {
                            CUsbDevice &usb = usbDevices[k];
                            if (usb.m_deviceType == 1 && usb.m_slotNumber == 0) {
                                trace.info(sUsbFound, k);
                                CHBString typeName;
                                switch (usb.m_deviceSubType) {
                                case USB_MSD:
                                    typeName = sMsd;
                                    break;
                                case USB_MTP:
                                    typeName = sMtp;
                                    break;
                                case USB_PFS:
                                    typeName = sPfs;
                                    break;
                                case USB_ETH:
                                    typeName = sEth;
                                    break;
                                case USB_SER:
                                    typeName = sSer;
                                    break;
                                case USB_HUB:
                                    typeName = sHub;
                                    break;
                                case USB_UNKNOWN:
                                    typeName = sUnknown;
                                    break;
                                case USB_UNSUPPORTED:
                                    typeName = sUnsupported;
                                    break;
                                default:
                                    typeName = sError;
                                    break;
                                }
                                if (usb.m_deviceSubType != USB_MSD) {
                                    if (m_cableCode != 1) {
                                        medium.type = MEDIATYPE_UNSUPPORTED;
                                        trace.info(sUnsupportedType, typeName.c_str());
                                    } else {
                                        resetMedium(medium);
                                        trace.info(sSuppressing);
                                    }
                                } else {
                                    medium.type = MEDIATYPE_LOADING;
                                    if (usb.m_errorCode == 0) {
                                        medium.flags &= ~0x800;
                                        medium.slot |= 2;
                                        break;
                                    }
                                    medium.slot = 0;
                                    if (usb.m_errorCode == 5)
                                        medium.type = MEDIATYPE_UNSUPPORTED;
                                    else if (usb.m_errorCode == 2)
                                        medium.type = MEDIATYPE_UNSUPPORTED;
                                    else
                                        medium.type = MEDIATYPE_UNREADABLE;
                                }
                            }
                        }
                        break;
                    } else {
                        if ((m_auxFlags >> 2) & 1) {
                            trace.info(sMarkUnreadable);
                            medium.type = MEDIATYPE_UNREADABLE;
                        }
                        break;
                    }
                }
            }
        }
        if (medium.fileSystem == STORAGETYPE_UPDATE) {
            trace.info(sStorageUpdate);
            medium.flags |= 0x405;
        } else if (medium.slotType == SLOTTYPE_CDC) {
            trace.info(sCdcHandling);
            if ((medium.flags >> 10) & 1) {
                trace.info(sCdcNoContent);
                medium.flags = playableFlags(medium, medium.flags);
            } else {
                trace.info(sCdcClear);
                medium.flags &= ~1;
            }
        } else {
            unsigned flags = medium.flags;
            if (((flags >> 2) & 1) && medium.instance != 1) {
                if (medium.slotType == SLOTTYPE_DRIVE) {
                    if (medium.type != 3)
                        medium.flags = playableFlags(medium, flags);
                } else {
                    medium.flags = playableFlags(medium, flags);
                }
            } else {
                medium.flags = flags & ~1;
            }
        }
        if ((medium.slotType != SLOTTYPE_DRIVE && medium.slotType != SLOTTYPE_EXTERNAL) != 0) {
            medium.slot &= ~4;
            if ((medium.flags >> 11) & 1) {
                medium.slot |= 4;
                medium.type = MEDIATYPE_UNREADABLE;
            }
        }
    }
}
