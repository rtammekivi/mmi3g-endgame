/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN29DisplayManagementStubReplyMsgnwEj=0x0807e738 _ZN29DisplayManagementStubReplyMsgC1ERKiij=0x0917c3c8 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct DisplayManagementStubReplyMsg {
    DisplayManagementStubReplyMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[24];
};

class CSPHDisplayManagementStub {
public:
    void sendError(unsigned id) __asm__("FUN_0917a958");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, DisplayManagementStubReplyMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
};

void CSPHDisplayManagementStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0x80000003:
        kind = 513;
        break;
    case 0x80000004:
        kind = 513;
        break;
    case 0x80000002:
        kind = 513;
        break;
    case 0x80000000:
        kind = 513;
        break;
    case 0x80000001:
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
    case 0x5:
        request = 0x80000002;
        kind = 516;
        break;
    case 0x8:
        request = 0x80000004;
        kind = 516;
        break;
    case 0xe:
        request = 0x80000005;
        kind = 516;
        break;
    case 0xf:
        request = 0x80000006;
        kind = 516;
        break;
    case 0x10:
        request = 0x80000007;
        kind = 516;
        break;
    case 0x11:
        request = 0x80000008;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        DisplayManagementStubReplyMsg *msg = new DisplayManagementStubReplyMsg(m_16.at(client).m_8, kind, id);
        send(client, msg);
    }
}
