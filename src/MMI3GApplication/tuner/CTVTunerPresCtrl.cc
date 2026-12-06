/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN20CTVTunerPresCtrlMsg0nwEj=0x0807e738 _ZN20CTVTunerPresCtrlMsg0C1ERKiij=0x091c23f4 */

struct CTVTunerPresCtrlClient {
    int m_0[2];
    int m_address;
};

struct CTVTunerPresCtrlClientList {
    CTVTunerPresCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CTVTunerPresCtrlSub {
    int m_w[24];
};

struct CTVTunerPresCtrlMsg0 {
    CTVTunerPresCtrlMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[440];
    int &word(int off) { return *(int *)(m_raw + off); }
    CTVTunerPresCtrlSub &sub(int off) { return *(CTVTunerPresCtrlSub *)(m_raw + off); }
};

class CTVTunerPresCtrl {
public:
    void post80000000(const int &v) __asm__("FUN_091bf594");
    void post80000001(const int &v) __asm__("FUN_091bf4fc");
    void post80000002(const int &v) __asm__("FUN_091bf464");
    void post80000003(const int &v) __asm__("FUN_091bf3cc");
    void post80000004(const int &v) __asm__("FUN_091bf334");
    void post80000005(const int &v) __asm__("FUN_091bf29c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CTVTunerPresCtrlMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CTVTunerPresCtrlClientList m_clients;
};

void CTVTunerPresCtrl::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CTVTunerPresCtrlMsg0 *msg = new CTVTunerPresCtrlMsg0(address, 0x200, 0x80000000);
        msg->word(436) = v;
        send(client, msg);
    }
}

void CTVTunerPresCtrl::post80000001(const int &v)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CTVTunerPresCtrlMsg0 *msg = new CTVTunerPresCtrlMsg0(address, 0x200, 0x80000001);
        msg->word(436) = v;
        send(client, msg);
    }
}

void CTVTunerPresCtrl::post80000002(const int &v)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CTVTunerPresCtrlMsg0 *msg = new CTVTunerPresCtrlMsg0(address, 0x200, 0x80000002);
        msg->word(436) = v;
        send(client, msg);
    }
}

void CTVTunerPresCtrl::post80000003(const int &v)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CTVTunerPresCtrlMsg0 *msg = new CTVTunerPresCtrlMsg0(address, 0x200, 0x80000003);
        msg->word(436) = v;
        send(client, msg);
    }
}

void CTVTunerPresCtrl::post80000004(const int &v)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CTVTunerPresCtrlMsg0 *msg = new CTVTunerPresCtrlMsg0(address, 0x200, 0x80000004);
        msg->word(436) = v;
        send(client, msg);
    }
}

void CTVTunerPresCtrl::post80000005(const int &v)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CTVTunerPresCtrlMsg0 *msg = new CTVTunerPresCtrlMsg0(address, 0x200, 0x80000005);
        msg->word(436) = v;
        send(client, msg);
    }
}
