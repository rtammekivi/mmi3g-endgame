/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct InfotainmentRecorderStubValueA {
    InfotainmentRecorderStubValueA &operator=(const InfotainmentRecorderStubValueA &other) __asm__("FUN_081153c4");
    int m_0[4];
};

struct CHBLogDevInfo {
    CHBLogDevInfo &operator=(const CHBLogDevInfo &other) __asm__("FUN_0808ab5c");
    int m_0[4];
};

struct InfotainmentRecorderStubAttributes {
    InfotainmentRecorderStubValueA m_0;
    CHBLogDevInfo m_16;
};

struct InfotainmentRecorderStubMsg {
    char m_0[56];
    InfotainmentRecorderStubAttributes m_56;
    InfotainmentRecorderStubAttributes &attributes() { return m_56; }
};

class CSPHInfotainmentRecorderStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0917ddf0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    InfotainmentRecorderStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0917dca8");
    void send(int client, InfotainmentRecorderStubMsg *msg) __asm__("FUN_0806ed8c");
    const InfotainmentRecorderStubValueA &v0() const { return m_108.m_0; }
    const CHBLogDevInfo &v16() const { return m_108.m_16; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    InfotainmentRecorderStubAttributes m_108;
    int m_140[2];
};

void CSPHInfotainmentRecorderStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_140[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            InfotainmentRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_140[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            InfotainmentRecorderStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    }
}
