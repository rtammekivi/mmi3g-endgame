/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CarSuspensionControlStubValueA {
    CarSuspensionControlStubValueA &operator=(const CarSuspensionControlStubValueA &other) __asm__("FUN_0916680c");
    int m_0[12];
};

struct CarSuspensionControlStubValueB {
    CarSuspensionControlStubValueB &operator=(const CarSuspensionControlStubValueB &other) __asm__("FUN_09166916");
    int m_0[15];
};

struct CarSuspensionControlStubAttributes {
    CarSuspensionControlStubValueA m_0;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    CarSuspensionControlStubValueB m_92;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
};

struct CarSuspensionControlStubMsg {
    char m_0[56];
    CarSuspensionControlStubAttributes m_56;
    CarSuspensionControlStubAttributes &attributes() { return m_56; }
};

class CSPHCarSuspensionControlStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_09163cc4");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    CarSuspensionControlStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_09163c84");
    void send(int client, CarSuspensionControlStubMsg *msg) __asm__("FUN_0806ed8c");
    const CarSuspensionControlStubValueA &v0() const { return m_108.m_0; }
    const int &v48() const { return m_108.m_48; }
    const int &v52() const { return m_108.m_52; }
    const int &v56() const { return m_108.m_56; }
    const int &v60() const { return m_108.m_60; }
    const int &v64() const { return m_108.m_64; }
    const int &v68() const { return m_108.m_68; }
    const int &v72() const { return m_108.m_72; }
    const int &v76() const { return m_108.m_76; }
    const int &v80() const { return m_108.m_80; }
    const int &v84() const { return m_108.m_84; }
    const int &v88() const { return m_108.m_88; }
    const CarSuspensionControlStubValueB &v92() const { return m_108.m_92; }
    const int &v152() const { return m_108.m_152; }
    const int &v156() const { return m_108.m_156; }
    const int &v160() const { return m_108.m_160; }
    const int &v164() const { return m_108.m_164; }
    const int &v168() const { return m_108.m_168; }
    const int &v172() const { return m_108.m_172; }
    const int &v176() const { return m_108.m_176; }
    const int &v180() const { return m_108.m_180; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    CarSuspensionControlStubAttributes m_108;
    int m_292[21];
};

void CSPHCarSuspensionControlStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc0000000:
        m_292[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_292[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_48 = v48();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_292[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_52 = v52();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_292[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_56 = v56();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_292[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_292[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_64 = v64();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_292[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_68 = v68();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_292[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_72 = v72();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_292[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_76 = v76();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_292[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_80 = v80();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_292[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_84 = v84();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_292[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_88 = v88();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_292[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_92 = v92();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_292[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_152 = v152();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_292[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_292[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_160 = v160();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_292[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_164 = v164();
            send(client, msg);
        }
        break;
    case 0xc000000b:
        m_292[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_168 = v168();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_292[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_172 = v172();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_292[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_292[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            CarSuspensionControlStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    }
}
