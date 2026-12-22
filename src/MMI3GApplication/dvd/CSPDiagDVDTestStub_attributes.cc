/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct CDVDTestAttributes {
    unsigned short m_status;
    int m_minRate;
    int m_maxRate;
    int m_averageRate;
    unsigned short m_defectBlocks;
    unsigned short m_countBlocks;
    int m_error;
    unsigned short m_progress;
};

struct CDVDTestAttributeMessage {
    CDVDTestAttributes &attributes() { return m_attributes; }

    int m_0[14];
    CDVDTestAttributes m_attributes;
};

struct CDVDTestClient {
    int m_0[4];
};

struct CDVDTestClientList {
    CDVDTestClient &at(int index) __asm__("FUN_08060c80");
    int m_0[23];
};

class CSPDiagDVDTestStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_085f1708");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CDVDTestAttributeMessage *createMessage(CDVDTestClient &client) __asm__("FUN_085f15b0");
    void send(int client, CDVDTestAttributeMessage *message) __asm__("FUN_0806ed8c");
    const unsigned short &getStatus() const { return m_attributes.m_status; }
    const int &getMinRate() const { return m_attributes.m_minRate; }
    const int &getMaxRate() const { return m_attributes.m_maxRate; }
    const int &getAverageRate() const { return m_attributes.m_averageRate; }
    const unsigned short &getDefectBlocks() const { return m_attributes.m_defectBlocks; }
    const unsigned short &getCountBlocks() const { return m_attributes.m_countBlocks; }
    const int &getError() const { return m_attributes.m_error; }
    const unsigned short &getProgress() const { return m_attributes.m_progress; }

    int m_0[4];
    CDVDTestClientList m_clients;
    CDVDTestAttributes m_attributes;
    int m_attributeStates[8];
};

void CSPDiagDVDTestStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_attributeStates[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CDVDTestAttributeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_status = getStatus();
            send(client, message);
        }
        break;
    }
    case 0xc0000001: {
        m_attributeStates[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CDVDTestAttributeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_minRate = getMinRate();
            send(client, message);
        }
        break;
    }
    case 0xc0000002: {
        m_attributeStates[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CDVDTestAttributeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_maxRate = getMaxRate();
            send(client, message);
        }
        break;
    }
    case 0xc0000003: {
        m_attributeStates[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CDVDTestAttributeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_averageRate = getAverageRate();
            send(client, message);
        }
        break;
    }
    case 0xc0000004: {
        m_attributeStates[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CDVDTestAttributeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_defectBlocks = getDefectBlocks();
            send(client, message);
        }
        break;
    }
    case 0xc0000005: {
        m_attributeStates[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CDVDTestAttributeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_countBlocks = getCountBlocks();
            send(client, message);
        }
        break;
    }
    case 0xc0000006: {
        m_attributeStates[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CDVDTestAttributeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_error = getError();
            send(client, message);
        }
        break;
    }
    case 0xc0000007: {
        m_attributeStates[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CDVDTestAttributeMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_progress = getProgress();
            send(client, message);
        }
        break;
    }
    }
}
