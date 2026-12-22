/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN27IOControllerStubResponseMsgC1ERKiij=0x09181df8 */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct IOControllerData {
    IOControllerData &operator=(const IOControllerData &other) __asm__("FUN_08444368");
    int m_0[4];
};

struct IOControllerStubResponseMsg {
    IOControllerStubResponseMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[16];
        char m_16;
        char m_17;
        char m_18;
        int m_20;
        IOControllerData m_24;
    };
    Body &body() { return m_56; }

    char m_0[56];
    Body m_56;
};

class CSPHIOControllerStub {
public:
    void responseReadData(const char &a, const char &b, const char &c, const int &d, const IOControllerData &e) __asm__("FUN_09180ebc");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, IOControllerStubResponseMsg *msg) __asm__("FUN_0806f404");

    char m_0[16];
    CHBStubClientList m_16;
};

void CSPHIOControllerStub::responseReadData(const char &a, const char &b, const char &c, const int &d, const IOControllerData &e)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        IOControllerStubResponseMsg *msg = new IOControllerStubResponseMsg(m_16.at(client).m_8, 512, 0x80000000);
        msg->body().m_16 = a;
        msg->body().m_17 = b;
        msg->body().m_18 = c;
        msg->body().m_20 = d;
        msg->body().m_24 = e;
        send(client, msg);
    }
}
