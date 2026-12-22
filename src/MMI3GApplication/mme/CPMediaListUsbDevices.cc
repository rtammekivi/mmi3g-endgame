/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo usbInfo __asm__("d_09cf77a4");
extern const char msgDevice[] __asm__("s_095e630c");
extern const char msgType[] __asm__("s_095e632c");
extern const char msgVendor[] __asm__("s_095e6374");
extern const char msgSerial[] __asm__("s_095e63b8");
extern const char msgError[] __asm__("s_095e63fc");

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

class CPMediaList {
public:
    void traceUsbDevices() __asm__("FUN_0876edc4");

private:
    int m_0[80];
    CUsbDetector *m_320;
};

void CPMediaList::traceUsbDevices()
{
    CHBTrace trace(&usbInfo);
    if (trace.isEnabled(8)) {
        CUsbDevices &devices = m_320->devices();
        for (int i = 0; i < devices.count(); i++) {
            CUsbDevice &device = devices[i];
            trace.info(msgDevice, i);
            trace.info(msgType, device.m_deviceType, device.m_deviceSubType, device.m_busNumber, device.m_deviceNumber);
            if (trace.isEnabled(64))
                trace.debug(msgVendor, device.m_vendorId, device.m_deviceId, device.m_vendor.c_str(), device.m_device.c_str());
            if (trace.isEnabled(64))
                trace.debug(msgSerial, device.m_serial.c_str(), device.m_mountedAs.c_str(), device.m_partition.c_str(), device.m_filesystem.c_str());
            trace.info(msgError, device.m_errorCode, device.m_errno, device.m_slotNumber);
        }
    }
}
