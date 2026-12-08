/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN21CTIMTunerPresCtrlMsg0nwEj=0x0807e738 _ZN21CTIMTunerPresCtrlMsg0C1ERKiij=0x091b9a34 */

struct CTIMTunerPresCtrlClient {
    int m_0[2];
    int m_address;
};

struct CTIMTunerPresCtrlClientList {
    CTIMTunerPresCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CTIMTunerPresCtrlSub {
    int m_w[24];
};

struct CTIMTunerPresCtrlMsg0 {
    CTIMTunerPresCtrlMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[132];
    int &word(int off) { return *(int *)(m_raw + off); }
    CTIMTunerPresCtrlSub &sub(int off) { return *(CTIMTunerPresCtrlSub *)(m_raw + off); }
};

class CTIMTunerPresCtrl {
public:
    void post80000000(const int &v) __asm__("FUN_091b8420");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CTIMTunerPresCtrlMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CTIMTunerPresCtrlClientList m_clients;
};

void CTIMTunerPresCtrl::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CTIMTunerPresCtrlMsg0 *msg = new CTIMTunerPresCtrlMsg0(address, 0x200, 0x80000000);
        CTIMTunerPresCtrlSub &s = msg->sub(120);
        s.m_w[2] = v;
        send(client, msg);
    }
}
