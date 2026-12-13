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

struct CPMMEPlayerPresCtrlObjB {
    CPMMEPlayerPresCtrlObjB &operator=(const CPMMEPlayerPresCtrlObjB &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct CPMMEPlayerPresCtrlPair {
    int m_a;
    int m_b;
};

struct CPMMEPlayerPresCtrlPayload {
    char m_0[444];
    CPMMEPlayerPresCtrlPair m_pair;
    int m_c;
    char m_pad[92];
    CPMMEPlayerPresCtrlObjB m_obj;
};

struct CPMMEPlayerPresCtrlMsg {
    CPMMEPlayerPresCtrlMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[624];
    CPMMEPlayerPresCtrlPayload &payload() { return *(CPMMEPlayerPresCtrlPayload *)(m_raw + 56); }
};

class CPMMEPlayerPresCtrl {
public:
    void post80000002(const CPMMEPlayerPresCtrlPair &a, const CPMMEPlayerPresCtrlObjB &b) __asm__("FUN_09183844");
    void post80000004(const CPMMEPlayerPresCtrlPair &a, const int &c) __asm__("FUN_09183a30");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CPMMEPlayerPresCtrlClientList m_clients;
};

void CPMMEPlayerPresCtrl::post80000002(const CPMMEPlayerPresCtrlPair &a, const CPMMEPlayerPresCtrlObjB &b)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsg *msg = new CPMMEPlayerPresCtrlMsg(address, 0x200, 0x80000002);
        CPMMEPlayerPresCtrlPayload &p = msg->payload();
        p.m_pair = a;
        p.m_obj = b;
        send(client, msg);
    }
}

void CPMMEPlayerPresCtrl::post80000004(const CPMMEPlayerPresCtrlPair &a, const int &c)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEPlayerPresCtrlMsg *msg = new CPMMEPlayerPresCtrlMsg(address, 0x200, 0x80000004);
        CPMMEPlayerPresCtrlPayload &p = msg->payload();
        p.m_pair = a;
        p.m_c = c;
        send(client, msg);
    }
}
