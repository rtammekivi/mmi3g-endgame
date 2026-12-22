/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21MapViewerStubReplyMsgnwEj=0x0807e738 _ZN21MapViewerStubReplyMsgC1ERKiij=0x09066fc0 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct MapViewerStubReplyMsg {
    MapViewerStubReplyMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[160];
};

class CSPHMapViewerStub {
public:
    void sendError(unsigned id) __asm__("FUN_09062878");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, MapViewerStubReplyMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[496];
    int m_516[30];
};

void CSPHMapViewerStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000002:
        m_516[0] = 1;
        kind = 515;
        break;
    case 0xc0000006:
        m_516[1] = 1;
        kind = 515;
        break;
    case 0xc0000012:
        m_516[2] = 1;
        kind = 515;
        break;
    case 0xc0000014:
        m_516[3] = 1;
        kind = 515;
        break;
    case 0xc0000017:
        m_516[4] = 1;
        kind = 515;
        break;
    case 0xc0000008:
        m_516[5] = 1;
        kind = 515;
        break;
    case 0xc0000007:
        m_516[6] = 1;
        kind = 515;
        break;
    case 0xc0000005:
        m_516[7] = 1;
        kind = 515;
        break;
    case 0xc0000000:
        m_516[8] = 1;
        kind = 515;
        break;
    case 0xc0000009:
        m_516[9] = 1;
        kind = 515;
        break;
    case 0xc000000a:
        m_516[10] = 1;
        kind = 515;
        break;
    case 0xc0000001:
        m_516[11] = 1;
        kind = 515;
        break;
    case 0xc0000004:
        m_516[12] = 1;
        kind = 515;
        break;
    case 0xc0000003:
        m_516[13] = 1;
        kind = 515;
        break;
    case 0xc000000b:
        m_516[14] = 1;
        kind = 515;
        break;
    case 0xc000000c:
        m_516[15] = 1;
        kind = 515;
        break;
    case 0xc000000d:
        m_516[16] = 1;
        kind = 515;
        break;
    case 0xc000000e:
        m_516[17] = 1;
        kind = 515;
        break;
    case 0xc000000f:
        m_516[18] = 1;
        kind = 515;
        break;
    case 0xc0000016:
        m_516[19] = 1;
        kind = 515;
        break;
    case 0xc0000015:
        m_516[20] = 1;
        kind = 515;
        break;
    case 0xc0000010:
        m_516[21] = 1;
        kind = 515;
        break;
    case 0xc0000011:
        m_516[22] = 1;
        kind = 515;
        break;
    case 0xc0000013:
        m_516[23] = 1;
        kind = 515;
        break;
    case 0xc0000018:
        m_516[24] = 1;
        kind = 515;
        break;
    case 0xc0000019:
        m_516[25] = 1;
        kind = 515;
        break;
    case 0xc000001a:
        m_516[26] = 1;
        kind = 515;
        break;
    case 0xc000001b:
        m_516[27] = 1;
        kind = 515;
        break;
    case 0xc000001c:
        m_516[28] = 1;
        kind = 515;
        break;
    case 0xc000001d:
        m_516[29] = 1;
        kind = 515;
        break;
    case 0x80000001:
        kind = 513;
        break;
    case 0x80000000:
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
    case 0x29:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x1f:
        request = 0x80000000;
        kind = 516;
        break;
    case 0x2c:
        request = 0x80000002;
        kind = 516;
        break;
    case 0x2e:
        request = 0x80000004;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        MapViewerStubReplyMsg *msg = new MapViewerStubReplyMsg(m_16.at(client).m_8, kind, id);
        send(client, msg);
    }
}
