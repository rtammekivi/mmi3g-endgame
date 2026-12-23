/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavPositioningData.h"
#include "CSNCNavStubMessage.h"

class CSNCNavPositioningAttributes : public CSNCNavPositioningData {
public:
    CSNCNavPositioningAttributes();

    void setValue0(const CNavValue8e3ca5c &value) { m_0 = value; }
    void setValue48(const CNavValue8defe44 &value) { m_48 = value; }
    void setValue84(const CNavValue81d59d4 &value) { m_84 = value; }
    void setValue90(const unsigned char &value) { m_90 = value; }
    void setValue92(const CNavValue81d5a9c &value) { m_92 = value; }
    void setValue132(const int &value) { m_132 = value; }
    void setValue136(const CNavValue81d5c34 &value) { m_136 = value; }
    void setValue180(const int &value) { m_180 = value; }
    void setValue184(const CNavValue81d5cdc &value) { m_184 = value; }
};

struct SNCNavPositioningAttributeMessage {
    char m_header[56];
    CSNCNavPositioningAttributes m_data;
};

class CSNCNavPositioningStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e543cc");

private:
    enum { VALID = 2 };

    SNCNavPositioningAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e5409c");

    char m_32[76];
    CNavValue8e3ca5c m_108;
    CNavValue8defe44 m_156;
    CNavValue81d59d4 m_192;
    unsigned char m_198;
    char m_pad199[1];
    CNavValue81d5a9c m_200;
    int m_240;
    CNavValue81d5c34 m_244;
    int m_288;
    CNavValue81d5cdc m_292;
    int m_states[9];
};

void CSNCNavPositioningStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue48(m_156);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue84(m_192);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000003:
        m_states[3] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue90(m_198);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000004:
        m_states[4] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue92(m_200);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000005:
        m_states[5] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue132(m_240);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000006:
        m_states[6] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue136(m_244);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000007:
        m_states[7] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue180(m_288);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000008:
        m_states[8] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavPositioningAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue184(m_292);
            sendAttribute(target, message);
        }
        break;
    }
}
