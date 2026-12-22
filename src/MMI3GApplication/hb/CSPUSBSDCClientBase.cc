/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CSPUSBSDCClientBaseC2EPv=0x089bd52c _ZN19CSPUSBSDCClientBaseD2Ev=0x089bd598 _ZN19CSPUSBSDCClientBaseD1Ev=0x089bd618 _ZN19CSPUSBSDCClientBaseD0Ev=0x089bd698 _ZThn16_N19CSPUSBSDCClientBaseD1Ev=0x089bd60c _ZThn16_N19CSPUSBSDCClientBaseD0Ev=0x089bd68c _ZThn16_N19CSPUSBSDCClientBase7notify1Ev=0x089bd850 _ZThn16_N19CSPUSBSDCClientBase7notify2Ev=0x089bd86c _ZTV19CSPUSBSDCClientBase=0x0971b728 _ZN18CHBClient_089be8c8C2Ev=0x089be8c8 _ZN18CHBClient_089be8c8D2Ev=0x089be8ec _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPUSBSDCClientBase.h"

class CHBMessage {
public:
    unsigned type() const { return m_type; }
    unsigned id() const { return m_id; }
    int sequence() const { return m_sequence; }

private:
    int m_0[6];
    unsigned m_type;
    unsigned m_id;
    int m_sequence;
};

extern const char sourceFile[] __asm__("s_0971b78c");

CSPUSBSDCClientBase::CSPUSBSDCClientBase(void *context)
{
    m_broker = 0;
    m_sequence = 0;
    m_broker = CSPUSBSDCProxy::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPUSBSDCClientBase::~CSPUSBSDCClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPUSBSDCClientBase::request(int id, bool start)
{
    if (m_broker == 0) {
        hbAssertFailed(73, sourceFile);
        return;
    }
    if (start)
        m_broker->request(id, this);
    else
        m_broker->cancel(id, this);
}

void CSPUSBSDCClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(181, sourceFile);
        return;
    }
    unsigned type = msg->type();
    unsigned id = msg->id();
    m_sequence = msg->sequence();
    int validity;
    switch (type) {
    case 0x202:
    case 0x203:
        switch (id) {
        case 0xc0000000:
            validity = m_broker->m_devicesValidity;
            vf3(m_broker->m_devices, validity);
            break;
        case 0xc0000001:
            validity = m_broker->m_stateValidity;
            vf4(m_broker->m_state, validity);
            break;
        case 0xc0000002:
            validity = m_broker->m_powerStatesValidity;
            vf5(m_broker->m_powerStates, validity);
            break;
        case 0xc0000003:
            validity = m_broker->m_modeValidity;
            vf6(m_broker->m_mode, validity);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch (id) {
        case 0:
            vf7(type);
            break;
        case 2:
            vf12(type);
            break;
        case 1:
            vf10(type);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        bool handled = false;
        switch (id) {
        case 0x80000001:
            if (type == 0x200) {
                bool isValid = true;
                int deviceIdValidity = m_broker->m_deviceIdValidity;
                const int &deviceId = m_broker->m_deviceId;
                bool isDeviceIdValid = isValid && deviceIdValidity == 2;
                int deviceTypeValidity = m_broker->m_deviceTypeValidity;
                const int &deviceType = m_broker->m_deviceType;
                bool isDeviceTypeValid = isDeviceIdValid && deviceTypeValidity == 2;
                int deviceStateValidity = m_broker->m_deviceStateValidity;
                const int &deviceState = m_broker->m_deviceState;
                bool isDeviceStateValid = isDeviceTypeValid && deviceStateValidity == 2;
                int deviceNameValidity = m_broker->m_deviceNameValidity;
                const CHBString &deviceName = m_broker->m_deviceName;
                bool isDeviceNameValid = isDeviceStateValid && deviceNameValidity == 2;
                int vendorValidity = m_broker->m_vendorValidity;
                const int &vendor = m_broker->m_vendor;
                bool isVendorValid = isDeviceNameValid && vendorValidity == 2;
                int productValidity = m_broker->m_productValidity;
                const int &product = m_broker->m_product;
                bool isProductValid = isVendorValid && productValidity == 2;
                int mountedValidity = m_broker->m_mountedValidity;
                const unsigned char &mounted = m_broker->m_mounted;
                bool isMountedValid = isProductValid && mountedValidity == 2;
                int poweredValidity = m_broker->m_poweredValidity;
                const unsigned char &powered = m_broker->m_powered;
                bool isPoweredValid = isMountedValid && poweredValidity == 2;
                int busyValidity = m_broker->m_busyValidity;
                const unsigned char &busy = m_broker->m_busy;
                bool isBusyValid = isPoweredValid && busyValidity == 2;
                int deviceResultValidity = m_broker->m_deviceResultValidity;
                const int &deviceResult = m_broker->m_deviceResult;
                if (isBusyValid && deviceResultValidity == 2) {
                    vf9(deviceId, deviceType, deviceState, deviceName, vendor, product, mounted, powered, busy, deviceResult);
                    handled = true;
                }
            }
            break;
        case 0x80000000:
            if (type == 0x200) {
                int validity = m_broker->m_unplugResultValidity;
                const int &result = m_broker->m_unplugResult;
                if (validity == 2) {
                    vf8(result);
                    handled = true;
                }
            }
            break;
        case 0x80000003:
            if (type == 0x200) {
                int validity = m_broker->m_powerResultValidity;
                const int &result = m_broker->m_powerResult;
                if (validity == 2) {
                    vf13(result);
                    handled = true;
                }
            }
            break;
        case 0x80000002:
            if (type == 0x200) {
                int validity = m_broker->m_switchResultValidity;
                const int &result = m_broker->m_switchResult;
                if (validity == 2) {
                    vf11(result);
                    handled = true;
                }
            }
            break;
        }
        if (!handled)
            vf14(id);
        break;
    }
}

void CSPUSBSDCClientBase::vf3(const CUsbSdcDeviceList &, const int &) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf4(const int &, const int &) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf5(const CUsbSdcPowerList &, const int &) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf6(const int &, const int &) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf7(int) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf8(int) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf10(int) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf11(int) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf12(int) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf13(const int &) { hbNotSupported(); }
void CSPUSBSDCClientBase::vf14(unsigned) { hbNotSupported(); }
void CSPUSBSDCClientBase::notify1() {}
void CSPUSBSDCClientBase::notify2() {}
