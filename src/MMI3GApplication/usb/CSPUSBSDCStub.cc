/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CSPUSBSDCStubMsg0nwEj=0x0807e738 _ZN17CSPUSBSDCStubMsg0C1ERKiij=0x089becfc _ZN9CHBStringaSERKS_=0x080641d0 */

#include "CHBString.h"

struct CSPUSBSDCDeviceChange {
    int m_0[26];
    int m_id;
    int m_type;
    int m_state;
    CHBString m_name;
    int m_vendor;
    int m_product;
    unsigned char m_mounted;
    unsigned char m_powered;
    unsigned char m_busy;
    int m_result;
};

struct CSPUSBSDCStubClient {
    int m_0[2];
    int m_address;
};

struct CSPUSBSDCStubClientList {
    CSPUSBSDCStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CSPUSBSDCStubSub {
    int m_w[24];
};

struct CSPUSBSDCStubMsg0 {
    CSPUSBSDCStubMsg0(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[200];
    CSPUSBSDCDeviceChange &deviceChange() { return *(CSPUSBSDCDeviceChange *)(m_raw + 56); }
    int &word(int off) { return *(int *)(m_raw + off); }
    CSPUSBSDCStubSub &sub(int off) { return *(CSPUSBSDCStubSub *)(m_raw + off); }
};

class CSPUSBSDCStub {
public:
    void post80000000(const int &v) __asm__("FUN_089c285c");
    void postDeviceChange(const int &id, const int &type, const int &state, const CHBString &name, const int &vendor, const int &product, const unsigned char &mounted, const unsigned char &powered, const unsigned char &busy, const int &result) __asm__("FUN_089c2740");
    void post80000002(const int &v) __asm__("FUN_089c26a8");
    void post80000003(const int &v) __asm__("FUN_089c2610");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSPUSBSDCStubMsg0 *msg) __asm__("FUN_0806f404");

private:
    char m_0[16];
    CSPUSBSDCStubClientList m_clients;
};

void CSPUSBSDCStub::post80000000(const int &v)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPUSBSDCStubMsg0 *msg = new CSPUSBSDCStubMsg0(address, 0x200, 0x80000000);
        CSPUSBSDCStubSub &s = msg->sub(120);
        s.m_w[9] = v;
        send(client, msg);
    }
}

void CSPUSBSDCStub::postDeviceChange(const int &id, const int &type, const int &state, const CHBString &name, const int &vendor, const int &product, const unsigned char &mounted, const unsigned char &powered, const unsigned char &busy, const int &result)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPUSBSDCStubMsg0 *msg = new CSPUSBSDCStubMsg0(address, 0x200, 0x80000001);
        CSPUSBSDCDeviceChange &change = msg->deviceChange();
        change.m_id = id;
        change.m_type = type;
        change.m_state = state;
        change.m_name = name;
        change.m_vendor = vendor;
        change.m_product = product;
        change.m_mounted = mounted;
        change.m_powered = powered;
        change.m_busy = busy;
        change.m_result = result;
        send(client, msg);
    }
}

void CSPUSBSDCStub::post80000002(const int &v)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPUSBSDCStubMsg0 *msg = new CSPUSBSDCStubMsg0(address, 0x200, 0x80000002);
        msg->word(192) = v;
        send(client, msg);
    }
}

void CSPUSBSDCStub::post80000003(const int &v)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPUSBSDCStubMsg0 *msg = new CSPUSBSDCStubMsg0(address, 0x200, 0x80000003);
        msg->word(196) = v;
        send(client, msg);
    }
}
