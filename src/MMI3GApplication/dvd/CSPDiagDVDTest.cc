/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN18CSPDiagDVDTestMsg0nwEj=0x0807e738 _ZN18CSPDiagDVDTestMsg0C1ERKiij=0x085f20e0 */

struct CSPDiagDVDTestClient {
    int m_0[2];
    int m_address;
};

struct CSPDiagDVDTestClientList {
    CSPDiagDVDTestClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSPDiagDVDTestSub {
    int m_w[24];
};

struct CSPDiagDVDTestMsg0 {
    CSPDiagDVDTestMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[88];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSPDiagDVDTestSub &sub(int off) { return *(CSPDiagDVDTestSub *)(m_raw + off); }
};

class CSPDiagDVDTest {
public:
    void post80000000(const int &v) __asm__("FUN_085f1674");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSPDiagDVDTestMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSPDiagDVDTestClientList m_clients;
};

void CSPDiagDVDTest::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPDiagDVDTestMsg0 *msg = new CSPDiagDVDTestMsg0(address, 0x200, 0x80000000);
        CSPDiagDVDTestSub &s = msg->sub(56);
        s.m_w[7] = v;
        send(client, msg);
    }
}
