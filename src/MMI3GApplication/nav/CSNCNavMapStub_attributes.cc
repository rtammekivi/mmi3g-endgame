/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CSNCNavStubMessage.h"

class CMapManeuverPosition {
public:
    CMapManeuverPosition &operator=(const CMapManeuverPosition &other) __asm__("FUN_08e4af84");

private:
    int m_0[2];
};

class CMapManeuverAnnouncements {
public:
    CMapManeuverAnnouncements &operator=(const CMapManeuverAnnouncements &other) __asm__("FUN_08e4afe8");

private:
    int m_0[7];
};

class CSNCNavMapData {
public:
    int m_0;
    CMapManeuverPosition m_4;
    CMapManeuverAnnouncements m_12;
};

class CSNCNavMapAttributes : public CSNCNavMapData {
public:
    void setValue0(const int &value) { m_0 = value; }
    void setValue4(const CMapManeuverPosition &value) { m_4 = value; }
    void setValue12(const CMapManeuverAnnouncements &value) { m_12 = value; }
};

struct SNCNavMapAttributeMessage {
    char m_header[56];
    CSNCNavMapAttributes m_data;
};

class CSNCNavMapStub : public CSNCNavStubBase {
public:
    void notify(unsigned id) __asm__("FUN_08e4b62c");

private:
    enum { VALID = 2 };

    SNCNavMapAttributeMessage *createMessage(const SNavStubClient &client) __asm__("FUN_08e4b2f0");

    char m_32[76];
    int m_108;
    CMapManeuverPosition m_112;
    CMapManeuverAnnouncements m_120;
    int m_states[3];
};

void CSNCNavMapStub::notify(unsigned id)
{
    int target;
    switch (id) {
    case 0xc0000000:
        m_states[0] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavMapAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue0(m_108);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000001:
        m_states[1] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavMapAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue4(m_112);
            sendAttribute(target, message);
        }
        break;
    case 0xc0000002:
        m_states[2] = VALID;
        target = findClient(id);
        if (target >= 0) {
            SNCNavMapAttributeMessage *message = createMessage(m_clients.at(target));
            message->m_data.setValue12(m_120);
            sendAttribute(target, message);
        }
        break;
    }
}
