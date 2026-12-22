/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1Ev=0x08078030 _ZN13CSPUSBSDCDataC1ERKS_=0x089bf3a0 _ZN17CUsbSdcDeviceListC1Ev=0x089bdef4 _ZN16CUsbSdcPowerListC1Ev=0x089be07c */
#include "CSPUSBSDCData.h"

CSPUSBSDCData::CSPUSBSDCData(const CSPUSBSDCData &other)
{
    m_devices = other.m_devices;
    m_state = other.m_state;
    m_powerStates = other.m_powerStates;
    m_mode = other.m_mode;
    m_unplugResult = other.m_unplugResult;
    m_deviceId = other.m_deviceId;
    m_deviceType = other.m_deviceType;
    m_deviceState = other.m_deviceState;
    m_deviceName = other.m_deviceName;
    m_vendor = other.m_vendor;
    m_product = other.m_product;
    m_mounted = other.m_mounted;
    m_powered = other.m_powered;
    m_busy = other.m_busy;
    m_deviceResult = other.m_deviceResult;
    m_switchResult = other.m_switchResult;
    m_powerResult = other.m_powerResult;
}
