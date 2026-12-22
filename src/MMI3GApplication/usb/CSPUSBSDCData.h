#ifndef CSPUSBSDCDATA_H
#define CSPUSBSDCDATA_H

#pragma interface

#include "CHBString.h"

class CUsbSdcDeviceList {
public:
    CUsbSdcDeviceList();
    CUsbSdcDeviceList &operator=(const CUsbSdcDeviceList &other) __asm__("FUN_089be2c0");

private:
    int m_0[5];
};

class CUsbSdcPowerList {
public:
    CUsbSdcPowerList();
    CUsbSdcPowerList &operator=(const CUsbSdcPowerList &other) __asm__("FUN_089be410");

private:
    int m_0[18];
};

struct CSPUSBSDCData {
    CSPUSBSDCData(const CSPUSBSDCData &other);
    const CUsbSdcDeviceList &devices() const { return m_devices; }
    const int &state() const { return m_state; }
    const CUsbSdcPowerList &powerStates() const { return m_powerStates; }
    const int &mode() const { return m_mode; }
    const int &unplugResult() const { return m_unplugResult; }
    const int &deviceId() const { return m_deviceId; }
    const int &deviceType() const { return m_deviceType; }
    const int &deviceState() const { return m_deviceState; }
    const CHBString &deviceName() const { return m_deviceName; }
    const int &vendor() const { return m_vendor; }
    const int &product() const { return m_product; }
    const unsigned char &mounted() const { return m_mounted; }
    const unsigned char &powered() const { return m_powered; }
    const unsigned char &busy() const { return m_busy; }
    const int &deviceResult() const { return m_deviceResult; }
    const int &switchResult() const { return m_switchResult; }
    const int &powerResult() const { return m_powerResult; }

    CUsbSdcDeviceList m_devices;
    int m_state;
    CUsbSdcPowerList m_powerStates;
    int m_mode;
    int m_unplugResult;
    int m_deviceId;
    int m_deviceType;
    int m_deviceState;
    CHBString m_deviceName;
    int m_vendor;
    int m_product;
    unsigned char m_mounted;
    unsigned char m_powered;
    unsigned char m_busy;
    int m_deviceResult;
    int m_switchResult;
    int m_powerResult;
};

#endif
