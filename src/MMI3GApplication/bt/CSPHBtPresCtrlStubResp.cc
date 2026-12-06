/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CSPHStubMsg2C1ERKiij=0x0913a728 _ZN12CSPHStubMsg2nwEj=0x0807e738 */
#include "CHBString.h"

struct CSPHStubClient {
    int m_0[2];
    int m_address;
};

struct CSPHStubClientList {
    CSPHStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSPHStubMsg2 {
    CSPHStubMsg2(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_data[104];
};

struct CSPHStubPayload {
    char m_0[20];
    CHBString m_20;
    CHBString m_24;
    int m_28;
};

class CSPHBtPresCtrlStubResp {
public:
    void respText(const CHBString &a, const CHBString &b, const int &c) __asm__("FUN_09138ed0");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void post(int client, CSPHStubMsg2 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CSPHStubClientList m_clients;
};

void CSPHBtPresCtrlStubResp::respText(const CHBString &a, const CHBString &b, const int &c)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg2 *msg = new CSPHStubMsg2(address, 0x200, 0x80000004);
        CSPHStubPayload *payload = (CSPHStubPayload *)(msg->m_data + 56);
        payload->m_20 = a;
        payload->m_24 = b;
        payload->m_28 = c;
        post(client, msg);
    }
}
