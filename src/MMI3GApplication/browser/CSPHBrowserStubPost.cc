/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CSPHBrowserStubMsgnwEj=0x0807e738 _ZN18CSPHBrowserStubMsgC1ERKiij=0x0913efb8 */
#include "CHBString.h"

struct CSPHBrowserStubClient {
    int m_0[2];
    int m_address;
};

struct CSPHBrowserStubClientList {
    CSPHBrowserStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSPHBrowserStubSub {
    int m_w[24];
};

struct CSPHBrowserStubSub0 {
    int m_first;
};

struct CSPHBrowserStubMsg {
    CSPHBrowserStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[136];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSPHBrowserStubSub &sub(int off) { return *(CSPHBrowserStubSub *)(m_raw + off); }
    CSPHBrowserStubSub0 &sub0(int off) { return *(CSPHBrowserStubSub0 *)(m_raw + off); }
    CHBString &str(int off) { return *(CHBString *)(m_raw + off); }
};

class CSPHBrowserStub {
public:
    void post80000003(const int &a) __asm__("FUN_0913d42c");
    void post80000002(const int &a, const int &b) __asm__("FUN_0913d4c4");
    void post80000000(const int &a, const int &b, const CHBString &c) __asm__("FUN_0913d600");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSPHBrowserStubMsg *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSPHBrowserStubClientList m_clients;
};

void CSPHBrowserStub::post80000003(const int &a)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHBrowserStubMsg *msg = new CSPHBrowserStubMsg(address, 0x200, 0x80000003);
        msg->sub(120).m_w[3] = a;
        send(client, msg);
    }
}

void CSPHBrowserStub::post80000002(const int &a, const int &b)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHBrowserStubMsg *msg = new CSPHBrowserStubMsg(address, 0x200, 0x80000002);
        msg->sub(120).m_w[1] = a;
        msg->sub(120).m_w[2] = b;
        send(client, msg);
    }
}

void CSPHBrowserStub::post80000000(const int &a, const int &b, const CHBString &c)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHBrowserStubMsg *msg = new CSPHBrowserStubMsg(address, 0x200, 0x80000000);
        msg->sub(56).m_w[13] = a;
        msg->sub(56).m_w[14] = b;
        msg->str(116) = c;
        send(client, msg);
    }
}
