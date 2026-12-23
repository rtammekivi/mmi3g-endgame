/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavLocationInputData.h"
#include "CSNCNavStubMessage.h"

class CSNCNavLocationInputAttributes : public CSNCNavLocationInputData {
public:
    CSNCNavLocationInputAttributes();

    void setValue0(const int &value) { m_0 = value; }
    void setValue4(const CNavValue81d7c70 &value) { m_4 = value; }
};

struct SNCNavLocationInputAttributeMessage {
    char m_header[56];
    CSNCNavLocationInputAttributes m_data;
};

class CSNCNavLocationInputStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e55b4c");

private:
    enum { VALID = 2 };

    SNCNavLocationInputAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e5510c");

    char m_32[76];
    int m_108;
    CNavValue81d7c70 m_112;
    int m_states[2];
};

void CSNCNavLocationInputStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavLocationInputAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavLocationInputAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue4(m_112);
            sendAttribute(target, message);
        }
        break;
    }
}
