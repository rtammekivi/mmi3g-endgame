/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN17CSPUSBSDCStubMsg0nwEj=0x0807e738 _ZN17CSPUSBSDCStubMsg0C1ERKiij=0x089becfc */

struct CSPUSBSDCStubClient {
    int m_0[2];
    int m_address;
};

struct CSPUSBSDCStubClientList {
    CSPUSBSDCStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSPUSBSDCStubSub {
    int m_w[24];
};

struct CSPUSBSDCStubMsg0 {
    CSPUSBSDCStubMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[200];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSPUSBSDCStubSub &sub(int off) { return *(CSPUSBSDCStubSub *)(m_raw + off); }
};

class CSPUSBSDCStub {
public:
    void post80000000(const int &v) __asm__("FUN_089c285c");
    void post80000002(const int &v) __asm__("FUN_089c26a8");
    void post80000003(const int &v) __asm__("FUN_089c2610");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSPUSBSDCStubMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSPUSBSDCStubClientList m_clients;
};

void CSPUSBSDCStub::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPUSBSDCStubMsg0 *msg = new CSPUSBSDCStubMsg0(address, 0x200, 0x80000000);
        CSPUSBSDCStubSub &s = msg->sub(120);
        s.m_w[9] = v;
        send(client, msg);
    }
}

void CSPUSBSDCStub::post80000002(const int &v)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPUSBSDCStubMsg0 *msg = new CSPUSBSDCStubMsg0(address, 0x200, 0x80000002);
        msg->word(192) = v;
        send(client, msg);
    }
}

void CSPUSBSDCStub::post80000003(const int &v)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPUSBSDCStubMsg0 *msg = new CSPUSBSDCStubMsg0(address, 0x200, 0x80000003);
        msg->word(196) = v;
        send(client, msg);
    }
}
