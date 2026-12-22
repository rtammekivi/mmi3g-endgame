/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct MediaRecorderDiagnosisStubAttributes {
    int m_0;
    int m_4;
    signed char m_8;
};

struct MediaRecorderDiagnosisStubMsg {
    char m_0[56];
    MediaRecorderDiagnosisStubAttributes m_56;
    MediaRecorderDiagnosisStubAttributes &attributes() { return m_56; }
};

class CSPHMediaRecorderDiagnosisStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_091931a0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    MediaRecorderDiagnosisStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09193160");
    void send(int client, MediaRecorderDiagnosisStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const int &v4() const { return m_108.m_4; }
    const signed char &v8() const { return m_108.m_8; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    MediaRecorderDiagnosisStubAttributes m_108;
    int m_120[3];
};

void CSPHMediaRecorderDiagnosisStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_120[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderDiagnosisStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_120[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderDiagnosisStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_120[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            MediaRecorderDiagnosisStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_8 = v8();
            send(client, msg);
        }
        break;
    }
}
