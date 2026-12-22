/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new */
/* asmtree-syms: _Znwj=0x0807e738 _ZN26CPeerAttributeErrorMessageC1ERK10CHBProcessij=0x0846a454 */
#include "CHBStub.h"

class CPeerAttributeErrorMessage : public CHBStubMessage {
public:
    CPeerAttributeErrorMessage(const CHBProcess &process, int type, unsigned id);

private:
    int m_attributes[6];
};

struct SPeerSubscription {
    int m_0[2];
    int m_state;
};

class CPeerSubscriptionStub : public CHBStub {
public:
    void notifySubscribers(unsigned id) __asm__("FUN_08469ebc");

private:
    int m_attributes[4];
    SPeerSubscription m_subscription;
};

void CPeerSubscriptionStub::notifySubscribers(unsigned id)
{
    int type = 0;
    if (id == 0xc0000000) {
        type = CHBStubMessage::AttributeError;
        m_subscription.m_state = 1;
    }
    int client = findClient(id);
    if (client >= 0) {
        const CHBProcess &process = m_clients.at(client).m_process;
        sendErrorMessage(client, new CPeerAttributeErrorMessage(process, type, id));
    }
}
