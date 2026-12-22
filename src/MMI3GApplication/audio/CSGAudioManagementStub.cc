/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN25CSGAudioManagementMessagenwEj=0x0807e738 _ZN25CSGAudioManagementMessageC1ERK10CHBProcessij=0x08391e80 */
#include "CHBStub.h"

class CSGAudioManagementMessage : public CHBStubMessage {
public:
    CSGAudioManagementMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();

private:
    char m_56[136];
};

class CSGAudioManagementStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_0838f6b4");

private:
    int m_108[29];
    int m_attributeState[9];
};

void CSGAudioManagementStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned response = id;
    switch (id) {
    case 0xc0000005:
        m_attributeState[0] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000007:
        m_attributeState[1] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000000:
        m_attributeState[2] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000001:
        m_attributeState[3] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000002:
        m_attributeState[4] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000003:
        m_attributeState[5] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000004:
        m_attributeState[6] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000006:
        m_attributeState[7] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0xc0000008:
        m_attributeState[8] = 1;
        kind = CHBStubMessage::AttributeError;
        break;
    case 0x80000005:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000000:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000002:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        kind = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        kind = CHBStubMessage::RequestError;
        break;
    case 31:
        response = 0x80000005;
        kind = CHBStubMessage::RequestRejected;
        break;
    case 32:
        response = 0x80000006;
        kind = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(response);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGAudioManagementMessage(receiver, kind, id));
    }
}
