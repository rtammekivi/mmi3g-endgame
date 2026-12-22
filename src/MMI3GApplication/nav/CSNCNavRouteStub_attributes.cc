/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavRouteData.h"
#include "CSNCNavStubMessage.h"

class CSNCNavRouteAttributes : public CSNCNavRouteData {
public:
    CSNCNavRouteAttributes();

    void setValue0(const CNavValue81d2a6c &value) { m_0 = value; }
    void setValue16(const unsigned char &value) { m_16 = value; }
    void setValue20(const CNavValue81d2bc8 &value) { m_20 = value; }
};

struct SNCNavRouteAttributeMessage {
    char m_header[56];
    CSNCNavRouteAttributes m_data;
};

class CSNCNavRouteStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e537f8");

private:
    enum { VALID = 2 };

    SNCNavRouteAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e52a54");

    char m_32[76];
    CNavValue81d2a6c m_108;
    unsigned char m_124;
    char m_pad125[3];
    CNavValue81d2bc8 m_128;
    int m_states[3];
};

void CSNCNavRouteStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue16(m_124);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavRouteAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue20(m_128);
            sendAttribute(target, message);
        }
        break;
    }
}
