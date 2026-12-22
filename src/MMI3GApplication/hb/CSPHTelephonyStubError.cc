/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21TelephonyStubReplyMsgnwEj=0x0807e738 _ZN21TelephonyStubReplyMsgC1ERKiij=0x08734524 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct TelephonyStubReplyMsg {
    TelephonyStubReplyMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[148];
};

class CSPHTelephonyStub {
public:
    void sendError(unsigned id) __asm__("FUN_091b2b04");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, TelephonyStubReplyMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[408];
    int m_428[21];
};

void CSPHTelephonyStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0x80000002:
        kind = 513;
        break;
    case 0x80000003:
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
    case 0x8000000a:
        kind = 513;
        break;
    case 0x8000000b:
        kind = 513;
        break;
    case 0x80000011:
        kind = 513;
        break;
    case 0x80000012:
        kind = 513;
        break;
    case 0xc0000000:
        m_428[0] = 1;
        kind = 515;
        break;
    case 0xc0000009:
        m_428[1] = 1;
        kind = 515;
        break;
    case 0xc000000f:
        m_428[2] = 1;
        kind = 515;
        break;
    case 0xc0000001:
        m_428[3] = 1;
        kind = 515;
        break;
    case 0xc000000a:
        m_428[4] = 1;
        kind = 515;
        break;
    case 0xc0000002:
        m_428[5] = 1;
        kind = 515;
        break;
    case 0xc0000004:
        m_428[6] = 1;
        kind = 515;
        break;
    case 0xc000000b:
        m_428[7] = 1;
        kind = 515;
        break;
    case 0xc000000c:
        m_428[8] = 1;
        kind = 515;
        break;
    case 0xc0000007:
        m_428[9] = 1;
        kind = 515;
        break;
    case 0xc0000008:
        m_428[10] = 1;
        kind = 515;
        break;
    case 0xc0000003:
        m_428[11] = 1;
        kind = 515;
        break;
    case 0xc0000005:
        m_428[12] = 1;
        kind = 515;
        break;
    case 0xc0000006:
        m_428[13] = 1;
        kind = 515;
        break;
    case 0xc000000e:
        m_428[14] = 1;
        kind = 515;
        break;
    case 0xc000000d:
        m_428[15] = 1;
        kind = 515;
        break;
    case 0xc0000010:
        m_428[16] = 1;
        kind = 515;
        break;
    case 0xc0000011:
        m_428[17] = 1;
        kind = 515;
        break;
    case 0xc0000012:
        m_428[18] = 1;
        kind = 515;
        break;
    case 0xc0000013:
        m_428[19] = 1;
        kind = 515;
        break;
    case 0xc0000014:
        m_428[20] = 1;
        kind = 515;
        break;
    case 0x80000013:
        kind = 513;
        break;
    case 0x80000000:
        kind = 513;
        break;
    case 0x80000005:
        kind = 513;
        break;
    case 0x80000004:
        kind = 513;
        break;
    case 0x80000001:
        kind = 513;
        break;
    case 0x80000009:
        kind = 513;
        break;
    case 0x8000000c:
        kind = 513;
        break;
    case 0x8000000d:
        kind = 513;
        break;
    case 0x8000000e:
        kind = 513;
        break;
    case 0x8000000f:
        kind = 513;
        break;
    case 0x80000010:
        kind = 513;
        break;
    case 0x9:
        request = 0x80000006;
        kind = 516;
        break;
    case 0x18:
        request = 0x80000013;
        kind = 516;
        break;
    case 0xa:
        request = 0x80000007;
        kind = 516;
        break;
    case 0xb:
        request = 0x80000008;
        kind = 516;
        break;
    case 0x0:
        request = 0x80000000;
        kind = 516;
        break;
    case 0x3:
        request = 0x80000005;
        kind = 516;
        break;
    case 0x4:
        request = 0x80000004;
        kind = 516;
        break;
    case 0x5:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x6:
        request = 0x80000002;
        kind = 516;
        break;
    case 0x7:
        request = 0x80000001;
        kind = 516;
        break;
    case 0xc:
        request = 0x80000009;
        kind = 516;
        break;
    case 0xf:
        request = 0x8000000c;
        kind = 516;
        break;
    case 0xd:
        request = 0x8000000a;
        kind = 516;
        break;
    case 0xe:
        request = 0x8000000b;
        kind = 516;
        break;
    case 0x15:
        request = 0x80000011;
        kind = 516;
        break;
    case 0x16:
        request = 0x80000012;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        TelephonyStubReplyMsg *msg = new TelephonyStubReplyMsg(m_16.at(client).m_8, kind, id);
        send(client, msg);
    }
}
