/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN21CPMMEPlayerDBLCtrlMsgnwEj=0x0807e738 _ZN21CPMMEPlayerDBLCtrlMsgC1ERKiij=0x0918a9fc */

struct CPMMEPlayerDBLCtrlClient {
    int m_0[2];
    int m_address;
};

struct CPMMEPlayerDBLCtrlClientList {
    CPMMEPlayerDBLCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CPMMEPlayerDBLCtrlMsg {
    CPMMEPlayerDBLCtrlMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[60];
    int &word(int off) { return *(int *)(m_raw + off); }
};

class CPMMEPlayerDBLCtrl {
public:
    void post80000000(const int &v) __asm__("FUN_09189dc4");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CPMMEPlayerDBLCtrlClientList m_clients;
};

void CPMMEPlayerDBLCtrl::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerDBLCtrlMsg *msg = new CPMMEPlayerDBLCtrlMsg(address, 0x200, 0x80000000);
        msg->word(56) = v;
        send(client, msg);
    }
}
