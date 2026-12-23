/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavStatusControlData.h"
#include "CSNCNavStubMessage.h"

class CSNCNavStatusControlAttributes : public CSNCNavStatusControlData {
public:
    CSNCNavStatusControlAttributes();

    void setValue0(const unsigned char &value) { m_0 = value; }
    void setValue4(const CNavValue81cbdac &value) { m_4 = value; }
    void setValue32(const CNavValue8e3b8ac &value) { m_32 = value; }
    void setValue80(const CNavValue8e3b8ac &value) { m_80 = value; }
    void setValue128(const CNavValue8e3f498 &value) { m_128 = value; }
    void setValue152(const CNavValue8e38b28 &value) { m_152 = value; }
    void setValue176(const CNavValue81cbe84 &value) { m_176 = value; }
    void setValue180(const unsigned char &value) { m_180 = value; }
    void setValue181(const unsigned char &value) { m_181 = value; }
    void setValue184(const CNavValue8e3e8a4 &value) { m_184 = value; }
    void setValue204(const CNavValue81cbefe &value) { m_204 = value; }
};

struct SNCNavStatusControlAttributeMessage {
    char m_header[56];
    CSNCNavStatusControlAttributes m_data;
};

class CSNCNavStatusControlStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e4f028");

private:
    enum { VALID = 2 };

    SNCNavStatusControlAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e4e8b0");

    char m_32[76];
    unsigned char m_108;
    char m_pad109[3];
    CNavValue81cbdac m_112;
    CNavValue8e3b8ac m_140;
    CNavValue8e3b8ac m_188;
    CNavValue8e3f498 m_236;
    CNavValue8e38b28 m_260;
    CNavValue81cbe84 m_284;
    unsigned char m_288;
    unsigned char m_289;
    char m_pad290[2];
    CNavValue8e3e8a4 m_292;
    CNavValue81cbefe m_312;
    int m_states[11];
};

void CSNCNavStatusControlStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue4(m_112);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue32(m_140);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000003:
        m_states[3] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue80(m_188);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000004:
        m_states[4] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue128(m_236);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000005:
        m_states[5] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue152(m_260);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000006:
        m_states[6] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue176(m_284);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000007:
        m_states[7] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue180(m_288);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000008:
        m_states[8] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue181(m_289);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000009:
        m_states[9] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue184(m_292);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000a:
        m_states[10] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavStatusControlAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue204(m_312);
            sendAttribute(target, message);
        }
        break;
    }
}
