/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN28CAudioManagementPresCtrlMsg0nwEj=0x0807e738 _ZN28CAudioManagementPresCtrlMsg0C1ERKiij=0x09132898 */

struct CAudioManagementPresCtrlClient {
    int m_0[2];
    int m_address;
};

struct CAudioManagementPresCtrlClientList {
    CAudioManagementPresCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CAudioManagementPresCtrlSub {
    int m_w[24];
};

struct CAudioManagementPresCtrlMsg0 {
    CAudioManagementPresCtrlMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[72];
    int &word(int off) { return *(int *)(m_raw + off); }
    CAudioManagementPresCtrlSub &sub(int off) { return *(CAudioManagementPresCtrlSub *)(m_raw + off); }
};

class CAudioManagementPresCtrl {
public:
    void post80000006(const int &a, const int &b) __asm__("FUN_0913170c");
    void post80000001(const int &a, const int &b) __asm__("FUN_091315dc");
    void post80000005(const int &a, const int &b) __asm__("FUN_0913153c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CAudioManagementPresCtrlMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CAudioManagementPresCtrlClientList m_clients;
};

void CAudioManagementPresCtrl::post80000006(const int &a, const int &b)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAudioManagementPresCtrlMsg0 *msg = new CAudioManagementPresCtrlMsg0(address, 0x200, 0x80000006);
        CAudioManagementPresCtrlSub &s = msg->sub(56);
        s.m_w[1] = a;
        s.m_w[2] = b;
        send(client, msg);
    }
}

void CAudioManagementPresCtrl::post80000001(const int &a, const int &b)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAudioManagementPresCtrlMsg0 *msg = new CAudioManagementPresCtrlMsg0(address, 0x200, 0x80000001);
        CAudioManagementPresCtrlSub &s = msg->sub(56);
        s.m_w[1] = a;
        s.m_w[3] = b;
        send(client, msg);
    }
}

void CAudioManagementPresCtrl::post80000005(const int &a, const int &b)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAudioManagementPresCtrlMsg0 *msg = new CAudioManagementPresCtrlMsg0(address, 0x200, 0x80000005);
        CAudioManagementPresCtrlSub &s = msg->sub(56);
        s.m_w[1] = a;
        s.m_w[3] = b;
        send(client, msg);
    }
}
