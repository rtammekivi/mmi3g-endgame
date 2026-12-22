/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN27CSPHMlDeviceInfoStubMessagenwEj=0x0807e738 _ZN27CSPHMlDeviceInfoStubMessageC1ERKiij=0x085f8cc0 */
#include "CHBStub.h"

struct CMlStubMessageHeader {
    int m_0[11];
    int m_error;
    int m_48[2];
};

struct CSPHMlDeviceInfoStubMessage : public CMlStubMessageHeader {
    CSPHMlDeviceInfoStubMessage(const int &address, int type, unsigned id);
    void *operator new(unsigned size) throw();

    int m_56[51];
};

class CSPHMlDeviceInfoStub : public CHBStub {
public:
    void sendError(unsigned id, const int &error) __asm__("FUN_085f80f8");

private:
    int m_108[10];
    int m_attributeStates[2];
};

void CSPHMlDeviceInfoStub::sendError(unsigned id, const int &error)
{
    unsigned responseId = id;
    int type = 0;
    switch (id) {
    case 0xc0000000:
        type = CHBStubMessage::AttributeError;
        m_attributeStates[0] = 1;
        break;
    case 0xc0000001:
        type = CHBStubMessage::AttributeError;
        m_attributeStates[1] = 1;
        break;
    case 0x80000000:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000002:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        type = CHBStubMessage::RequestError;
        break;
    case 0:
        responseId = 0x80000000;
        type = CHBStubMessage::RequestRejected;
        break;
    case 1:
        responseId = 0x80000001;
        type = CHBStubMessage::RequestRejected;
        break;
    case 2:
        responseId = 0x80000002;
        type = CHBStubMessage::RequestRejected;
        break;
    case 3:
        responseId = 0x80000003;
        type = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(responseId);
    if (client >= 0) {
        CSPHMlDeviceInfoStubMessage *message = new CSPHMlDeviceInfoStubMessage(*(const int *)&m_clients.at(client).m_process, type, id);
        message->m_error = error;
        sendErrorMessage(client, (CHBStubMessage *)message);
    }
}
