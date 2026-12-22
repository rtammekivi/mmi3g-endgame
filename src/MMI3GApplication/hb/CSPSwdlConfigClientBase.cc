/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN23CSPSwdlConfigClientBaseC2EPv=0x08607ddc _ZN23CSPSwdlConfigClientBaseD2Ev=0x08607e48 _ZN23CSPSwdlConfigClientBaseD1Ev=0x08607ec8 _ZN23CSPSwdlConfigClientBaseD0Ev=0x08607f48 _ZThn16_N23CSPSwdlConfigClientBaseD1Ev=0x08607ebc _ZThn16_N23CSPSwdlConfigClientBaseD0Ev=0x08607f3c _ZThn16_N23CSPSwdlConfigClientBase7notify1Ev=0x086080d4 _ZThn16_N23CSPSwdlConfigClientBase7notify2Ev=0x086080f0 _ZTV23CSPSwdlConfigClientBase=0x095a4eb0 _ZN18CHBClient_08608d14C2Ev=0x08608d14 _ZN18CHBClient_08608d14D2Ev=0x08608d38 _ZN20CHBListener_093d4d2cC2Ev=0x08071044 _ZN20CHBListener_093d4d2cD2Ev=0x0807105c _ZdlPv=0x0807e414 */
#include "CSPSwdlConfigClientBase.h"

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

extern const char sourceFile[] __asm__("s_095a4f0c");

CSPSwdlConfigClientBase::CSPSwdlConfigClientBase(void *context)
{
    m_broker = 0;
    m_sequence = 0;
    m_broker = CSPSwdlConfigClientBaseBroker::attach(context, this);
    if (m_broker == 0)
        hbAssertFailed(41, sourceFile);
}

CSPSwdlConfigClientBase::~CSPSwdlConfigClientBase()
{
    if (m_broker == 0) {
        hbAssertFailed(48, sourceFile);
    } else {
        m_broker->detach(this);
        m_broker->removeListener(this);
        m_broker = 0;
    }
}

void CSPSwdlConfigClientBase::request(int id, bool start)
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

void CSPSwdlConfigClientBase::vf3(const CSwdlConfigEntry &, const int &) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf4(const CHBString &, const int &) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf5(const CSwdlConfigEntry &, const int &) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf6(int) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf7(int) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf8(const CSwdlConfigStringList &, const CSwdlConfigFlagList &, const CSwdlConfigFlagList &, const CSwdlConfigFlagList &) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf9(int) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf10(int) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf11(int) { hbNotSupported(); }
void CSPSwdlConfigClientBase::vf12(unsigned) { hbNotSupported(); }
void CSPSwdlConfigClientBase::notify1() {}
void CSPSwdlConfigClientBase::notify2() {}

void CSPSwdlConfigClientBase::onMessage(CHBMessage *msg)
{
    if (m_broker == 0) {
        hbAssertFailed(168, sourceFile);
        return;
    }
    unsigned type = msg->type();
    unsigned id = msg->id();
    m_sequence = msg->sequence();
    int state;
    switch (type) {
    case 0x202:
    case 0x203:
        switch (id) {
        case 0xc0000000:
            state = m_broker->m_currentState;
            vf3(m_broker->m_current, state);
            break;
        case 0xc0000001:
            state = m_broker->m_nameState;
            vf4(m_broker->m_name, state);
            break;
        case 0xc0000002:
            state = m_broker->m_requestedState;
            vf5(m_broker->m_requested, state);
            break;
        }
        break;
    case 0x204:
    case 0x205:
        switch (id) {
        case 1:
            vf9(type);
            break;
        case 3:
            vf11(type);
            break;
        case 4:
            vf7(type);
            break;
        case 2:
            vf10(type);
            break;
        case 0:
            vf6(type);
            break;
        }
        break;
    case 0x200:
    case 0x201:
        if (id == 0x80000000) {
            if (type == 0x200) {
                bool isValid = true;
                int devicesState = m_broker->m_devicesState;
                const CSwdlConfigStringList &devices = m_broker->m_devices;
                bool isDevicesValid = isValid && devicesState == 2;
                int availableState = m_broker->m_availableState;
                const CSwdlConfigFlagList &available = m_broker->m_available;
                bool isAvailableValid = isDevicesValid && availableState == 2;
                int selectedState = m_broker->m_selectedState;
                const CSwdlConfigFlagList &selected = m_broker->m_selected;
                bool isSelectedValid = isAvailableValid && selectedState == 2;
                int enabledState = m_broker->m_enabledState;
                const CSwdlConfigFlagList &enabled = m_broker->m_enabled;
                if (isSelectedValid && enabledState == 2) {
                    vf8(devices, available, selected, enabled);
                    break;
                }
            }
        }
        vf12(id);
        break;
    }
}
