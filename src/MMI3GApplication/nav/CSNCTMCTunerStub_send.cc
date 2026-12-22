/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

class CTMCFilterSettings {
public:
    CTMCFilterSettings &operator=(const CTMCFilterSettings &other) __asm__("FUN_081b29ec");

private:
    int m_0[10];
};

class CTMCSourceSettings {
public:
    CTMCSourceSettings &operator=(const CTMCSourceSettings &other) __asm__("FUN_081b2aec");

private:
    int m_0[15];
};

class CHBByteBuffer {
public:
    CHBByteBuffer &operator=(const CHBByteBuffer &other) __asm__("FUN_0807d6b4");

private:
    int m_0[6];
};

struct CSNCTMCTunerAttributes {
    int m_state;
    CTMCFilterSettings m_filter;
    CTMCSourceSettings m_source;
    CHBByteBuffer m_data;
    int m_settings;
    unsigned short m_status;
};

class CSNCTMCTunerMessage {
public:
    CSNCTMCTunerAttributes &attributes() { return m_attributes; }

private:
    char m_0[56];
    CSNCTMCTunerAttributes m_attributes;
};

class CSNCTMCTunerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_081b2b2c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CSNCTMCTunerMessage *createMessage(CHBStubClient &client) __asm__("FUN_081b2730");
    void send(int client, CSNCTMCTunerMessage *message) __asm__("FUN_0806ed8c");
    const int &state() const { return m_attributes.m_state; }
    const CTMCFilterSettings &filter() const { return m_attributes.m_filter; }
    const CTMCSourceSettings &source() const { return m_attributes.m_source; }
    const CHBByteBuffer &data() const { return m_attributes.m_data; }
    const int &settings() const { return m_attributes.m_settings; }
    const unsigned short &status() const { return m_attributes.m_status; }

    char m_0[16];
    CHBStubClientList m_clients;
    char m_20[88];
    CSNCTMCTunerAttributes m_attributes;
    int m_states[6];
};

void CSNCTMCTunerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000: {
        m_states[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSNCTMCTunerMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_state = state();
            send(client, message);
        }
        break;
    }
    case 0xc0000001: {
        m_states[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSNCTMCTunerMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_filter = filter();
            send(client, message);
        }
        break;
    }
    case 0xc0000002: {
        m_states[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSNCTMCTunerMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_source = source();
            send(client, message);
        }
        break;
    }
    case 0xc0000003: {
        m_states[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSNCTMCTunerMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_data = data();
            send(client, message);
        }
        break;
    }
    case 0xc0000004: {
        m_states[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSNCTMCTunerMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_settings = settings();
            send(client, message);
        }
        break;
    }
    case 0xc0000005: {
        m_states[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CSNCTMCTunerMessage *message = createMessage(m_clients.at(client));
            message->attributes().m_status = status();
            send(client, message);
        }
        break;
    }
    }
}
