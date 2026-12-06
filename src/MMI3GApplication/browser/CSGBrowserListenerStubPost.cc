/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN25CSGBrowserListenerStubMsgnwEj=0x0807e738 _ZN25CSGBrowserListenerStubMsgC1ERKiij=0x08f653c0 */
#include "CHBString.h"

struct CSGBrowserListenerStubClient {
    int m_0[2];
    int m_address;
};

struct CSGBrowserListenerStubClientList {
    CSGBrowserListenerStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSGBrowserListenerStubSub {
    int m_w[24];
};

struct CSGBrowserListenerStubMsg {
    CSGBrowserListenerStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[96];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSGBrowserListenerStubSub &sub(int off) { return *(CSGBrowserListenerStubSub *)(m_raw + off); }
    CHBString &str(int off) { return *(CHBString *)(m_raw + off); }
};

class CSGBrowserListenerStub {
public:
    void post80000008(const int &a) __asm__("FUN_08f63714");
    void post80000006(const int &a) __asm__("FUN_08f637a8");
    void post80000003(const int &a) __asm__("FUN_08f638e8");
    void post80000002() __asm__("FUN_08f6397c");
    void post80000007(const int &a) __asm__("FUN_08f63c0c");
    void post80000004(const CHBString &a, const int &b) __asm__("FUN_08f6383c");
    void post80000000(const CHBString &a, const int &b) __asm__("FUN_08f63ab8");
    void post80000001(const CHBString &a, const CHBString &b, const int &c) __asm__("FUN_08f63a00");
    void post80000005(const int &a, const int &b, const int &c) __asm__("FUN_08f63b60");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSGBrowserListenerStubMsg *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSGBrowserListenerStubClientList m_clients;
};

void CSGBrowserListenerStub::post80000008(const int &a)
{
    int client = findClient(0x80000008);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000008);
        msg->sub(56).m_w[9] = a;
        send(client, msg);
    }
}

void CSGBrowserListenerStub::post80000006(const int &a)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000006);
        msg->sub(56).m_w[8] = a;
        send(client, msg);
    }
}

void CSGBrowserListenerStub::post80000003(const int &a)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000003);
        msg->sub(56).m_w[7] = a;
        send(client, msg);
    }
}

void CSGBrowserListenerStub::post80000002()
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000002);
        send(client, msg);
    }
}

void CSGBrowserListenerStub::post80000007(const int &a)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000007);
        msg->word(56) = a;
        send(client, msg);
    }
}

void CSGBrowserListenerStub::post80000004(const CHBString &a, const int &b)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000004);
        CSGBrowserListenerStubSub &s = msg->sub(56);
        msg->str(72) = a;
        s.m_w[7] = b;
        send(client, msg);
    }
}

void CSGBrowserListenerStub::post80000000(const CHBString &a, const int &b)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000000);
        msg->str(72) = a;
        msg->word(56) = b;
        send(client, msg);
    }
}

void CSGBrowserListenerStub::post80000001(const CHBString &a, const CHBString &b, const int &c)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000001);
        msg->str(76) = a;
        msg->str(80) = b;
        msg->word(56) = c;
        send(client, msg);
    }
}

void CSGBrowserListenerStub::post80000005(const int &a, const int &b, const int &c)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserListenerStubMsg *msg = new CSGBrowserListenerStubMsg(address, 0x200, 0x80000005);
        msg->sub(56).m_w[1] = a;
        msg->sub(56).m_w[2] = b;
        msg->sub(56).m_w[3] = c;
        send(client, msg);
    }
}
