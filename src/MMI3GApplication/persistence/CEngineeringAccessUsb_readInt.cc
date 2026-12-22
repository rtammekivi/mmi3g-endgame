/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

static inline void assign(int &to, const int &from)
{
    to = from;
}

extern const long long deviceInfoEvent __asm__("d_096d1828");
extern const CHBTraceInfo tiUsbReadInt __asm__("d_09d043d8");

void CEngineeringAccessUsb::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiUsbReadInt);
    switch (key) {
    case 0x180000:
        m_token = ((long long)(int)m_deviceInfo << 32) + deviceInfoEvent;
        m_request.m_key = key;
        m_request.m_type = 0;
        m_requests.append(m_token, m_request);
        m_deviceInfo->attach(0x80000001, this);
        m_deviceInfo->request();
        break;
    case 0x180002:
        m_intResult = m_device.m_port;
        m_result = 0;
        respondReadInt(key);
        break;
    case 0x180007:
        m_intResult = m_device.m_number;
        m_result = 0;
        respondReadInt(key);
        break;
    case 0x180006: {
        CUsbDeviceControl *control = m_deviceControl;
        assign(m_request.m_value, control->status());
        int state = control->state();
        m_result = 0;
        setHostState(m_request.m_value, state);
        respondReadInt(key);
        break;
    }
    default:
        m_result = 2;
        respondReadInt(key);
        break;
    }
}
