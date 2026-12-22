/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBListPairMsgnwEj=0x0807e738 _ZN14CHBListPairMsgC1ERKiij=0x0872d504 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBListPairMsg {
    CHBListPairMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[99];
};

class CHBBrowseStub {
public:
    void sendError(unsigned id) __asm__("FUN_08729a7c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CHBListPairMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[244];
    int m_264[13];
};

void CHBBrowseStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000000:
        m_264[0] = 1;
        kind = 515;
        break;
    case 0xc0000001:
        m_264[1] = 1;
        kind = 515;
        break;
    case 0xc0000002:
        m_264[2] = 1;
        kind = 515;
        break;
    case 0xc0000005:
        m_264[3] = 1;
        kind = 515;
        break;
    case 0xc0000003:
        m_264[4] = 1;
        kind = 515;
        break;
    case 0xc0000004:
        m_264[5] = 1;
        kind = 515;
        break;
    case 0xc0000006:
        m_264[6] = 1;
        kind = 515;
        break;
    case 0xc0000007:
        m_264[7] = 1;
        kind = 515;
        break;
    case 0xc0000008:
        m_264[8] = 1;
        kind = 515;
        break;
    case 0xc000000b:
        m_264[9] = 1;
        kind = 515;
        break;
    case 0xc0000009:
        m_264[10] = 1;
        kind = 515;
        break;
    case 0xc000000a:
        m_264[11] = 1;
        kind = 515;
        break;
    case 0xc000000c:
        m_264[12] = 1;
        kind = 515;
        break;
    case 0x80000000:
        kind = 513;
        break;
    case 0x80000009:
        kind = 513;
        break;
    case 0x80000001:
        kind = 513;
        break;
    case 0x80000002:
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
    case 0x8000000a:
        kind = 513;
        break;
    case 0x8000000b:
        kind = 513;
        break;
    case 0x8000000c:
        kind = 513;
        break;
    case 0x8000000e:
        kind = 513;
        break;
    case 0x8000000d:
        kind = 513;
        break;
    case 0x80000008:
        kind = 513;
        break;
    case 0x8000000f:
        kind = 513;
        break;
    case 0x80000010:
        kind = 513;
        break;
    case 0x80000011:
        kind = 513;
        break;
    case 0x80000012:
        kind = 513;
        break;
    case 0x1:
        request = 0x80000000;
        kind = 516;
        break;
    case 0x6:
        request = 0x80000009;
        kind = 516;
        break;
    case 0x2:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x3:
        request = 0x80000002;
        kind = 516;
        break;
    case 0x5:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x7:
        request = 0x80000004;
        kind = 516;
        break;
    case 0xf:
        request = 0x80000007;
        kind = 516;
        break;
    case 0x15:
        request = 0x8000000a;
        kind = 516;
        break;
    case 0x17:
        request = 0x8000000b;
        kind = 516;
        break;
    case 0x19:
        request = 0x8000000c;
        kind = 516;
        break;
    case 0x1b:
        request = 0x8000000e;
        kind = 516;
        break;
    case 0x1a:
        request = 0x8000000d;
        kind = 516;
        break;
    case 0x10:
        request = 0x80000008;
        kind = 516;
        break;
    case 0x1c:
        request = 0x8000000f;
        kind = 516;
        break;
    case 0x1d:
        request = 0x80000010;
        kind = 516;
        break;
    case 0x1e:
        request = 0x80000011;
        kind = 516;
        break;
    case 0x1f:
        request = 0x80000012;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        send(client, new CHBListPairMsg(m_16.at(client).m_8, kind, id));
    }
}
