/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN17CSGBrowserStubMsgnwEj=0x0807e738 _ZN17CSGBrowserStubMsgC1ERKiij=0x08f6b564 */

struct CSGBrowserStubClient {
    int m_0[2];
    int m_address;
};

struct CSGBrowserStubClientList {
    CSGBrowserStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSGBrowserStubPayload {
    int m_0[16];
    int m_state;
    int m_68;
};

struct CSGBrowserStubMsg {
    CSGBrowserStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGBrowserStubPayload &payload() { return m_payload; }

    char m_header[56];
    CSGBrowserStubPayload m_payload;
};

class CSGBrowserStub {
public:
    void postState(const int &state) __asm__("FUN_08f694a4");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSGBrowserStubMsg *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSGBrowserStubClientList m_clients;
};

void CSGBrowserStub::postState(const int &state)
{
    int client = findClient(0x8000000e);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, 0x200, 0x8000000e);
        CSGBrowserStubPayload &payload = msg->payload();
        payload.m_state = state;
        send(client, msg);
    }
}
