/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CSPHStubMsg1C1ERKiij=0x09137364 _ZN12CSPHStubMsg1nwEj=0x0807e738 */
#include "CHBString.h"

struct CSPHStubClient {
    int m_0[2];
    int m_address;
};

struct CSPHStubClientList {
    CSPHStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSPHStubMsg1 {
    CSPHStubMsg1(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_data[0x108];
};

struct CSPHStubList {
    int assign(const CSPHStubList &other) __asm__("FUN_080d6bd4");
    char m_0[4];
};

struct CSPHStubPayloadA {
    char m_0[184];
    int m_184;
    char m_188[16];
    int m_204;
};

struct CSPHStubPayloadB {
    char m_0[172];
    CHBString m_172;
    CHBString m_176;
    int m_180;
    int m_184;
    CSPHStubList m_188;
};

class CSPHBluetoothStubResp2 {
public:
    void respA(const int &a, const int &b) __asm__("FUN_09134c4c");
    void respB(const CHBString &a, const int &b, const int &c) __asm__("FUN_09134dd4");
    void respC(const CHBString &a, const CHBString &b, const int &c) __asm__("FUN_09134a24");
    void respD(const CHBString &a, const CHBString &b, const int &c, const int &d) __asm__("FUN_09134f2c");
    void respE(const CHBString &a, const CHBString &b, const CSPHStubList &c, const int &d) __asm__("FUN_09134cf4");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void post(int client, CSPHStubMsg1 *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CSPHStubClientList m_clients;
};


void CSPHBluetoothStubResp2::respA(const int &a, const int &b)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000004);
        CSPHStubPayloadA *payload = (CSPHStubPayloadA *)(msg->m_data + 56);
        payload->m_204 = a;
        payload->m_184 = b;
        post(client, msg);
    }
}


void CSPHBluetoothStubResp2::respB(const CHBString &a, const int &b, const int &c)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000002);
        CSPHStubPayloadB *payload = (CSPHStubPayloadB *)(msg->m_data + 56);
        payload->m_172 = a;
        payload->m_180 = b;
        payload->m_184 = c;
        post(client, msg);
    }
}


void CSPHBluetoothStubResp2::respC(const CHBString &a, const CHBString &b, const int &c)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000003);
        CSPHStubPayloadB *payload = (CSPHStubPayloadB *)(msg->m_data + 56);
        payload->m_172 = a;
        payload->m_176 = b;
        payload->m_184 = c;
        post(client, msg);
    }
}


void CSPHBluetoothStubResp2::respD(const CHBString &a, const CHBString &b, const int &c, const int &d)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000001);
        CSPHStubPayloadB *payload = (CSPHStubPayloadB *)(msg->m_data + 56);
        payload->m_172 = a;
        payload->m_176 = b;
        payload->m_180 = c;
        payload->m_184 = d;
        post(client, msg);
    }
}


void CSPHBluetoothStubResp2::respE(const CHBString &a, const CHBString &b, const CSPHStubList &c, const int &d)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000005);
        CSPHStubPayloadB *payload = (CSPHStubPayloadB *)(msg->m_data + 56);
        payload->m_172 = a;
        payload->m_176 = b;
        payload->m_188.assign(c);
        payload->m_184 = d;
        post(client, msg);
    }
}

