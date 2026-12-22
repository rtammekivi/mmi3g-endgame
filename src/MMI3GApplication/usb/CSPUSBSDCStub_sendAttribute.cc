/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBStub.h"
#include "CSPUSBSDCData.h"

struct CSPUSBSDCAttributes {
    CUsbSdcDeviceList m_devices;
    int m_state;
    CUsbSdcPowerList m_powerStates;
    int m_mode;
};

struct CSPUSBSDCStubMessage : public CHBStubMessage {
    CSPUSBSDCAttributes &attributes() { return m_attributes; }

    CSPUSBSDCAttributes m_attributes;
};

class CSPUSBSDCStub : public CHBStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_089c28f4");

private:
    CSPUSBSDCStubMessage *createMessage(CHBStubClient &client) __asm__("FUN_089c21fc");
    const CUsbSdcDeviceList &devices() const { return m_attributes.m_devices; }
    const int &state() const { return m_attributes.m_state; }
    const CUsbSdcPowerList &powerStates() const { return m_attributes.m_powerStates; }
    const int &mode() const { return m_attributes.m_mode; }

    CSPUSBSDCAttributes m_attributes;
    int m_devicesState;
    int m_stateState;
    int m_powerStatesState;
    int m_modeState;
};

void CSPUSBSDCStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_devicesState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPUSBSDCStubMessage *msg = createMessage(m_clients.at(client));
            msg->attributes().m_devices = devices();
            CHBStub::sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000001: {
        m_stateState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPUSBSDCStubMessage *msg = createMessage(m_clients.at(client));
            msg->attributes().m_state = state();
            CHBStub::sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000002: {
        m_powerStatesState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPUSBSDCStubMessage *msg = createMessage(m_clients.at(client));
            msg->attributes().m_powerStates = powerStates();
            CHBStub::sendAttribute(client, msg);
        }
        break;
    }
    case 0xc0000003: {
        m_modeState = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPUSBSDCStubMessage *msg = createMessage(m_clients.at(client));
            msg->attributes().m_mode = mode();
            CHBStub::sendAttribute(client, msg);
        }
        break;
    }
    }
}
