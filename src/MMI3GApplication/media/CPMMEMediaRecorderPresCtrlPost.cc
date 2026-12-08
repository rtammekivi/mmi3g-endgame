/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN29CPMMEMediaRecorderPresCtrlMsgnwEj=0x0807e738 _ZN29CPMMEMediaRecorderPresCtrlMsgC1ERKiij=0x0919230c */

struct CPMMEMediaRecorderPresCtrlClient {
    int m_0[2];
    int m_address;
};

struct CPMMEMediaRecorderPresCtrlClientList {
    CPMMEMediaRecorderPresCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CPMMEMediaRecorderPresCtrlObj {
    CPMMEMediaRecorderPresCtrlObj &operator=(const CPMMEMediaRecorderPresCtrlObj &v) __asm__("FUN_08780c34");
    char m_raw[16];
};

struct CPMMEMediaRecorderPresCtrlPayload {
    char m_0[288];
    CPMMEMediaRecorderPresCtrlObj m_obj;
    char m_pad[24];
    int m_word;
};

struct CPMMEMediaRecorderPresCtrlMsg {
    CPMMEMediaRecorderPresCtrlMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[404];
    CPMMEMediaRecorderPresCtrlPayload &payload() { return *(CPMMEMediaRecorderPresCtrlPayload *)(m_raw + 56); }
};

class CPMMEMediaRecorderPresCtrl {
public:
    void post80000000(const CPMMEMediaRecorderPresCtrlObj &a, const int &b) __asm__("FUN_0918fc50");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CPMMEMediaRecorderPresCtrlClientList m_clients;
};

void CPMMEMediaRecorderPresCtrl::post80000000(const CPMMEMediaRecorderPresCtrlObj &a, const int &b)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CPMMEMediaRecorderPresCtrlMsg *msg = new CPMMEMediaRecorderPresCtrlMsg(address, 0x200, 0x80000000);
        CPMMEMediaRecorderPresCtrlPayload &p = msg->payload();
        p.m_obj = a;
        p.m_word = b;
        send(client, msg);
    }
}
