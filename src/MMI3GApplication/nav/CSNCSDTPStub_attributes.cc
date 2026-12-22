/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavStubMessage.h"

class CSDTPServiceMapping {
public:
    CSDTPServiceMapping &operator=(const CSDTPServiceMapping &other) __asm__("FUN_08e4af84");

private:
    int m_0[2];
};

class CSDTPDataPacket {
public:
    CSDTPDataPacket &operator=(const CSDTPDataPacket &other) __asm__("FUN_08e4afe8");

private:
    int m_0[7];
};

class CSNCSDTPData {
public:
    int m_0;
    CSDTPServiceMapping m_4;
    CSDTPDataPacket m_12;
};

class CSNCSDTPAttributes : public CSNCSDTPData {
public:
    void setValue0(const int &value) { m_0 = value; }
    void setValue4(const CSDTPServiceMapping &value) { m_4 = value; }
    void setValue12(const CSDTPDataPacket &value) { m_12 = value; }
};

struct SNCSDTPAttributeMessage {
    char m_header[56];
    CSNCSDTPAttributes m_data;
};

class CSNCSDTPStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e4b62c");

private:
    enum { VALID = 2 };

    SNCSDTPAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e4b2f0");

    char m_32[76];
    int m_108;
    CSDTPServiceMapping m_112;
    CSDTPDataPacket m_120;
    int m_states[3];
};

void CSNCSDTPStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCSDTPAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCSDTPAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue4(m_112);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCSDTPAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue12(m_120);
            sendAttribute(target, message);
        }
        break;
    }
}
