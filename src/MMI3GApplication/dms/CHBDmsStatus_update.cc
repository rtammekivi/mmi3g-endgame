/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CHBDmsError {
    CHBDmsError &operator=(const CHBDmsError &other) __asm__("FUN_08330018");

    int m_code;
    void *m_text;
};

enum { ATTRIBUTE_STATUS = 0xc0000000 };

struct CHBStubClient;

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");

    int m_0[9];
};

struct CHBDmsStatusMessage {
    int m_0[14];
    CHBDmsError m_status;
};

class CHBDmsStub {
public:
    void setStatus(const CHBDmsError &status) __asm__("FUN_08330970");
    void sendAttribute(unsigned id) __asm__("FUN_083308ec");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void sendMessage(int client, CHBDmsStatusMessage *message) __asm__("FUN_0806ed8c");
    CHBDmsStatusMessage *createMessage(const CHBStubClient &client) __asm__("FUN_08330534");

    int m_0[4];
    CHBStubClientList m_clients;
    int m_52[14];
    CHBDmsError m_status;
    int m_statusState;
};

void CHBDmsStub::setStatus(const CHBDmsError &status)
{
    m_status = status;
    sendAttribute(ATTRIBUTE_STATUS);
}

void CHBDmsStub::sendAttribute(unsigned id)
{
    if (id == ATTRIBUTE_STATUS) {
        m_statusState = 2;
        int client = findClient(id);
        if (client >= 0) {
            CHBDmsStatusMessage *message = createMessage(m_clients.at(client));
            message->m_status = m_status;
            sendMessage(client, message);
        }
    }
}
