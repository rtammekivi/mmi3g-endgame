/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGDTCPMessagenwEj=0x0807e738 _ZN13CGDTCPMessageC1ERK10CHBProcessij=0x08452004 */
#include "CHBStub.h"

class CGDTCPPayload {
public:
    void setResponse9_0(const unsigned char &value) { m_response9_0 = value; }
    void setResponse9_1(const unsigned char &value) { m_response9_1 = value; }
    void setResponse9_3(const unsigned char &value) { m_response9_3 = value; }
    void setResponse9_4(const unsigned char &value) { m_response9_4 = value; }
    void setResponse9_2(const unsigned char &value) { m_response9_2 = value; }
    void setResponse9_5(const int &value) { m_response9_5 = value; }

private:
    char m_pad0[12];
    unsigned char m_response9_0;
    unsigned char m_response9_1;
    unsigned char m_response9_3;
    unsigned char m_response9_4;
    char m_pad16[28];
    unsigned char m_response9_2;
    char m_pad45[3];
    int m_response9_5;
};

class CGDTCPMessage : public CHBStubMessage {
public:
    CGDTCPMessage(const CHBProcess &receiver, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CGDTCPPayload &payload() { return m_payload; }

private:
    CGDTCPPayload m_payload;
};

class CGDTCPStub : public CHBStub {
public:
    void response9(const unsigned char &value0, const unsigned char &value1, const unsigned char &value2, const unsigned char &value3, const unsigned char &value4, const int &value5)
        __asm__("FUN_0845059c");

private:
};

void CGDTCPStub::response9(const unsigned char &value0, const unsigned char &value1, const unsigned char &value2, const unsigned char &value3, const unsigned char &value4, const int &value5)
{
    int client = findClient(0x80000009);
    if (client >= 0) {
        const CHBProcess &receiver = m_clients.at(client).m_process;
        CGDTCPMessage *msg = new CGDTCPMessage(receiver, CHBStubMessage::Response, 0x80000009);
        msg->payload().setResponse9_0(value0);
        msg->payload().setResponse9_1(value1);
        msg->payload().setResponse9_2(value2);
        msg->payload().setResponse9_3(value3);
        msg->payload().setResponse9_4(value4);
        msg->payload().setResponse9_5(value5);
        sendResponse(client, msg);
    }
}
