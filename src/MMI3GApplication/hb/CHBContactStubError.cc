/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CHBContactMsgnwEj=0x0807e738 _ZN13CHBContactMsgC1ERKiij=0x087249e8 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBContactMsg {
    CHBContactMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();

    int m_0[53];
};

class CHBContactStub {
public:
    void sendError(unsigned id) __asm__("FUN_087232f8");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CHBContactMsg *msg) __asm__("FUN_0806f2a0");

    char m_0[16];
    CHBStubClientList m_16;
};

void CHBContactStub::sendError(unsigned id)
{
    int kind = 0;
    unsigned request = id;
    switch (id) {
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
    case 0x1:
        request = 0x80000000;
        kind = 516;
        break;
    case 0x0:
        request = 0x80000001;
        kind = 516;
        break;
    case 0x3:
        request = 0x80000002;
        kind = 516;
        break;
    case 0x4:
        request = 0x80000003;
        kind = 516;
        break;
    case 0x5:
        request = 0x80000004;
        kind = 516;
        break;
    }
    int client = findClient(request);
    if (client >= 0) {
        send(client, new CHBContactMsg(m_16.at(client).m_8, kind, id));
    }
}
