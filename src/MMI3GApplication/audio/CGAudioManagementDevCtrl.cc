/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN28CGAudioManagementDevCtrlMsg0nwEj=0x0807e738 _ZN28CGAudioManagementDevCtrlMsg0C1ERKiij=0x08391e80 */

struct CGAudioManagementDevCtrlClient {
    int m_0[2];
    int m_address;
};

struct CGAudioManagementDevCtrlClientList {
    CGAudioManagementDevCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CGAudioManagementDevCtrlSub {
    int m_w[24];
};

struct CGAudioManagementDevCtrlMsg0 {
    CGAudioManagementDevCtrlMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[192];
    int &word(int off) { return *(int *)(m_raw + off); }
    CGAudioManagementDevCtrlSub &sub(int off) { return *(CGAudioManagementDevCtrlSub *)(m_raw + off); }
};

class CGAudioManagementDevCtrl {
public:
    void post80000001(const int &a, const int &b) __asm__("FUN_0838fb4c");
    void post80000000(const int &a, const int &b) __asm__("FUN_0838faa8");
    void post80000002(const int &a, const int &b) __asm__("FUN_0838fa04");
    void post80000003(const int &a, const int &b) __asm__("FUN_0838f960");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CGAudioManagementDevCtrlMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CGAudioManagementDevCtrlClientList m_clients;
};

void CGAudioManagementDevCtrl::post80000001(const int &a, const int &b)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CGAudioManagementDevCtrlMsg0 *msg = new CGAudioManagementDevCtrlMsg0(address, 0x200, 0x80000001);
        CGAudioManagementDevCtrlSub &s = msg->sub(120);
        s.m_w[13] = a;
        s.m_w[15] = b;
        send(client, msg);
    }
}

void CGAudioManagementDevCtrl::post80000000(const int &a, const int &b)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CGAudioManagementDevCtrlMsg0 *msg = new CGAudioManagementDevCtrlMsg0(address, 0x200, 0x80000000);
        CGAudioManagementDevCtrlSub &s = msg->sub(120);
        s.m_w[13] = a;
        s.m_w[15] = b;
        send(client, msg);
    }
}

void CGAudioManagementDevCtrl::post80000002(const int &a, const int &b)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CGAudioManagementDevCtrlMsg0 *msg = new CGAudioManagementDevCtrlMsg0(address, 0x200, 0x80000002);
        CGAudioManagementDevCtrlSub &s = msg->sub(120);
        s.m_w[13] = a;
        s.m_w[15] = b;
        send(client, msg);
    }
}

void CGAudioManagementDevCtrl::post80000003(const int &a, const int &b)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CGAudioManagementDevCtrlMsg0 *msg = new CGAudioManagementDevCtrlMsg0(address, 0x200, 0x80000003);
        CGAudioManagementDevCtrlSub &s = msg->sub(120);
        s.m_w[13] = a;
        s.m_w[15] = b;
        send(client, msg);
    }
}
