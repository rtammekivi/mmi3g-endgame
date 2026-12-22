/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHddMgrFailureC1ERK10CHBProcessij=0x0852d4c0 */
void *operator new(unsigned) throw() __asm__("FUN_0807e738");

#include "CHddMgrStub.h"

void CHddMgrStub::requestFailed(unsigned id)
{
    unsigned response = id;
    int result = 0;
    switch (id) {
    case 0xc0000002:
        result = CHBStubMessage::AttributeError;
        m_driveStateValid = 1;
        break;
    case 0xc0000000:
        result = CHBStubMessage::AttributeError;
        m_powerModeValid = 1;
        break;
    case 0xc0000003:
        result = CHBStubMessage::AttributeError;
        m_temperatureValid = 1;
        break;
    case 0xc0000001:
        result = CHBStubMessage::AttributeError;
        m_operabilityValid = 1;
        break;
    case 0xc0000004:
        result = CHBStubMessage::AttributeError;
        m_smartValuesValid = 1;
        break;
    case 0xc0000005:
        result = CHBStubMessage::AttributeError;
        m_driveStatusValid = 1;
        break;
    case 0xc0000006:
        result = CHBStubMessage::AttributeError;
        m_selfTestValid = 1;
        break;
    case 0xc0000007:
        result = CHBStubMessage::AttributeError;
        m_modesValid = 1;
        break;
    case 0x80000002:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000005:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000000:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000007:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000008:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000009:
        result = CHBStubMessage::RequestError;
        break;
    case 0x8000000a:
        result = CHBStubMessage::RequestError;
        break;
    case 0x8000000b:
        result = CHBStubMessage::RequestError;
        break;
    case 0x8000000c:
        result = CHBStubMessage::RequestError;
        break;
    case 0x8000000d:
        result = CHBStubMessage::RequestError;
        break;
    case 0x8000000e:
        result = CHBStubMessage::RequestError;
        break;
    case 0x8000000f:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000010:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000011:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000012:
        result = CHBStubMessage::RequestError;
        break;
    case 2:
        response = 0x80000002;
        result = CHBStubMessage::RequestRejected;
        break;
    case 3:
        response = 0x80000003;
        result = CHBStubMessage::RequestRejected;
        break;
    case 4:
        response = 0x80000004;
        result = CHBStubMessage::RequestRejected;
        break;
    case 5:
        response = 0x80000005;
        result = CHBStubMessage::RequestRejected;
        break;
    case 6:
        response = 0x80000006;
        result = CHBStubMessage::RequestRejected;
        break;
    case 0:
        response = 0x80000000;
        result = CHBStubMessage::RequestRejected;
        break;
    case 1:
        response = 0x80000001;
        result = CHBStubMessage::RequestRejected;
        break;
    case 7:
        response = 0x80000007;
        result = CHBStubMessage::RequestRejected;
        break;
    case 8:
        response = 0x80000008;
        result = CHBStubMessage::RequestRejected;
        break;
    case 9:
        response = 0x80000009;
        result = CHBStubMessage::RequestRejected;
        break;
    case 10:
        response = 0x8000000a;
        result = CHBStubMessage::RequestRejected;
        break;
    case 11:
        response = 0x8000000b;
        result = CHBStubMessage::RequestRejected;
        break;
    case 12:
        response = 0x8000000c;
        result = CHBStubMessage::RequestRejected;
        break;
    case 13:
        response = 0x8000000d;
        result = CHBStubMessage::RequestRejected;
        break;
    case 14:
        response = 0x8000000e;
        result = CHBStubMessage::RequestRejected;
        break;
    case 15:
        response = 0x80000010;
        result = CHBStubMessage::RequestRejected;
        break;
    case 16:
        response = 0x80000011;
        result = CHBStubMessage::RequestRejected;
        break;
    case 18:
        response = 0x80000012;
        result = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(response);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        sendErrorMessage(client, new CHddMgrFailure(process, result, id));
    }
}

void CHddMgrStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000002:
        m_driveStateValid = 2;
        client = findClient(id);
        if (client >= 0) {
            CHddMgrAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_driveState = driveState();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case 0xc0000000:
        m_powerModeValid = 2;
        client = findClient(id);
        if (client >= 0) {
            CHddMgrAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_powerMode = powerMode();
            CHBStub::sendAttribute(client, message);
        }
        break;
    case 0xc0000003:
        m_temperatureValid = 2;
        client = findClient(id);
        if (client >= 0) {
            CHddMgrAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_temperature = m_temperature;
            CHBStub::sendAttribute(client, message);
        }
        break;
    case 0xc0000001:
        m_operabilityValid = 2;
        client = findClient(id);
        if (client >= 0) {
            CHddMgrAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_operability = m_operability;
            CHBStub::sendAttribute(client, message);
        }
        break;
    case 0xc0000004:
        m_smartValuesValid = 2;
        client = findClient(id);
        if (client >= 0) {
            CHddMgrAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_smartValues = m_smartValues;
            CHBStub::sendAttribute(client, message);
        }
        break;
    case 0xc0000005:
        m_driveStatusValid = 2;
        client = findClient(id);
        if (client >= 0) {
            CHddMgrAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_driveStatus = m_driveStatus;
            CHBStub::sendAttribute(client, message);
        }
        break;
    case 0xc0000006:
        m_selfTestValid = 2;
        client = findClient(id);
        if (client >= 0) {
            CHddMgrAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_selfTest = m_selfTest;
            CHBStub::sendAttribute(client, message);
        }
        break;
    case 0xc0000007:
        m_modesValid = 2;
        client = findClient(id);
        if (client >= 0) {
            CHddMgrAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_modes = m_modes;
            CHBStub::sendAttribute(client, message);
        }
        break;
    }
}
