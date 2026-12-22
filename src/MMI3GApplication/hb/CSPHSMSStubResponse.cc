/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18SMSStubResponseMsgC1ERKiij=0x091a91c8 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct SMSSettings {
    SMSSettings &operator=(const SMSSettings &other) __asm__("FUN_091a5f58");
    int m_0[9];
};

struct SMSStubResponseMsg {
    SMSStubResponseMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[96];
        int m_96;
        char m_100[36];
        SMSSettings m_136;
    };
    Body &body() { return m_56; }

    char m_0[56];
    Body m_56;
};

class CSPHSMSStub {
public:
    void responseSettings(const int &a, const SMSSettings &b) __asm__("FUN_091a70f4");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, SMSStubResponseMsg *msg) __asm__("FUN_0806f404");

    char m_0[16];
    CHBStubClientList m_16;
};

void CSPHSMSStub::responseSettings(const int &a, const SMSSettings &b)
{
    int client = findClient(0x8000000a);
    if (client >= 0) {
        SMSStubResponseMsg *msg = new SMSStubResponseMsg(m_16.at(client).m_8, 512, 0x8000000a);
        msg->body().m_96 = a;
        msg->body().m_136 = b;
        send(client, msg);
    }
}
