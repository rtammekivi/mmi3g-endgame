/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26CradleDiagnoseStubReplyMsgnwEj=0x0807e738 _ZN26CradleDiagnoseStubReplyMsgC1ERKiij=0x0919b118 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CradleDiagnoseStubReplyMsg {
    CradleDiagnoseStubReplyMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[23];
};

class CSCradleDiagnoseStub {
public:
    void sendError(unsigned id) __asm__("FUN_09199e18");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CradleDiagnoseStubReplyMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[124];
    int m_144[5];
};

void CSCradleDiagnoseStub::sendError(unsigned id)
{
    int kind = 0;
    switch (id) {
    case 0xc0000000:
        m_144[0] = 1;
        kind = 515;
        break;
    case 0xc0000001:
        m_144[1] = 1;
        kind = 515;
        break;
    case 0xc0000002:
        m_144[2] = 1;
        kind = 515;
        break;
    case 0xc0000003:
        m_144[3] = 1;
        kind = 515;
        break;
    case 0xc0000004:
        m_144[4] = 1;
        kind = 515;
        break;
    }
    int client = findClient(id);
    if (client >= 0) {
        send(client, new CradleDiagnoseStubReplyMsg(m_16.at(client).m_8, kind, id));
    }
}
