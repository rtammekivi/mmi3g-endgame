/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN20CSPHDABTunerStubMsg0nwEj=0x0807e738 _ZN20CSPHDABTunerStubMsg0C1ERKiij=0x0916b904 */

struct CSPHDABTunerStubClient {
    int m_0[2];
    int m_address;
};

struct CSPHDABTunerStubClientList {
    CSPHDABTunerStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSPHDABTunerStubSub {
    int m_w[24];
};

struct CSPHDABTunerStubMsg0 {
    CSPHDABTunerStubMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[456];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSPHDABTunerStubSub &sub(int off) { return *(CSPHDABTunerStubSub *)(m_raw + off); }
};

class CSPHDABTunerStub {
public:
    void post80000000(const int &v) __asm__("FUN_09168eb4");
    void post80000001(const int &v) __asm__("FUN_09168e1c");
    void post80000002(const int &v) __asm__("FUN_09168d84");
    void post80000003(const int &v) __asm__("FUN_09168cec");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSPHDABTunerStubMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSPHDABTunerStubClientList m_clients;
};

void CSPHDABTunerStub::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHDABTunerStubMsg0 *msg = new CSPHDABTunerStubMsg0(address, 0x200, 0x80000000);
        msg->word(440) = v;
        send(client, msg);
    }
}

void CSPHDABTunerStub::post80000001(const int &v)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHDABTunerStubMsg0 *msg = new CSPHDABTunerStubMsg0(address, 0x200, 0x80000001);
        msg->word(444) = v;
        send(client, msg);
    }
}

void CSPHDABTunerStub::post80000002(const int &v)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHDABTunerStubMsg0 *msg = new CSPHDABTunerStubMsg0(address, 0x200, 0x80000002);
        msg->word(448) = v;
        send(client, msg);
    }
}

void CSPHDABTunerStub::post80000003(const int &v)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHDABTunerStubMsg0 *msg = new CSPHDABTunerStubMsg0(address, 0x200, 0x80000003);
        msg->word(452) = v;
        send(client, msg);
    }
}
