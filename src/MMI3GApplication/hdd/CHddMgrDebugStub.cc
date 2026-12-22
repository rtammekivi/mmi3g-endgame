/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CHddMgrDebugFailureC1ERK10CHBProcessij=0x08538aec */
void *operator new(unsigned) throw() __asm__("FUN_0807e738");

#include "CHBStub.h"

class CHddMgrDebugFailure : public CHBStubMessage {
public:
    CHddMgrDebugFailure(const CHBProcess &process, int result, unsigned id);

private:
    char m_data[28];
};

class CHddMgrDebugStub : public CHBStub {
public:
    void requestFailed(unsigned id) __asm__("FUN_08537750");

private:
    int m_debugMode;
    int m_debugModeValid;
};

void CHddMgrDebugStub::requestFailed(unsigned id)
{
    unsigned response = id;
    int result = 0;
    switch (id) {
    case 0xc0000000:
        result = CHBStubMessage::AttributeError;
        m_debugModeValid = 1;
        break;
    case 0x80000001:
        result = CHBStubMessage::RequestError;
        break;
    case 0x80000000:
        result = CHBStubMessage::RequestError;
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
    case 1:
        response = 0x80000001;
        result = CHBStubMessage::RequestRejected;
        break;
    case 0:
        response = 0x80000000;
        result = CHBStubMessage::RequestRejected;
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
    }
    int client = findClient(response);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        sendErrorMessage(client, new CHddMgrDebugFailure(process, result, id));
    }
}
