/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");

    int m_0;
};

struct MapEngineeringAttributes {
    unsigned short m_attribute0;
    unsigned short m_attribute1;
    unsigned short m_attribute2;
    unsigned short m_attribute3;
    unsigned short m_attribute4;
    int m_attribute5;
};

struct MapEngineeringStubMessage {
    MapEngineeringAttributes &attributes() { return m_attributes; }

    char m_0[56];
    MapEngineeringAttributes m_attributes;
};

class CSPHMapEngineeringStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0905ff9c");

private:
    enum { Valid = 2 };

    int findClient(unsigned id) __asm__("FUN_0806ee48");
    MapEngineeringStubMessage *createMessage(CHBStubClient &client) __asm__("FUN_0905ff5c");
    void send(int client, MapEngineeringStubMessage *message) __asm__("FUN_0806ed8c");
    const unsigned short &attribute0() const { return m_attributes.m_attribute0; }
    const unsigned short &attribute1() const { return m_attributes.m_attribute1; }
    const unsigned short &attribute2() const { return m_attributes.m_attribute2; }
    const unsigned short &attribute3() const { return m_attributes.m_attribute3; }
    const unsigned short &attribute4() const { return m_attributes.m_attribute4; }
    const int &attribute5() const { return m_attributes.m_attribute5; }

    char m_0[16];
    CHBStubClientList m_clients;
    char m_20[88];
    MapEngineeringAttributes m_attributes;
    int m_states[6];
};

void CSPHMapEngineeringStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_states[0] = Valid;
        client = findClient(id);
        if (client >= 0) {
            MapEngineeringStubMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_attribute0 = attribute0();
            send(client, message);
        }
        break;
    }
    case 0xc0000001: {
        m_states[1] = Valid;
        client = findClient(id);
        if (client >= 0) {
            MapEngineeringStubMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_attribute1 = attribute1();
            send(client, message);
        }
        break;
    }
    case 0xc0000002: {
        m_states[2] = Valid;
        client = findClient(id);
        if (client >= 0) {
            MapEngineeringStubMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_attribute2 = attribute2();
            send(client, message);
        }
        break;
    }
    case 0xc0000003: {
        m_states[3] = Valid;
        client = findClient(id);
        if (client >= 0) {
            MapEngineeringStubMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_attribute3 = attribute3();
            send(client, message);
        }
        break;
    }
    case 0xc0000004: {
        m_states[4] = Valid;
        client = findClient(id);
        if (client >= 0) {
            MapEngineeringStubMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_attribute4 = attribute4();
            send(client, message);
        }
        break;
    }
    case 0xc0000005: {
        m_states[5] = Valid;
        client = findClient(id);
        if (client >= 0) {
            MapEngineeringStubMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_attribute5 = attribute5();
            send(client, message);
        }
        break;
    }
    }
}
