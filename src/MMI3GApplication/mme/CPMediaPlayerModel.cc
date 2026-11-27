/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CMediaPlayerStubMsgnwEj=0x0807e738 _ZN19CMediaPlayerStubMsgC1ERKiij=0x0918712c */

struct CMediaPlayerStubClient {
    int m_0[2];
    int m_address;
};

struct CMediaPlayerStubClientList {
    CMediaPlayerStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CMediaPlayerStubMsg {
    CMediaPlayerStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_data[0x270];
};

class CPMediaPlayerModel {
public:
    void setInvalid(unsigned id) __asm__("FUN_091832a8");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CMediaPlayerStubMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CMediaPlayerStubClientList m_clients;
    char m_14[0x1f8 - 20];
    int m_invalid[26];
};

void CPMediaPlayerModel::setInvalid(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000007:
        m_invalid[0] = 1;
        kind = 0x203;
        break;
    case 0xc000000a:
        m_invalid[1] = 1;
        kind = 0x203;
        break;
    case 0xc0000004:
        m_invalid[2] = 1;
        kind = 0x203;
        break;
    case 0xc0000000:
        m_invalid[3] = 1;
        kind = 0x203;
        break;
    case 0xc0000002:
        m_invalid[4] = 1;
        kind = 0x203;
        break;
    case 0xc0000006:
        m_invalid[5] = 1;
        kind = 0x203;
        break;
    case 0xc0000009:
        m_invalid[6] = 1;
        kind = 0x203;
        break;
    case 0xc0000003:
        m_invalid[7] = 1;
        kind = 0x203;
        break;
    case 0xc0000008:
        m_invalid[8] = 1;
        kind = 0x203;
        break;
    case 0xc0000010:
        m_invalid[9] = 1;
        kind = 0x203;
        break;
    case 0xc0000001:
        m_invalid[10] = 1;
        kind = 0x203;
        break;
    case 0xc0000011:
        m_invalid[11] = 1;
        kind = 0x203;
        break;
    case 0xc0000012:
        m_invalid[12] = 1;
        kind = 0x203;
        break;
    case 0xc0000005:
        m_invalid[13] = 1;
        kind = 0x203;
        break;
    case 0xc000000b:
        m_invalid[14] = 1;
        kind = 0x203;
        break;
    case 0xc0000013:
        m_invalid[15] = 1;
        kind = 0x203;
        break;
    case 0xc000000c:
        m_invalid[16] = 1;
        kind = 0x203;
        break;
    case 0xc000000d:
        m_invalid[17] = 1;
        kind = 0x203;
        break;
    case 0xc0000014:
        m_invalid[18] = 1;
        kind = 0x203;
        break;
    case 0xc000000e:
        m_invalid[19] = 1;
        kind = 0x203;
        break;
    case 0xc000000f:
        m_invalid[20] = 1;
        kind = 0x203;
        break;
    case 0xc0000015:
        m_invalid[21] = 1;
        kind = 0x203;
        break;
    case 0xc0000016:
        m_invalid[22] = 1;
        kind = 0x203;
        break;
    case 0xc0000017:
        m_invalid[23] = 1;
        kind = 0x203;
        break;
    case 0xc0000018:
        m_invalid[24] = 1;
        kind = 0x203;
        break;
    case 0xc0000019:
        m_invalid[25] = 1;
        kind = 0x203;
        break;
    case 0x80000000:
        kind = 0x201;
        break;
    case 0x80000003:
        kind = 0x201;
        break;
    case 0x80000004:
        kind = 0x201;
        break;
    case 0x80000001:
        kind = 0x201;
        break;
    case 0x80000002:
        kind = 0x201;
        break;
    case 0x80000005:
        kind = 0x201;
        break;
    case 0x80000006:
        kind = 0x201;
        break;
    case 0x80000007:
        kind = 0x201;
        break;
    case 12:
        request = 0x80000000;
        kind = 0x204;
        break;
    case 24:
        request = 0x80000004;
        kind = 0x204;
        break;
    case 26:
        request = 0x80000002;
        kind = 0x204;
        break;
    case 29:
        request = 0x80000006;
        kind = 0x204;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        send(client, new CMediaPlayerStubMsg(m_clients.at(client).m_address, kind, id));
    }
}
