/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBNamePairMsgnwEj=0x0807e738 _ZN14CHBNamePairMsgC1ERKiij=0x08721f20 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBNamePairMsg {
    CHBNamePairMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    char m_0[44];
    int m_44;
    char m_48[208];
};

class CHBPhonebookStub {
public:
    void sendError(unsigned id, const int &error) __asm__("FUN_0871fd2c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CHBNamePairMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[92];
    int m_112[1];
};

void CHBPhonebookStub::sendError(unsigned id, const int &error)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000000:
        m_112[0] = 1;
        kind = 515;
        break;
    case 0x80000000:
        kind = 513;
        break;
    case 0x80000001:
        kind = 513;
        break;
    case 0x80000002:
        kind = 513;
        break;
    case 0x8000000a:
        kind = 513;
        break;
    case 0x80000003:
        kind = 513;
        break;
    case 0x80000004:
        kind = 513;
        break;
    case 0x80000005:
        kind = 513;
        break;
    case 0x80000006:
        kind = 513;
        break;
    case 0x80000007:
        kind = 513;
        break;
    case 0x80000008:
        kind = 513;
        break;
    case 0x80000009:
        kind = 513;
        break;
    case 0x8000000b:
        kind = 513;
        break;
    case 0xb:
        request = 0x80000000;
        kind = 516;
        break;
    case 0x1:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x2:
        request = 0x80000002;
        kind = 516;
        break;
    case 0x4:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x5:
        request = 0x80000004;
        kind = 516;
        break;
    case 0x6:
        request = 0x80000005;
        kind = 516;
        break;
    case 0x7:
        request = 0x80000006;
        kind = 516;
        break;
    case 0x8:
        request = 0x80000007;
        kind = 516;
        break;
    case 0xc:
        request = 0x80000007;
        kind = 516;
        break;
    case 0xd:
        request = 0x80000009;
        kind = 516;
        break;
    case 0xe:
        request = 0x8000000a;
        kind = 516;
        break;
    case 0x9:
        request = 0x80000008;
        kind = 516;
        break;
    case 0xf:
        request = 0x8000000b;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        CHBNamePairMsg *msg = new CHBNamePairMsg(m_16.at(client).m_8, kind, id);
        msg->m_44 = error;
        send(client, msg);
    }
}
