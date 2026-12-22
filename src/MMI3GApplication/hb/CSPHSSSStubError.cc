/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15SSSStubReplyMsgnwEj=0x0807e738 _ZN15SSSStubReplyMsgC1ERKiij=0x091b0d0c */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct SSSStubReplyMsg {
    SSSStubReplyMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[21];
};

class CSPHSSSStub {
public:
    void sendError(unsigned id) __asm__("FUN_091afb30");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, SSSStubReplyMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[108];
    int m_128[2];
};

void CSPHSSSStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
    case 0xc0000000:
        m_128[0] = 1;
        kind = 515;
        break;
    case 0xc0000001:
        m_128[1] = 1;
        kind = 515;
        break;
    case 0x80000000:
        kind = 513;
        break;
    case 0x80000001:
        kind = 513;
        break;
    case 0x1:
        request = 0x80000001;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        SSSStubReplyMsg *msg = new SSSStubReplyMsg(m_16.at(client).m_8, kind, id);
        send(client, msg);
    }
}
