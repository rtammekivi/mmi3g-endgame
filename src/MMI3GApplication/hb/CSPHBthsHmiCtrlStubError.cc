/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23BthsHmiCtrlStubReplyMsgnwEj=0x0807e738 _ZN23BthsHmiCtrlStubReplyMsgC1ERKiij=0x091411dc */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct BthsHmiCtrlStubReplyMsg {
    BthsHmiCtrlStubReplyMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[25];
};

class CSPHBthsHmiCtrlStub {
public:
    void sendError(unsigned id) __asm__("FUN_0913fe90");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, BthsHmiCtrlStubReplyMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[128];
    int m_148[4];
};

void CSPHBthsHmiCtrlStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000000:
        m_148[0] = 1;
        kind = 515;
        break;
    case 0xc0000001:
        m_148[1] = 1;
        kind = 515;
        break;
    case 0xc0000002:
        m_148[2] = 1;
        kind = 515;
        break;
    case 0xc0000003:
        m_148[3] = 1;
        kind = 515;
        break;
    case 0x80000000:
        kind = 513;
        break;
    case 0x1:
        request = 0x80000000;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        BthsHmiCtrlStubReplyMsg *msg = new BthsHmiCtrlStubReplyMsg(m_16.at(client).m_8, kind, id);
        send(client, msg);
    }
}
