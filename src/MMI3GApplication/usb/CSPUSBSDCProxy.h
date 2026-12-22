#ifndef CSPUSBSDCPROXY_H
#define CSPUSBSDCPROXY_H

#pragma interface

#include "CHBProxy.h"
#include "CSPUSBSDCData.h"

struct CSPUSBSDCNotification : public CHBProxyMessage {
    const CSPUSBSDCData &data() const { return m_data; }

    CSPUSBSDCData m_data;
};

class CHBClient_089be8c8;
class CHBListener_093d4d2c;

class CSPUSBSDCProxy : public CHBProxy {
public:
    static CSPUSBSDCProxy *attach(void *context, CHBListener_093d4d2c *listener) __asm__("FUN_089bdc08");
    void detach(CHBClient_089be8c8 *client) __asm__("FUN_089bdcd8");
    void removeListener(CHBListener_093d4d2c *listener) __asm__("FUN_089bdc68");
    void request(int id, CHBClient_089be8c8 *client) __asm__("FUN_089bdcb0");
    void cancel(int id, CHBClient_089be8c8 *client) __asm__("FUN_089bdcc4");
    void handleMessage(const CSPUSBSDCNotification &message) __asm__("FUN_089be450");

    CUsbSdcDeviceList m_devices;
    int m_state;
    CUsbSdcPowerList m_powerStates;
    int m_mode;
    int m_devicesValidity;
    int m_stateValidity;
    int m_powerStatesValidity;
    int m_modeValidity;
    int m_unplugResultValidity;
    int m_deviceIdValidity;
    int m_deviceTypeValidity;
    int m_deviceStateValidity;
    int m_vendorValidity;
    int m_productValidity;
    int m_deviceNameValidity;
    int m_mountedValidity;
    int m_poweredValidity;
    int m_busyValidity;
    int m_switchResultValidity;
    int m_powerResultValidity;
    int m_deviceResultValidity;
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
