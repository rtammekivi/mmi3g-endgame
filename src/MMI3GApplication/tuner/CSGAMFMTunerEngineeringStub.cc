/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN30CSGAMFMTunerEngineeringMessagenwEj=0x0807e738 _ZN30CSGAMFMTunerEngineeringMessageC1ERK10CHBProcessij=0x084451b0 */
#include "CHBStub.h"

struct CAMFMTunerEngineeringAttribute0 {
    CAMFMTunerEngineeringAttribute0 &operator=(const CAMFMTunerEngineeringAttribute0 &v) __asm__("FUN_08f6c884");
    char m_0[32];
};

class CSGAMFMTunerEngineeringPayload {
public:
    void setAttribute0(const CAMFMTunerEngineeringAttribute0 &value) { m_attribute0 = value; }
    void setAttribute1(const int &value) { m_attribute1 = value; }
    void setResponse4_0(const unsigned char &value) { m_response4_0 = value; }
    void setResponse4_1(const int &value) { m_response4_1 = value; }
    void setResponse6_0(const unsigned char &value) { m_response6_0 = value; }
    void setResponse6_1(const int &value) { m_response6_1 = value; }

private:
    CAMFMTunerEngineeringAttribute0 m_attribute0;
    int m_attribute1;
    char m_pad36[8];
    unsigned char m_response4_0;
    char m_pad45[3];
    int m_response4_1;
    char m_pad52[4];
    unsigned char m_response6_0;
    char m_pad57[3];
    int m_response6_1;
};

class CSGAMFMTunerEngineeringMessage : public CHBStubMessage {
public:
    CSGAMFMTunerEngineeringMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGAMFMTunerEngineeringPayload &payload() { return m_payload; }

private:
    CSGAMFMTunerEngineeringPayload m_payload;
    char m_unused[56];
};

class CSGAMFMTunerEngineeringStub : public CHBStub {
public:
    void response6(const unsigned char &value0, const int &value1) __asm__("FUN_084446b4");
    void response4(const unsigned char &value0, const int &value1) __asm__("FUN_084447f4");
    void notifyAttribute(unsigned id) __asm__("FUN_08444b14");

    const CAMFMTunerEngineeringAttribute0 &attribute0() const { return m_attribute0; }
    const int &attribute1() const { return m_attribute1; }

private:
    CSGAMFMTunerEngineeringMessage *createAttributeMessage(const CHBStubClient &client) __asm__("FUN_084442a8");

    CAMFMTunerEngineeringAttribute0 m_attribute0;
    int m_attribute1;
    int m_attributeState[2];
};

void CSGAMFMTunerEngineeringStub::response6(const unsigned char &value0, const int &value1)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGAMFMTunerEngineeringMessage *msg = new CSGAMFMTunerEngineeringMessage(receiver, CHBStubMessage::Response, 0x80000006);
        msg->payload().setResponse6_0(value0);
        msg->payload().setResponse6_1(value1);
        sendResponse(client, msg);
    }
}

void CSGAMFMTunerEngineeringStub::response4(const unsigned char &value0, const int &value1)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CSGAMFMTunerEngineeringMessage *msg = new CSGAMFMTunerEngineeringMessage(receiver, CHBStubMessage::Response, 0x80000004);
        msg->payload().setResponse4_0(value0);
        msg->payload().setResponse4_1(value1);
        sendResponse(client, msg);
    }
}

void CSGAMFMTunerEngineeringStub::notifyAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_attributeState[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerEngineeringMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute0(attribute0());
            sendAttribute(client, msg);
        }
        break;
    case 0xc0000001:
        m_attributeState[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSGAMFMTunerEngineeringMessage *msg = createAttributeMessage(m_clients.at(client));
            msg->payload().setAttribute1(attribute1());
            sendAttribute(client, msg);
        }
        break;
    }
}
