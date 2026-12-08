/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CBTStubMsgC1ERKiij=0x08fb4418 _ZN10CBTStubMsgnwEj=0x0807e738 */
struct CBTStubClient {
    int m_0[2];
    int m_address;
};

struct CBTStubClientList {
    CBTStubClient &at(int i) __asm__("FUN_08060c80");
    int m_0;
};

struct CBTStubString {
    int assign(const CBTStubString &other) __asm__("FUN_08f6e4dc");
    char m_0[4];
};

struct CBTStubPayload {
    char m_0[160];
    int m_a;
    int m_b;
    int m_8;
    int m_c;
    int m_d;
};

struct CBTStubList {
    int assign(const CBTStubList &other) __asm__("FUN_08fb19bc");
    char m_0[4];
};

struct CBTStubPayload2 {
    char m_0[188];
    int m_188;
    char m_192[224];
    int m_416;
};

struct CBTStubValueA {
    int assign(const CBTStubValueA &other) __asm__("FUN_08f6e1bc");
    char m_0[4];
};

struct CBTStubValueB {
    int assign(const CBTStubValueB &other) __asm__("FUN_08f6e78c");
    char m_0[4];
};

struct CBTStubPayload3 {
    char m_0[0x12c];
    CBTStubValueA m_12c;
    char m_130[0x17c - 0x130];
    int m_17c;
};

struct CBTStubPayload4 {
    char m_0[0x180];
    CBTStubValueB m_180;
    char m_184[0x194 - 0x184];
    short m_194;
    short m_196;
    int m_198;
};

struct CBTStubMsg {
    CBTStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_data[0x208];
};

class CSGBluetoothStubResp {
public:
    void resp17(const CBTStubValueA &a, const int &b) __asm__("FUN_08fb1260");
    void resp18(const CBTStubValueB &a, const short &b, const int &c) __asm__("FUN_08fb119c");
    void resp15(const int &a, const int &b) __asm__("FUN_08fb1058");
    void resp16(const CBTStubList &value) __asm__("FUN_08fb2204");
    void resp12(const int &a, const int &b) __asm__("FUN_08fb1918");
    void resp13(const int &a, const int &b) __asm__("FUN_08fb17dc");
    void resp14(const CBTStubString &value) __asm__("FUN_08fb1314");
    void resp1(const int &value) __asm__("FUN_08fb0f28");
    void resp2(const int &value) __asm__("FUN_08fb0fc0");
    void resp3(const int &value) __asm__("FUN_08fb1104");
    void resp4(const int &value) __asm__("FUN_08fb13b4");
    void resp5(const short &value) __asm__("FUN_08fb144c");
    void resp6(const int &value) __asm__("FUN_08fb14e4");
    void resp7(const int &value) __asm__("FUN_08fb157c");
    void resp8(const int &value) __asm__("FUN_08fb1614");
    void resp9(const int &value) __asm__("FUN_08fb16ac");
    void resp10(const int &value) __asm__("FUN_08fb1744");
    void resp11(const int &value) __asm__("FUN_08fb1880");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void post(int client, CBTStubMsg *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CBTStubClientList m_clients;
};

void CSGBluetoothStubResp::resp1(const int &value)
{
    int client = findClient(0x8000000f);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x8000000f);
        *(int *)(msg->m_data + 0x1dc) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp2(const int &value)
{
    int client = findClient(0x8000000e);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x8000000e);
        *(int *)(msg->m_data + 0xf8) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp3(const int &value)
{
    int client = findClient(0x8000000c);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x8000000c);
        *(int *)(msg->m_data + 0x1d4) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp4(const int &value)
{
    int client = findClient(0x8000000a);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x8000000a);
        *(int *)(msg->m_data + 0x104) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp5(const short &value)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000001);
        *(short *)(msg->m_data + 0x100) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp6(const int &value)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000007);
        *(int *)(msg->m_data + 0xfc) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp7(const int &value)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000003);
        *(int *)(msg->m_data + 0xf8) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp8(const int &value)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000000);
        *(int *)(msg->m_data + 0xf4) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp9(const int &value)
{
    int client = findClient(0x80000008);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000008);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp10(const int &value)
{
    int client = findClient(0x80000009);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000009);
        *(int *)(msg->m_data + 0xec) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp11(const int &value)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000006);
        *(int *)(msg->m_data + 0xe0) = value;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp12(const int &a, const int &b)
{
    int client = findClient(0x80000010);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000010);
        CBTStubPayload *payload = (CBTStubPayload *)(msg->m_data + 56);
        payload->m_a = a;
        payload->m_b = b;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp13(const int &a, const int &b)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000002);
        CBTStubPayload *payload = (CBTStubPayload *)(msg->m_data + 56);
        payload->m_c = a;
        payload->m_d = b;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp14(const CBTStubString &value)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000004);
        ((CBTStubString *)(msg->m_data + 0x108))->assign(value);
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp15(const int &a, const int &b)
{
    int client = findClient(0x8000000d);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x8000000d);
        CBTStubPayload2 *payload = (CBTStubPayload2 *)(msg->m_data + 56);
        payload->m_188 = a;
        payload->m_416 = b;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp16(const CBTStubList &value)
{
    int client = findClient(0x80000011);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000011);
        ((CBTStubList *)(msg->m_data + 0x1e0))->assign(value);
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp17(const CBTStubValueA &a, const int &b)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x80000005);
        CBTStubPayload3 *payload = (CBTStubPayload3 *)(msg->m_data + 56);
        payload->m_12c.assign(a);
        payload->m_17c = b;
        post(client, msg);
    }
}

void CSGBluetoothStubResp::resp18(const CBTStubValueB &a, const short &b, const int &c)
{
    int client = findClient(0x8000000b);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CBTStubMsg *msg = new CBTStubMsg(address, 0x200, 0x8000000b);
        CBTStubPayload4 *payload = (CBTStubPayload4 *)(msg->m_data + 56);
        payload->m_180.assign(a);
        payload->m_194 = b;
        payload->m_198 = c;
        post(client, msg);
    }
}
