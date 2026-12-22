/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 memcpy=0x08049910 */
#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct AMFMTunerEngineeringStubValueA {
    AMFMTunerEngineeringStubValueA &operator=(const AMFMTunerEngineeringStubValueA &other) __asm__("FUN_09074994");
    int m_0[4];
};

struct AMFMTunerEngineeringStubValueB {
    AMFMTunerEngineeringStubValueB &operator=(const AMFMTunerEngineeringStubValueB &other) __asm__("FUN_09074b7c");
    int m_0[4];
};

struct AMFMTunerEngineeringStubValueC {
    AMFMTunerEngineeringStubValueC &operator=(const AMFMTunerEngineeringStubValueC &other) __asm__("FUN_09075076");
    int m_0[4];
};

struct AMFMTunerEngineeringStubValueD {
    AMFMTunerEngineeringStubValueD &operator=(const AMFMTunerEngineeringStubValueD &other) __asm__("FUN_09074cdc");
    int m_0[7];
};

struct AMFMTunerEngineeringStubValueE {
    AMFMTunerEngineeringStubValueE &operator=(const AMFMTunerEngineeringStubValueE &other) __asm__("FUN_09074f9e");
    int m_0[10];
};

struct AMFMTunerEngineeringStubValueF {
    AMFMTunerEngineeringStubValueF &operator=(const AMFMTunerEngineeringStubValueF &other) __asm__("FUN_09074db0");
    int m_0[3];
};

struct AMFMTunerEngineeringStubRecord12 {
    int m_0[3];
};

struct AMFMTunerEngineeringStubRecord44 {
    int m_0[11];
};

struct AMFMTunerEngineeringStubRecord11 {
    char m_0[11];
};

struct AMFMTunerEngineeringStubRecord28 {
    int m_0[7];
};

struct AMFMTunerEngineeringStubRecord40 {
    int m_0[10];
};

struct AMFMTunerEngineeringStubAttributes {
    int m_0;
    AMFMTunerEngineeringStubRecord12 m_4;
    AMFMTunerEngineeringStubRecord44 m_16;
    AMFMTunerEngineeringStubRecord11 m_60;
    AMFMTunerEngineeringStubRecord28 m_72;
    AMFMTunerEngineeringStubRecord40 m_100;
    AMFMTunerEngineeringStubValueA m_140;
    int m_156;
    AMFMTunerEngineeringStubValueB m_160;
    int m_176;
    int m_180;
    CHBString m_184;
    signed char m_188;
    int m_192;
    int m_196;
    AMFMTunerEngineeringStubValueC m_200;
    signed char m_216;
    AMFMTunerEngineeringStubValueD m_220;
    CHBString m_248;
    AMFMTunerEngineeringStubValueE m_252;
    AMFMTunerEngineeringStubValueF m_292;
    int m_304;
    int m_308;
};

struct AMFMTunerEngineeringStubMsg {
    char m_0[56];
    AMFMTunerEngineeringStubAttributes m_56;
    AMFMTunerEngineeringStubAttributes &attributes() { return m_56; }
};

class CSPHAMFMTunerEngineeringStub {
public:
    void sendAttribute(unsigned id) __asm__("FUN_0912de24");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    AMFMTunerEngineeringStubMsg *createMessage(CHBStubClient &client) __asm__("FUN_0912dde4");
    void send(int client, AMFMTunerEngineeringStubMsg *msg) __asm__("FUN_0806ed8c");
    const int &v0() const { return m_108.m_0; }
    const AMFMTunerEngineeringStubRecord12 &v4() const { return m_108.m_4; }
    const AMFMTunerEngineeringStubRecord44 &v16() const { return m_108.m_16; }
    const AMFMTunerEngineeringStubRecord11 &v60() const { return m_108.m_60; }
    const AMFMTunerEngineeringStubRecord28 &v72() const { return m_108.m_72; }
    const AMFMTunerEngineeringStubRecord40 &v100() const { return m_108.m_100; }
    const AMFMTunerEngineeringStubValueA &v140() const { return m_108.m_140; }
    const int &v156() const { return m_108.m_156; }
    const AMFMTunerEngineeringStubValueB &v160() const { return m_108.m_160; }
    const int &v176() const { return m_108.m_176; }
    const int &v180() const { return m_108.m_180; }
    const CHBString &v184() const { return m_108.m_184; }
    const signed char &v188() const { return m_108.m_188; }
    const int &v192() const { return m_108.m_192; }
    const int &v196() const { return m_108.m_196; }
    const AMFMTunerEngineeringStubValueC &v200() const { return m_108.m_200; }
    const signed char &v216() const { return m_108.m_216; }
    const AMFMTunerEngineeringStubValueD &v220() const { return m_108.m_220; }
    const CHBString &v248() const { return m_108.m_248; }
    const AMFMTunerEngineeringStubValueE &v252() const { return m_108.m_252; }
    const AMFMTunerEngineeringStubValueF &v292() const { return m_108.m_292; }
    const int &v304() const { return m_108.m_304; }
    const int &v308() const { return m_108.m_308; }

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[88];
    AMFMTunerEngineeringStubAttributes m_108;
    int m_420[23];
};

void CSPHAMFMTunerEngineeringStub::sendAttribute(unsigned id)
{
    int client;
    switch (id) {
    case 0xc000000b:
        m_420[0] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_0 = v0();
            send(client, msg);
        }
        break;
    case 0xc0000005:
        m_420[1] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_4 = v4();
            send(client, msg);
        }
        break;
    case 0xc0000006:
        m_420[2] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_16 = v16();
            send(client, msg);
        }
        break;
    case 0xc0000007:
        m_420[3] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_60 = v60();
            send(client, msg);
        }
        break;
    case 0xc0000008:
        m_420[4] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_72 = v72();
            send(client, msg);
        }
        break;
    case 0xc0000009:
        m_420[5] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_100 = v100();
            send(client, msg);
        }
        break;
    case 0xc000000a:
        m_420[6] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_140 = v140();
            send(client, msg);
        }
        break;
    case 0xc000000c:
        m_420[7] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_156 = v156();
            send(client, msg);
        }
        break;
    case 0xc000000d:
        m_420[8] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_160 = v160();
            send(client, msg);
        }
        break;
    case 0xc000000e:
        m_420[9] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_176 = v176();
            send(client, msg);
        }
        break;
    case 0xc0000000:
        m_420[10] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_180 = v180();
            send(client, msg);
        }
        break;
    case 0xc0000001:
        m_420[11] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_184 = v184();
            send(client, msg);
        }
        break;
    case 0xc0000002:
        m_420[12] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_188 = v188();
            send(client, msg);
        }
        break;
    case 0xc0000003:
        m_420[13] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_192 = v192();
            send(client, msg);
        }
        break;
    case 0xc0000004:
        m_420[14] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_196 = v196();
            send(client, msg);
        }
        break;
    case 0xc000000f:
        m_420[15] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_200 = v200();
            send(client, msg);
        }
        break;
    case 0xc0000010:
        m_420[16] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_216 = v216();
            send(client, msg);
        }
        break;
    case 0xc0000011:
        m_420[17] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_220 = v220();
            send(client, msg);
        }
        break;
    case 0xc0000012:
        m_420[18] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_248 = v248();
            send(client, msg);
        }
        break;
    case 0xc0000013:
        m_420[19] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_252 = v252();
            send(client, msg);
        }
        break;
    case 0xc0000014:
        m_420[20] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_292 = v292();
            send(client, msg);
        }
        break;
    case 0xc0000015:
        m_420[21] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_304 = v304();
            send(client, msg);
        }
        break;
    case 0xc0000016:
        m_420[22] = 2;
        client = findClient(id);
        if (client >= 0) {
            AMFMTunerEngineeringStubMsg *msg = createMessage(m_16.at(client));
            msg->attributes().m_308 = v308();
            send(client, msg);
        }
        break;
    }
}
