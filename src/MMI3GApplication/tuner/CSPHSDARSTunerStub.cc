/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN22CSPHSDARSTunerStubMsg0nwEj=0x0807e738 _ZN22CSPHSDARSTunerStubMsg0C1ERKiij=0x0871cb04 */

struct CSPHSDARSTunerStubClient {
    int m_0[2];
    int m_address;
};

struct CSPHSDARSTunerStubClientList {
    CSPHSDARSTunerStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSPHSDARSTunerStubSub {
    int m_w[24];
};

struct CSPHSDARSTunerStubMsg0 {
    CSPHSDARSTunerStubMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[276];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSPHSDARSTunerStubSub &sub(int off) { return *(CSPHSDARSTunerStubSub *)(m_raw + off); }
};

class CSPHSDARSTunerStub {
public:
    void post80000000(const int &v) __asm__("FUN_091a1e48");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSPHSDARSTunerStubMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSPHSDARSTunerStubClientList m_clients;
};

void CSPHSDARSTunerStub::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHSDARSTunerStubMsg0 *msg = new CSPHSDARSTunerStubMsg0(address, 0x200, 0x80000000);
        msg->word(272) = v;
        send(client, msg);
    }
}
