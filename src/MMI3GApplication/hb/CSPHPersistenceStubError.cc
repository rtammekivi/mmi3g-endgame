/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23PersistenceStubReplyMsgnwEj=0x0807e738 _ZN23PersistenceStubReplyMsgC1ERKiij=0x0871a76c */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct PersistenceStubReplyMsg {
    PersistenceStubReplyMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[38];
};

class CSPHPersistenceStub {
public:
    void sendError(unsigned id) __asm__("FUN_0919ba0c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, PersistenceStubReplyMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
    char m_20[92];
    int m_112[1];
};

void CSPHPersistenceStub::sendError(unsigned id)
{
    int kind = 0;
    switch (id) {
    case 0x80000005:
        kind = 513;
        break;
    case 0x80000006:
        kind = 513;
        break;
    case 0x80000009:
        kind = 513;
        break;
    case 0x8000000a:
        kind = 513;
        break;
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
    case 0x80000003:
        kind = 513;
        break;
    case 0x80000004:
        kind = 513;
        break;
    case 0x80000007:
        kind = 513;
        break;
    case 0x80000008:
        kind = 513;
        break;
    case 0x8000000b:
        kind = 513;
        break;
    case 0x8000000c:
        kind = 513;
        break;
    case 0x8000000d:
        kind = 513;
        break;
    }
    int client = findClient(id);
    if (client >= 0) {
        PersistenceStubReplyMsg *msg = new PersistenceStubReplyMsg(m_16.at(client).m_8, kind, id);
        send(client, msg);
    }
}
