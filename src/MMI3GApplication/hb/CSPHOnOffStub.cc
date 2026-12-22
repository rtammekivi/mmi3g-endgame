/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");

    int m_0;
};

struct CSPHOnOffState {
    CSPHOnOffState &operator=(const CSPHOnOffState &other) __asm__("FUN_0876d064");

    int m_0[4];
};

struct CSPHOnOffData {
    CSPHOnOffData &operator=(const CSPHOnOffData &other) __asm__("FUN_08444368");

    int m_0[4];
};

struct CSPHOnOffAttributes {
    CSPHOnOffState m_state;
    CSPHOnOffState m_requestedState;
    int m_reason;
    CSPHOnOffData m_power;
    CSPHOnOffData m_wakeup;
    int m_shutdown;
    int m_standby;
};

struct CSPHOnOffMessage {
    CSPHOnOffAttributes &attributes() { return m_attributes; }

    char m_0[56];
    CSPHOnOffAttributes m_attributes;
};

class CSPHOnOffStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_092179e0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CSPHOnOffMessage *createMessage(CHBStubClient &client) __asm__("FUN_09217824");
    void send(int client, CSPHOnOffMessage *message) __asm__("FUN_0806ed8c");

    const int &reason() const { return m_attributes.m_reason; }
    const int &shutdown() const { return m_attributes.m_shutdown; }
    const int &standby() const { return m_attributes.m_standby; }

    char m_0[16];
    CHBStubClientList m_clients;
    char m_20[88];
    CSPHOnOffAttributes m_attributes;
    int m_validity[7];
};

void CSPHOnOffStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000001:
        m_validity[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPHOnOffMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_state = m_attributes.m_state;
            send(client, message);
        }
        break;
    case 0xc0000000:
        m_validity[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPHOnOffMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_requestedState = m_attributes.m_requestedState;
            send(client, message);
        }
        break;
    case 0xc0000002:
        m_validity[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPHOnOffMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_reason = reason();
            send(client, message);
        }
        break;
    case 0xc0000003:
        m_validity[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPHOnOffMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_power = m_attributes.m_power;
            send(client, message);
        }
        break;
    case 0xc0000004:
        m_validity[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPHOnOffMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_wakeup = m_attributes.m_wakeup;
            send(client, message);
        }
        break;
    case 0xc0000005:
        m_validity[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPHOnOffMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_shutdown = shutdown();
            send(client, message);
        }
        break;
    case 0xc0000006:
        m_validity[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSPHOnOffMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_standby = standby();
            send(client, message);
        }
        break;
    }
}
