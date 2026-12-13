/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CAudioMsgnwEj=0x0807e738 _ZN9CAudioMsgC1ERKiij=0x08391e80 _ZN13CAudioDataMsgnwEj=0x0807e738 _ZN13CAudioDataMsgC1ERKiij=0x08391e80 */

struct CAudioClient {
    int m_0[2];
    int m_address;
};

struct CAudioClientList {
    CAudioClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CAudioMsgBody {
    char m_0[52];
    int m_first;
    int m_pad;
    int m_second;
};

struct CAudioMsgBytes {
    char m_0[120];
    unsigned char m_a;
    unsigned char m_b;
    unsigned char m_c;
};

struct CAudioMsg {
    CAudioMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_0[120];
    CAudioMsgBody m_body;
    int m_pad2;
    int m_third;
    CAudioMsgBytes &bytes() { return *(CAudioMsgBytes *)((char *)this + 56); }
};

struct CAudioData {
    void setFirst(const int &v) { m_first = v; }
    void setA(const unsigned char &v) { m_a = v; }
    void setB(const unsigned char &v) { m_b = v; }
    void setC(const unsigned char &v) { m_c = v; }
    char m_0[120];
    unsigned char m_a;
    unsigned char m_b;
    int m_first;
    unsigned char m_c;
    int m_tail;
};

struct CAudioDataMsg {
    CAudioDataMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_0[56];
    CAudioData m_data;
};

class CGAudioManagementDevCtrl {
public:
    void postE(const int &first, const int &second, const int &third) __asm__("FUN_0838f8ac");
    void postF(const int &first, const unsigned char &a, const unsigned char &b, const unsigned char &c) __asm__("FUN_0838fcb8");
    void postG(const int &first, const unsigned char &a, const unsigned char &b, const unsigned char &c) __asm__("FUN_0838fbf0");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CAudioMsg *msg) __asm__("FUN_0806f404");
    void send(int client, CAudioDataMsg *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CAudioClientList m_clients;
};

void CGAudioManagementDevCtrl::postE(const int &first, const int &second, const int &third)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        CAudioMsg *msg = new CAudioMsg(m_clients.at(client).m_address, 0x200, 0x80000004);
        CAudioMsgBody &body = msg->m_body;
        body.m_first = first;
        body.m_second = second;
        msg->m_third = third;
        send(client, msg);
    }
}

void CGAudioManagementDevCtrl::postF(const int &first, const unsigned char &a, const unsigned char &b, const unsigned char &c)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        CAudioMsg *msg = new CAudioMsg(m_clients.at(client).m_address, 0x200, 0x80000005);
        CAudioMsgBytes &bytes = msg->bytes();
        CAudioMsgBody &body = msg->m_body;
        body.m_first = first;
        bytes.m_a = a;
        bytes.m_b = b;
        bytes.m_c = c;
        send(client, msg);
    }
}

void CGAudioManagementDevCtrl::postG(const int &first, const unsigned char &a, const unsigned char &b, const unsigned char &c)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        CAudioDataMsg *msg = new CAudioDataMsg(m_clients.at(client).m_address, 0x200, 0x80000006);
        msg->m_data.setFirst(first);
        msg->m_data.setA(a);
        msg->m_data.setB(b);
        msg->m_data.setC(c);
        send(client, msg);
    }
}
