/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSGBrowserStubMsgnwEj=0x0807e738 _ZN17CSGBrowserStubMsgC1ERKiij=0x08f6b564 */
#include "CHBString.h"

struct CSGBrowserStubClient {
    int m_0[2];
    int m_address;
};

struct CSGBrowserStubClientList {
    CSGBrowserStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSGBrowserStubSub {
    int m_w[24];
};

struct CSGBrowserStubSub0 {
    int m_first;
};

struct CSGBrowserStubMsg {
    CSGBrowserStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[128];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSGBrowserStubSub &sub(int off) { return *(CSGBrowserStubSub *)(m_raw + off); }
    CSGBrowserStubSub0 &sub0(int off) { return *(CSGBrowserStubSub0 *)(m_raw + off); }
    CHBString &str(int off) { return *(CHBString *)(m_raw + off); }
};

class CSGBrowserStub {
public:
    void post80000005() __asm__("FUN_08f69988");
    void post80000003() __asm__("FUN_08f69aa8");
    void post80000004() __asm__("FUN_08f69b30");
    void post80000006(const int &a) __asm__("FUN_08f6940c");
    void post8000000c(const int &a) __asm__("FUN_08f6953c");
    void post80000000(const int &a) __asm__("FUN_08f695d4");
    void post80000009(const int &a) __asm__("FUN_08f6966c");
    void post80000001(const int &a) __asm__("FUN_08f69704");
    void post80000002(const CHBString &a) __asm__("FUN_08f6979c");
    void post8000000d(const int &a, const int &b, const CHBString &c) __asm__("FUN_08f69838");
    void post8000000a(const int &a) __asm__("FUN_08f698f0");
    void post80000007(const int &a) __asm__("FUN_08f69a10");
    void post80000008(const int &a) __asm__("FUN_08f69bb8");
    void post8000000b(const int &a) __asm__("FUN_08f69c50");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSGBrowserStubMsg *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSGBrowserStubClientList m_clients;
};

void CSGBrowserStub::post80000005()
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000005);
        send(client, msg);
    }
}

void CSGBrowserStub::post80000003()
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000003);
        send(client, msg);
    }
}

void CSGBrowserStub::post80000004()
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000004);
        send(client, msg);
    }
}

void CSGBrowserStub::post80000006(const int &a)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000006);
        msg->sub(120).m_w[1] = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post8000000c(const int &a)
{
    int client = findClient(0x8000000c);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x8000000c);
        msg->sub(56).m_w[15] = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post80000000(const int &a)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000000);
        msg->sub(56).m_w[14] = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post80000009(const int &a)
{
    int client = findClient(0x80000009);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000009);
        msg->sub(56).m_w[13] = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post80000001(const int &a)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000001);
        msg->sub(56).m_w[12] = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post80000002(const CHBString &a)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000002);
        msg->str(100) = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post8000000d(const int &a, const int &b, const CHBString &c)
{
    int client = findClient(0x8000000d);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x8000000d);
        msg->sub(56).m_w[8] = a;
        msg->sub(56).m_w[9] = b;
        msg->str(96) = c;
        send(client, msg);
    }
}

void CSGBrowserStub::post8000000a(const int &a)
{
    int client = findClient(0x8000000a);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x8000000a);
        msg->sub(56).m_w[7] = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post80000007(const int &a)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000007);
        msg->sub(56).m_w[6] = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post80000008(const int &a)
{
    int client = findClient(0x80000008);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x80000008);
        msg->sub(56).m_w[5] = a;
        send(client, msg);
    }
}

void CSGBrowserStub::post8000000b(const int &a)
{
    int client = findClient(0x8000000b);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x8000000b);
        msg->sub(56).m_w[4] = a;
        send(client, msg);
    }
}
