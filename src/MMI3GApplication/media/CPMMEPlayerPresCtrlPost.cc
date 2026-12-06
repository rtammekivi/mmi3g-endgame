/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CPMMEPlayerPresCtrlMsgAnwEj=0x0807e738 _ZN23CPMMEPlayerPresCtrlMsgAC1ERKiij=0x0918beac _ZN23CPMMEPlayerPresCtrlMsgBnwEj=0x0807e738 _ZN23CPMMEPlayerPresCtrlMsgBC1ERKiij=0x0918712c */

struct CPMMEPlayerPresCtrlClient {
    int m_0[2];
    int m_address;
};

struct CPMMEPlayerPresCtrlClientList {
    CPMMEPlayerPresCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CPMMEPlayerPresCtrlSub {
    int m_w[24];
};

struct CPMMEPlayerPresCtrlMsgA {
    CPMMEPlayerPresCtrlMsgA(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[64];
    int &word(int off) { return *(int *)(m_raw + off); }
    CPMMEPlayerPresCtrlSub &sub(int off) { return *(CPMMEPlayerPresCtrlSub *)(m_raw + off); }
};

struct CPMMEPlayerPresCtrlMsgB {
    CPMMEPlayerPresCtrlMsgB(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[624];
    int &word(int off) { return *(int *)(m_raw + off); }
    CPMMEPlayerPresCtrlSub &sub(int off) { return *(CPMMEPlayerPresCtrlSub *)(m_raw + off); }
};

class CPMMEPlayerPresCtrl {
public:
    void post80000001(const int &v) __asm__("FUN_0918b1b4");
    void post80000000(const int &v) __asm__("FUN_0918b244");
    void post80000007(const int &v) __asm__("FUN_09183670");
    void post80000005(const int &v) __asm__("FUN_091837ac");
    void post80000003(const int &v) __asm__("FUN_09183ad8");
    void post80000006(const int &a, const int &b) __asm__("FUN_09183708");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CPMMEPlayerPresCtrlClientList m_clients;
};

void CPMMEPlayerPresCtrl::post80000001(const int &v)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsgA *msg = new CPMMEPlayerPresCtrlMsgA(address, 0x200, 0x80000001);
        msg->word(60) = v;
        send(client, msg);
    }
}

void CPMMEPlayerPresCtrl::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsgA *msg = new CPMMEPlayerPresCtrlMsgA(address, 0x200, 0x80000000);
        msg->word(56) = v;
        send(client, msg);
    }
}

void CPMMEPlayerPresCtrl::post80000007(const int &v)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsgB *msg = new CPMMEPlayerPresCtrlMsgB(address, 0x200, 0x80000007);
        msg->word(620) = v;
        send(client, msg);
    }
}

void CPMMEPlayerPresCtrl::post80000005(const int &v)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsgB *msg = new CPMMEPlayerPresCtrlMsgB(address, 0x200, 0x80000005);
        msg->word(608) = v;
        send(client, msg);
    }
}

void CPMMEPlayerPresCtrl::post80000003(const int &v)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsgB *msg = new CPMMEPlayerPresCtrlMsgB(address, 0x200, 0x80000003);
        msg->word(496) = v;
        send(client, msg);
    }
}

void CPMMEPlayerPresCtrl::post80000006(const int &a, const int &b)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsgB *msg = new CPMMEPlayerPresCtrlMsgB(address, 0x200, 0x80000006);
        CPMMEPlayerPresCtrlSub &s = msg->sub(0x234);
        s.m_w[12] = a;
        s.m_w[13] = b;
        send(client, msg);
    }
}
