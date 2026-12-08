/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN23CSGMediaDetectorStubMsgnwEj=0x0807e738 _ZN23CSGMediaDetectorStubMsgC1ERKiij=0x084691dc */

struct CSGMediaDetectorStubClient {
    int m_0[2];
    int m_address;
};

struct CSGMediaDetectorStubClientList {
    CSGMediaDetectorStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSGMediaDetectorStubString {
    CSGMediaDetectorStubString &operator=(const CSGMediaDetectorStubString &v) __asm__("FUN_080641d0");
    int m_raw;
};

struct CSGMediaDetectorStubPayload {
    char m_0[112];
    CSGMediaDetectorStubString m_a;
    CSGMediaDetectorStubString m_b;
    CSGMediaDetectorStubString m_c;
};

struct CSGMediaDetectorStubMsg {
    CSGMediaDetectorStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    CSGMediaDetectorStubPayload m_p;
};

class CSGMediaDetectorStub {
public:
    void post80000000(const CSGMediaDetectorStubString &a, const CSGMediaDetectorStubString &b, const CSGMediaDetectorStubString &c) __asm__("FUN_0846806c");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSGMediaDetectorStubClientList m_clients;
};

void CSGMediaDetectorStub::post80000000(const CSGMediaDetectorStubString &a, const CSGMediaDetectorStubString &b, const CSGMediaDetectorStubString &c)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGMediaDetectorStubMsg *msg = new CSGMediaDetectorStubMsg(address, 0x200, 0x80000000);
        msg->m_p.m_a = a;
        msg->m_p.m_b = b;
        msg->m_p.m_c = c;
        send(client, msg);
    }
}
