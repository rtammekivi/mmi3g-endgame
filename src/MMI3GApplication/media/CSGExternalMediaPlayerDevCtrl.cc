/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

/* asmtree-syms: _ZN33CSGExternalMediaPlayerDevCtrlMsg0nwEj=0x0807e738 _ZN33CSGExternalMediaPlayerDevCtrlMsg0C1ERKiij=0x0844afd4 */

struct CSGExternalMediaPlayerDevCtrlClient {
    int m_0[2];
    int m_address;
};

struct CSGExternalMediaPlayerDevCtrlClientList {
    CSGExternalMediaPlayerDevCtrlClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSGExternalMediaPlayerDevCtrlSub {
    int m_w[24];
};

struct CSGExternalMediaPlayerDevCtrlP8f6fce8 {
    CSGExternalMediaPlayerDevCtrlP8f6fce8 &operator=(const CSGExternalMediaPlayerDevCtrlP8f6fce8 &p) __asm__("FUN_08f6fce8");
    char m_raw[16];
};

struct CSGExternalMediaPlayerDevCtrlMsg0 {
    CSGExternalMediaPlayerDevCtrlMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[168];
    int &word(int off) { return *(int *)(m_raw + off); }
    CSGExternalMediaPlayerDevCtrlSub &sub(int off) { return *(CSGExternalMediaPlayerDevCtrlSub *)(m_raw + off); }
};

class CSGExternalMediaPlayerDevCtrl {
public:
    void post80000001(const CSGExternalMediaPlayerDevCtrlP8f6fce8 &v) __asm__("FUN_08449b00");
    void post80000002(const int &v) __asm__("FUN_08449a68");
    void post80000004(const int &v) __asm__("FUN_084499d0");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSGExternalMediaPlayerDevCtrlMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSGExternalMediaPlayerDevCtrlClientList m_clients;
};

void CSGExternalMediaPlayerDevCtrl::post80000001(const CSGExternalMediaPlayerDevCtrlP8f6fce8 &v)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGExternalMediaPlayerDevCtrlMsg0 *msg = new CSGExternalMediaPlayerDevCtrlMsg0(address, 0x200, 0x80000001);
        *(CSGExternalMediaPlayerDevCtrlP8f6fce8 *)(msg->m_raw + 120) = v;
        send(client, msg);
    }
}

void CSGExternalMediaPlayerDevCtrl::post80000002(const int &v)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGExternalMediaPlayerDevCtrlMsg0 *msg = new CSGExternalMediaPlayerDevCtrlMsg0(address, 0x200, 0x80000002);
        CSGExternalMediaPlayerDevCtrlSub &s = msg->sub(120);
        s.m_w[11] = v;
        send(client, msg);
    }
}

void CSGExternalMediaPlayerDevCtrl::post80000004(const int &v)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGExternalMediaPlayerDevCtrlMsg0 *msg = new CSGExternalMediaPlayerDevCtrlMsg0(address, 0x200, 0x80000004);
        CSGExternalMediaPlayerDevCtrlSub &s = msg->sub(56);
        s.m_w[15] = v;
        send(client, msg);
    }
}
