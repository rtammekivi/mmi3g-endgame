/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavRouteGuidanceData.h"
#include "CSNCNavStubMessage.h"

class CSNCNavRouteGuidanceAttributes : public CSNCNavRouteGuidanceData {
public:
    CSNCNavRouteGuidanceAttributes();

    void setValue0(const CNavValue81cfb9c &value) { m_0 = value; }
    void setValue12(const CHBString &value) { m_12 = value; }
    void setValue16(const CHBString &value) { m_16 = value; }
    void setValue20(const CHBString &value) { m_20 = value; }
    void setValue24(const CHBString &value) { m_24 = value; }
    void setValue28(const CHBByteBuffer &value) { m_28 = value; }
    void setValue52(const CHBByteBuffer &value) { m_52 = value; }
    void setValue76(const CNavValue81cfeb8 &value) { m_76 = value; }
    void setValue104(const CNavValue81cfbfe &value) { m_104 = value; }
    void setValue108(const CNavValue8e33658 &value) { m_108 = value; }
    void setValue196(const CNavValue81cfcbc &value) { m_196 = value; }
    void setValue248(const unsigned short &value) { m_248 = value; }
    void setValue250(const unsigned char &value) { m_250 = value; }
    void setValue252(const int &value) { m_252 = value; }
    void setValue256(const unsigned char &value) { m_256 = value; }
    void setValue258(const CNavValue81cfd48 &value) { m_258 = value; }
    void setValue264(const CNavValue81cfdb2 &value) { m_264 = value; }
    void setValue276(const CNavValue81cfe28 &value) { m_276 = value; }
    void setValue304(const CHBString &value) { m_304 = value; }
    void setValue308(const CNavValue81cff18 &value) { m_308 = value; }
    void setValue324(const CHBByteBuffer &value) { m_324 = value; }
};

struct SNCNavRouteGuidanceAttributeMessage {
    char m_header[56];
    CSNCNavRouteGuidanceAttributes m_data;
};

class CSNCNavRouteGuidanceStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e512dc");

private:
    enum { VALID = 2 };

    SNCNavRouteGuidanceAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e50e7c");

    char m_32[76];
    CNavValue81cfb9c m_108;
    CHBString m_120;
    CHBString m_124;
    CHBString m_128;
    CHBString m_132;
    CHBByteBuffer m_136;
    CHBByteBuffer m_160;
    CNavValue81cfeb8 m_184;
    CNavValue81cfbfe m_212;
    CNavValue8e33658 m_216;
    CNavValue81cfcbc m_304;
    unsigned short m_356;
    unsigned char m_358;
    int m_360;
    unsigned char m_364;
    char m_pad365[1];
    CNavValue81cfd48 m_366;
    CNavValue81cfdb2 m_372;
    CNavValue81cfe28 m_384;
    CHBString m_412;
    CNavValue81cff18 m_416;
    CHBByteBuffer m_432;
    int m_states[21];
};

void CSNCNavRouteGuidanceStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue12(m_120);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue16(m_124);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000003:
        m_states[3] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue20(m_128);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000004:
        m_states[4] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue24(m_132);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000005:
        m_states[5] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue28(m_136);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000006:
        m_states[6] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue52(m_160);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000012:
        m_states[7] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue76(m_184);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000007:
        m_states[8] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue104(m_212);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000008:
        m_states[9] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue108(m_216);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000009:
        m_states[10] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue196(m_304);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000a:
        m_states[11] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue248(m_356);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000b:
        m_states[12] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue250(m_358);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000c:
        m_states[13] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue252(m_360);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000d:
        m_states[14] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue256(m_364);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000e:
        m_states[15] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue258(m_366);
            sendAttribute(target, message);
        }
        break;
    case 0xc000000f:
        m_states[16] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue264(m_372);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000010:
        m_states[17] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue276(m_384);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000011:
        m_states[18] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue304(m_412);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000013:
        m_states[19] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue308(m_416);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000014:
        m_states[20] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteGuidanceAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue324(m_432);
            sendAttribute(target, message);
        }
        break;
    }
}
