/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBDirectoryMsgnwEj=0x0807e738 _ZN15CHBDirectoryMsgC1ERKiij=0x087151c4 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBDirectoryMsg {
    CHBDirectoryMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[657];
};

class CHBDirectoryStub {
public:
    void sendError(unsigned id) __asm__("FUN_0870a0f0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CHBDirectoryMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[1624];
    int m_1644[59];
};

void CHBDirectoryStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000011:
        m_1644[0] = 1;
        kind = 515;
        break;
    case 0xc0000010:
        m_1644[1] = 1;
        kind = 515;
        break;
    case 0xc000000f:
        m_1644[2] = 1;
        kind = 515;
        break;
    case 0xc000000e:
        m_1644[3] = 1;
        kind = 515;
        break;
    case 0xc0000014:
        m_1644[4] = 1;
        kind = 515;
        break;
    case 0xc0000013:
        m_1644[5] = 1;
        kind = 515;
        break;
    case 0xc0000012:
        m_1644[6] = 1;
        kind = 515;
        break;
    case 0xc0000016:
        m_1644[7] = 1;
        kind = 515;
        break;
    case 0xc0000004:
        m_1644[8] = 1;
        kind = 515;
        break;
    case 0xc000000c:
        m_1644[9] = 1;
        kind = 515;
        break;
    case 0xc0000000:
        m_1644[10] = 1;
        kind = 515;
        break;
    case 0xc0000007:
        m_1644[11] = 1;
        kind = 515;
        break;
    case 0xc0000005:
        m_1644[12] = 1;
        kind = 515;
        break;
    case 0xc0000015:
        m_1644[13] = 1;
        kind = 515;
        break;
    case 0xc0000003:
        m_1644[14] = 1;
        kind = 515;
        break;
    case 0xc0000006:
        m_1644[15] = 1;
        kind = 515;
        break;
    case 0xc000000b:
        m_1644[16] = 1;
        kind = 515;
        break;
    case 0xc0000008:
        m_1644[17] = 1;
        kind = 515;
        break;
    case 0xc0000001:
        m_1644[18] = 1;
        kind = 515;
        break;
    case 0xc000000a:
        m_1644[19] = 1;
        kind = 515;
        break;
    case 0xc0000002:
        m_1644[20] = 1;
        kind = 515;
        break;
    case 0xc0000009:
        m_1644[21] = 1;
        kind = 515;
        break;
    case 0xc000001f:
        m_1644[22] = 1;
        kind = 515;
        break;
    case 0xc0000020:
        m_1644[23] = 1;
        kind = 515;
        break;
    case 0xc0000021:
        m_1644[24] = 1;
        kind = 515;
        break;
    case 0xc0000018:
        m_1644[25] = 1;
        kind = 515;
        break;
    case 0xc000001d:
        m_1644[26] = 1;
        kind = 515;
        break;
    case 0xc0000017:
        m_1644[27] = 1;
        kind = 515;
        break;
    case 0xc000000d:
        m_1644[28] = 1;
        kind = 515;
        break;
    case 0xc0000019:
        m_1644[29] = 1;
        kind = 515;
        break;
    case 0xc000001a:
        m_1644[30] = 1;
        kind = 515;
        break;
    case 0xc000001b:
        m_1644[31] = 1;
        kind = 515;
        break;
    case 0xc000001c:
        m_1644[32] = 1;
        kind = 515;
        break;
    case 0xc000001e:
        m_1644[33] = 1;
        kind = 515;
        break;
    case 0xc0000022:
        m_1644[34] = 1;
        kind = 515;
        break;
    case 0xc0000023:
        m_1644[35] = 1;
        kind = 515;
        break;
    case 0xc0000024:
        m_1644[36] = 1;
        kind = 515;
        break;
    case 0xc0000025:
        m_1644[37] = 1;
        kind = 515;
        break;
    case 0xc0000026:
        m_1644[38] = 1;
        kind = 515;
        break;
    case 0xc0000027:
        m_1644[39] = 1;
        kind = 515;
        break;
    case 0xc0000028:
        m_1644[40] = 1;
        kind = 515;
        break;
    case 0xc0000029:
        m_1644[41] = 1;
        kind = 515;
        break;
    case 0xc000002a:
        m_1644[42] = 1;
        kind = 515;
        break;
    case 0xc000002b:
        m_1644[43] = 1;
        kind = 515;
        break;
    case 0xc000002c:
        m_1644[44] = 1;
        kind = 515;
        break;
    case 0xc000002d:
        m_1644[45] = 1;
        kind = 515;
        break;
    case 0xc000002e:
        m_1644[46] = 1;
        kind = 515;
        break;
    case 0xc000002f:
        m_1644[47] = 1;
        kind = 515;
        break;
    case 0xc0000030:
        m_1644[48] = 1;
        kind = 515;
        break;
    case 0xc0000031:
        m_1644[49] = 1;
        kind = 515;
        break;
    case 0xc0000032:
        m_1644[50] = 1;
        kind = 515;
        break;
    case 0xc0000033:
        m_1644[51] = 1;
        kind = 515;
        break;
    case 0xc0000034:
        m_1644[52] = 1;
        kind = 515;
        break;
    case 0xc0000035:
        m_1644[53] = 1;
        kind = 515;
        break;
    case 0xc0000036:
        m_1644[54] = 1;
        kind = 515;
        break;
    case 0xc0000037:
        m_1644[55] = 1;
        kind = 515;
        break;
    case 0xc0000038:
        m_1644[56] = 1;
        kind = 515;
        break;
    case 0xc0000039:
        m_1644[57] = 1;
        kind = 515;
        break;
    case 0xc000003a:
        m_1644[58] = 1;
        kind = 515;
        break;
    case 0x80000000:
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
    case 0x80000002:
        kind = 513;
        break;
    case 0x80000001:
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
    case 0x8000000c:
        kind = 513;
        break;
    case 0x8000000a:
        kind = 513;
        break;
    case 0x8000000b:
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
    case 0x80000011:
        kind = 513;
        break;
    case 0x80000012:
        kind = 513;
        break;
    case 0x80000013:
        kind = 513;
        break;
    case 0x8000000d:
        kind = 513;
        break;
    case 0x80000014:
        kind = 513;
        break;
    case 0x80000015:
        kind = 513;
        break;
    case 0x80000016:
        kind = 513;
        break;
    case 0x80000017:
        kind = 513;
        break;
    case 0x80000018:
        kind = 513;
        break;
    case 0x80000019:
        kind = 513;
        break;
    case 0x8000001a:
        kind = 513;
        break;
    case 0x8000001b:
        kind = 513;
        break;
    case 0x8000001c:
        kind = 513;
        break;
    case 0x8000001d:
        kind = 513;
        break;
    case 0x8000001e:
        kind = 513;
        break;
    case 0x8000001f:
        kind = 513;
        break;
    case 0x80000020:
        kind = 513;
        break;
    case 0x80000021:
        kind = 513;
        break;
    case 0x80000022:
        kind = 513;
        break;
    case 0x80000023:
        kind = 513;
        break;
    case 0x80000024:
        kind = 513;
        break;
    case 0x80000025:
        kind = 513;
        break;
    case 0x80000026:
        kind = 513;
        break;
    case 0x80000027:
        kind = 513;
        break;
    case 0x80000028:
        kind = 513;
        break;
    case 0x80000029:
        kind = 513;
        break;
    case 0x1d:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x1e:
        request = 0x80000004;
        kind = 516;
        break;
    case 0x1f:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x1a:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x1b:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x1c:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x5:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x4:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x1:
        request = 0x80000000;
        kind = 516;
        break;
    case 0x19:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x15:
        request = 0x80000002;
        kind = 516;
        break;
    case 0x16:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x7:
        request = 0x80000001;
        kind = 516;
        break;
    case 0xb:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x11:
        request = 0x80000001;
        kind = 516;
        break;
    case 0xf:
        request = 0x80000001;
        kind = 516;
        break;
    case 0xc:
        request = 0x80000001;
        kind = 516;
        break;
    case 0xd:
        request = 0x80000001;
        kind = 516;
        break;
    case 0xe:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x17:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x8:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x9:
        request = 0x80000001;
        kind = 516;
        break;
    case 0xa:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x23:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x24:
        request = 0x80000008;
        kind = 516;
        break;
    case 0x2b:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x25:
        request = 0x80000008;
        kind = 516;
        break;
    case 0x26:
        request = 0x80000009;
        kind = 516;
        break;
    case 0x28:
        request = 0x8000000a;
        kind = 516;
        break;
    case 0x29:
        request = 0x8000000b;
        kind = 516;
        break;
    case 0x2a:
        request = 0x8000000b;
        kind = 516;
        break;
    case 0x32:
        request = 0x8000000e;
        kind = 516;
        break;
    case 0x33:
        request = 0x8000000f;
        kind = 516;
        break;
    case 0x34:
        request = 0x80000010;
        kind = 516;
        break;
    case 0x3e:
        request = 0x80000023;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        send(client, new CHBDirectoryMsg(m_16.at(client).m_8, kind, id));
    }
}
