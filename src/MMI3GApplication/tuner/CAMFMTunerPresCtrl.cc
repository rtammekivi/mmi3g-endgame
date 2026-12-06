/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN22CAMFMTunerPresCtrlMsg0nwEj=0x0807e738 _ZN22CAMFMTunerPresCtrlMsg0C1ERKiij=0x0912cdc4 _ZN22CAMFMTunerPresCtrlMsg1nwEj=0x0807e738 _ZN22CAMFMTunerPresCtrlMsg1C1ERKiij=0x0852820c */

struct CAMFMTunerPresCtrlClient {
    int m_0[2];
    int m_address;
};

struct CAMFMTunerPresCtrlClientList {
    CAMFMTunerPresCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CAMFMTunerPresCtrlSub {
    int m_w[24];
};

struct CAMFMTunerPresCtrlP80641d0 {
    CAMFMTunerPresCtrlP80641d0 &operator=(const CAMFMTunerPresCtrlP80641d0 &p) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct CAMFMTunerPresCtrlMsg0 {
    CAMFMTunerPresCtrlMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[300];
    int &word(int off) { return *(int *)(m_raw + off); }
    CAMFMTunerPresCtrlSub &sub(int off) { return *(CAMFMTunerPresCtrlSub *)(m_raw + off); }
};

struct CAMFMTunerPresCtrlMsg1 {
    CAMFMTunerPresCtrlMsg1(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[60];
    int &word(int off) { return *(int *)(m_raw + off); }
    CAMFMTunerPresCtrlSub &sub(int off) { return *(CAMFMTunerPresCtrlSub *)(m_raw + off); }
};

class CAMFMTunerPresCtrl {
public:
    void post80000003(const int &v) __asm__("FUN_0912ad6c");
    void post80000004(const int &v) __asm__("FUN_0912acd4");
    void post80000000(const int &v) __asm__("FUN_0912ac3c");
    void post80000001(const int &v) __asm__("FUN_0912aba4");
    void post80000002(const int &v) __asm__("FUN_0912ab0c");
    void post80000000_2(const CAMFMTunerPresCtrlP80641d0 &v) __asm__("FUN_08527458");
    void post80000001_2(const CAMFMTunerPresCtrlP80641d0 &v) __asm__("FUN_085273bc");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CAMFMTunerPresCtrlMsg0 *msg) __asm__("FUN_0806f404");
    void send(int client, CAMFMTunerPresCtrlMsg1 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CAMFMTunerPresCtrlClientList m_clients;
};

void CAMFMTunerPresCtrl::post80000003(const int &v)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAMFMTunerPresCtrlMsg0 *msg = new CAMFMTunerPresCtrlMsg0(address, 0x200, 0x80000003);
        msg->word(280) = v;
        send(client, msg);
    }
}

void CAMFMTunerPresCtrl::post80000004(const int &v)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAMFMTunerPresCtrlMsg0 *msg = new CAMFMTunerPresCtrlMsg0(address, 0x200, 0x80000004);
        msg->word(284) = v;
        send(client, msg);
    }
}

void CAMFMTunerPresCtrl::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAMFMTunerPresCtrlMsg0 *msg = new CAMFMTunerPresCtrlMsg0(address, 0x200, 0x80000000);
        msg->word(288) = v;
        send(client, msg);
    }
}

void CAMFMTunerPresCtrl::post80000001(const int &v)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAMFMTunerPresCtrlMsg0 *msg = new CAMFMTunerPresCtrlMsg0(address, 0x200, 0x80000001);
        msg->word(292) = v;
        send(client, msg);
    }
}

void CAMFMTunerPresCtrl::post80000002(const int &v)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAMFMTunerPresCtrlMsg0 *msg = new CAMFMTunerPresCtrlMsg0(address, 0x200, 0x80000002);
        msg->word(296) = v;
        send(client, msg);
    }
}

void CAMFMTunerPresCtrl::post80000000_2(const CAMFMTunerPresCtrlP80641d0 &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAMFMTunerPresCtrlMsg1 *msg = new CAMFMTunerPresCtrlMsg1(address, 0x200, 0x80000000);
        *(CAMFMTunerPresCtrlP80641d0 *)(msg->m_raw + 56) = v;
        send(client, msg);
    }
}

void CAMFMTunerPresCtrl::post80000001_2(const CAMFMTunerPresCtrlP80641d0 &v)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CAMFMTunerPresCtrlMsg1 *msg = new CAMFMTunerPresCtrlMsg1(address, 0x200, 0x80000001);
        *(CAMFMTunerPresCtrlP80641d0 *)(msg->m_raw + 56) = v;
        send(client, msg);
    }
}
