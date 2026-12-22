/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26AddressbookStubResponseMsgC1ERKiij=0x09127238 */

#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct SpellerContext {
    SpellerContext &operator=(const SpellerContext &other) __asm__("FUN_09124e08");
    int m_0[5];
};

struct AddressbookStubResponseMsg {
    AddressbookStubResponseMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[20];
        int m_20;
        char m_24[336];
        SpellerContext m_360;
        char m_380[32];
        int m_412;
        CHBString m_416;
        CHBString m_420;
        int m_424;
        char m_428[432];
    };
    Body &body() { return m_56; }

    char m_0[56];
    Body m_56;
};

class CSPHAddressbookStub {
public:
    void responseSpellerInput(const int &a, const SpellerContext &b, const int &c, const CHBString &d, const CHBString &e, const int &f) __asm__("FUN_09124e48");
    void responseSpellerDelete(const int &a, const SpellerContext &b, const int &c, const CHBString &d, const CHBString &e, const int &f) __asm__("FUN_0912509c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, AddressbookStubResponseMsg *msg) __asm__("FUN_0806f404");

    char m_0[16];
    CHBStubClientList m_16;
};

void CSPHAddressbookStub::responseSpellerInput(const int &a, const SpellerContext &b, const int &c, const CHBString &d, const CHBString &e, const int &f)
{
    int client = findClient(0x8000000e);
    if (client >= 0) {
        AddressbookStubResponseMsg *msg = new AddressbookStubResponseMsg(m_16.at(client).m_8, 512, 0x8000000e);
        msg->body().m_20 = a;
        msg->body().m_360 = b;
        msg->body().m_412 = c;
        msg->body().m_416 = d;
        msg->body().m_420 = e;
        msg->body().m_424 = f;
        send(client, msg);
    }
}

void CSPHAddressbookStub::responseSpellerDelete(const int &a, const SpellerContext &b, const int &c, const CHBString &d, const CHBString &e, const int &f)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        AddressbookStubResponseMsg *msg = new AddressbookStubResponseMsg(m_16.at(client).m_8, 512, 0x80000005);
        msg->body().m_20 = a;
        msg->body().m_360 = b;
        msg->body().m_412 = c;
        msg->body().m_416 = d;
        msg->body().m_420 = e;
        msg->body().m_424 = f;
        send(client, msg);
    }
}
