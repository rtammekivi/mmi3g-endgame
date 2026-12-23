/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavSpeechOutputData.h"
#include "CSNCNavStubMessage.h"

class CSNCNavSpeechOutputAttributes : public CSNCNavSpeechOutputData {
public:
    CSNCNavSpeechOutputAttributes();

    void setValue0(const CNavValue8e3b8ac &value) { m_0 = value; }
    void setValue48(const unsigned char &value) { m_48 = value; }
    void setValue52(const CNavValue81da55c &value) { m_52 = value; }
};

struct SNCNavSpeechOutputAttributeMessage {
    char m_header[56];
    CSNCNavSpeechOutputAttributes m_data;
};

class CSNCNavSpeechOutputStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e503dc");

private:
    enum { VALID = 2 };

    SNCNavSpeechOutputAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e4fd64");

    char m_32[76];
    CNavValue8e3b8ac m_108;
    unsigned char m_156;
    char m_pad157[3];
    CNavValue81da55c m_160;
    int m_states[3];
};

void CSNCNavSpeechOutputStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavSpeechOutputAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavSpeechOutputAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue48(m_156);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavSpeechOutputAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue52(m_160);
            sendAttribute(target, message);
        }
        break;
    }
}
