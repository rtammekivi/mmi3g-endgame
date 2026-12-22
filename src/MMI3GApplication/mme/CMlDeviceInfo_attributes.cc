/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct CMlDeviceState {
    CMlDeviceState &operator=(const CMlDeviceState &state) __asm__("FUN_085f8558");
    int m_0[5];
};

struct CMlDeviceSource {
    CMlDeviceSource &operator=(const CMlDeviceSource &source) __asm__("FUN_085f862c");
    int m_0[5];
};

struct CMlAttributeMessage {
    int m_0[14];
    CMlDeviceState m_state;
    CMlDeviceSource m_source;
};

struct CMlClient {
    int m_0[4];
};

struct CMlClientList {
    CMlClient &at(int index) __asm__("FUN_08060c80");
    int m_0[23];
};

class CMlDeviceInfo {
public:
    void sendAttribute(unsigned id) __asm__("FUN_085f866c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CMlAttributeMessage *createMessage(CMlClient &client) __asm__("FUN_085f7d10");
    void send(int client, CMlAttributeMessage *message) __asm__("FUN_0806ed8c");

    int m_0[4];
    CMlClientList m_clients;
    CMlDeviceState m_state;
    CMlDeviceSource m_source;
    int m_attributeStates[2];
};

void CMlDeviceInfo::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_attributeStates[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CMlAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_state = m_state;
            send(client, message);
        }
        break;
    }
    case 0xc0000001: {
        m_attributeStates[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CMlAttributeMessage *message = createMessage(m_clients.at(client));
            message->m_source = m_source;
            send(client, message);
        }
        break;
    }
    }
}
