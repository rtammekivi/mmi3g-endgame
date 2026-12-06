/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CPMMEPlayerPresCtrlMsgnwEj=0x0807e738 _ZN22CPMMEPlayerPresCtrlMsgC1ERKiij=0x0918712c */

struct CPMMEPlayerPresCtrlClient {
    int m_0[2];
    int m_address;
};

struct CPMMEPlayerPresCtrlClientList {
    CPMMEPlayerPresCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CPMMEPlayerPresCtrlObj {
    CPMMEPlayerPresCtrlObj &operator=(const CPMMEPlayerPresCtrlObj &v) __asm__("FUN_08780c34");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlPayload {
    char m_0[396];
    CPMMEPlayerPresCtrlObj m_obj;
    char m_pad[24];
    int m_word;
};

struct CPMMEPlayerPresCtrlMsg {
    CPMMEPlayerPresCtrlMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[624];
    CPMMEPlayerPresCtrlPayload &payload() { return *(CPMMEPlayerPresCtrlPayload *)(m_raw + 56); }
};

class CPMMEPlayerPresCtrl {
public:
    void post80000000(const CPMMEPlayerPresCtrlObj &a, const int &b) __asm__("FUN_09183b70");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CPMMEPlayerPresCtrlClientList m_clients;
};

void CPMMEPlayerPresCtrl::post80000000(const CPMMEPlayerPresCtrlObj &a, const int &b)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsg *msg = new CPMMEPlayerPresCtrlMsg(address, 0x200, 0x80000000);
        CPMMEPlayerPresCtrlPayload &p = msg->payload();
        p.m_obj = a;
        p.m_word = b;
        send(client, msg);
    }
}
