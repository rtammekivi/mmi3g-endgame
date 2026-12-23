/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavStubMessage.h"

class CSNCPowerOnOffData {
public:
    int m_0;
    int m_4;
};

class CSNCPowerOnOffAttributes : public CSNCPowerOnOffData {
public:
    void setValue0(const int &value) { m_0 = value; }
    void setValue4(const int &value) { m_4 = value; }
};

struct SNCPowerOnOffAttributeMessage {
    char m_header[56];
    CSNCPowerOnOffAttributes m_data;
};

class CSNCPowerOnOffStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e4d16c");

private:
    enum { VALID = 2 };

    SNCPowerOnOffAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e4d0a8");

    char m_32[76];
    int m_108;
    int m_112;
    int m_states[2];
};

void CSNCPowerOnOffStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCPowerOnOffAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCPowerOnOffAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue4(m_112);
            sendAttribute(target, message);
        }
        break;
    }
}
