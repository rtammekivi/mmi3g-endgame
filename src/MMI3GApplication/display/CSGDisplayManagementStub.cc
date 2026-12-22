/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN31CSGDisplayManagementStubMessagenwEj=0x0807e738 _ZN31CSGDisplayManagementStubMessageC1ERK10CHBProcessij=0x085f6634 */
#include "CHBStub.h"

struct CSGDisplayManagementStubMessage : public CHBStubMessage {
    CSGDisplayManagementStubMessage(const CHBProcess &receiver, int type, unsigned id);
    void *operator new(unsigned size) throw();

    int m_56[10];
};

class CSGDisplayManagementStub : public CHBStub {
public:
    void sendError(unsigned id) __asm__("FUN_085f4968");
};

void CSGDisplayManagementStub::sendError(unsigned id)
{
    int type = 0;
    unsigned responseId = id;
    switch (id) {
    case 0x80000002:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000000:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000001:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000003:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000004:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000005:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000006:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000007:
        type = CHBStubMessage::RequestError;
        break;
    case 0x80000008:
        type = CHBStubMessage::RequestError;
        break;
    case 5:
        responseId = 0x80000002;
        type = CHBStubMessage::RequestRejected;
        break;
    case 8:
        responseId = 0x80000004;
        type = CHBStubMessage::RequestRejected;
        break;
    case 14:
        responseId = 0x80000005;
        type = CHBStubMessage::RequestRejected;
        break;
    case 15:
        responseId = 0x80000006;
        type = CHBStubMessage::RequestRejected;
        break;
    case 16:
        responseId = 0x80000007;
        type = CHBStubMessage::RequestRejected;
        break;
    case 17:
        responseId = 0x80000008;
        type = CHBStubMessage::RequestRejected;
        break;
    }
    int client = findClient(responseId);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        sendErrorMessage(client, new CSGDisplayManagementStubMessage(receiver, type, id));
    }
}
