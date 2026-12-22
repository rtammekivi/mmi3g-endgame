/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct AMFMTunerStubValueA {
    AMFMTunerStubValueA &operator=(const AMFMTunerStubValueA &other) __asm__("FUN_090734c4");
    int m_0[4];
};

struct AMFMTunerStubValueB {
    AMFMTunerStubValueB &operator=(const AMFMTunerStubValueB &other) __asm__("FUN_0912aacc");
    int m_0[7];
};

struct AMFMTunerStubValueC {
    AMFMTunerStubValueC &operator=(const AMFMTunerStubValueC &other) __asm__("FUN_0912ae90");
    int m_0[8];
};

struct AMFMTunerStubValueD {
    AMFMTunerStubValueD &operator=(const AMFMTunerStubValueD &other) __asm__("FUN_090737f4");
    int m_0[2];
};

struct CHBLogDevInfo {
    CHBLogDevInfo &operator=(const CHBLogDevInfo &other) __asm__("FUN_0808ab5c");
    int m_0[4];
};

struct AMFMTunerStubValueE {
    AMFMTunerStubValueE &operator=(const AMFMTunerStubValueE &other) __asm__("FUN_09073b14");
    int m_0[7];
};

struct AMFMTunerStubValueF {
    AMFMTunerStubValueF &operator=(const AMFMTunerStubValueF &other) __asm__("FUN_09073eb0");
    int m_0[15];
};

struct AMFMTunerStubAttributes {
    AMFMTunerStubValueA m_0;
    AMFMTunerStubValueB m_16;
    CHBLogDevInfo m_44;
    CHBLogDevInfo m_60;
    AMFMTunerStubValueC m_76;
    AMFMTunerStubValueD m_108;
    int m_116;
    int m_120;
    short m_124;
    int m_128;
    int m_132;
    AMFMTunerStubValueE m_136;
    AMFMTunerStubValueF m_164;
};

struct AMFMTunerStubMsg {
    char m_0[56];
    AMFMTunerStubAttributes m_56;
    AMFMTunerStubAttributes &attributes() { return m_56; }
};

class CSPHAMFMTunerStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0912aed0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    AMFMTunerStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0912a654");
    void send(int client, AMFMTunerStubMsg *msg) __asm__("FUN_0806ed8c");
    const AMFMTunerStubValueA &v0() const { return m_108.m_0; }
    const AMFMTunerStubValueB &v16() const { return m_108.m_16; }
    const CHBLogDevInfo &v44() const { return m_108.m_44; }
    const CHBLogDevInfo &v60() const { return m_108.m_60; }
    const AMFMTunerStubValueC &v76() const { return m_108.m_76; }
    const AMFMTunerStubValueD &v108() const { return m_108.m_108; }
    const int &v116() const { return m_108.m_116; }
    const int &v120() const { return m_108.m_120; }
    const short &v124() const { return m_108.m_124; }
    const int &v128() const { return m_108.m_128; }
    const int &v132() const { return m_108.m_132; }
    const AMFMTunerStubValueE &v136() const { return m_108.m_136; }
    const AMFMTunerStubValueF &v164() const { return m_108.m_164; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    AMFMTunerStubAttributes m_108;
    int m_332[13];
};

void CSPHAMFMTunerStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_332[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_332[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_332[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_44 = v44();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_332[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_332[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_332[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_108 = v108();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_332[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_116 = v116();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_332[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_120 = v120();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_332[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_124 = v124();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_332[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_128 = v128();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_332[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_132 = v132();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_332[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_136 = v136();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_332[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    }
}
