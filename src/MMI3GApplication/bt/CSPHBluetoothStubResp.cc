/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN12CSPHStubMsg1C1ERKiij=0x09137364 _ZN12CSPHStubMsg1nwEj=0x0807e738 _ZN12CSPHStubMsg2C1ERKiij=0x0913a728 _ZN12CSPHStubMsg2nwEj=0x0807e738 */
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

struct CSPHStubMsg2 {
    CSPHStubMsg2(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_data[104];
};

struct CSPHStubPayload {
    char m_0[16];
    int m_16;
    char m_20[12];
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};

class CSPHBluetoothStubResp {
public:
    void resp09134694(const int &value) __asm__("FUN_09134694");
    void resp0913472c(const int &value) __asm__("FUN_0913472c");
    void resp091347c4(const int &value) __asm__("FUN_091347c4");
    void resp0913485c(const int &value) __asm__("FUN_0913485c");
    void resp091348f4(const int &value) __asm__("FUN_091348f4");
    void resp0913498c(const int &value) __asm__("FUN_0913498c");
    void resp09134bb4(const int &value) __asm__("FUN_09134bb4");
    void resp09134e94(const int &value) __asm__("FUN_09134e94");
    void resp09138d08(const int &value) __asm__("FUN_09138d08");
    void resp09138e3c(const int &value) __asm__("FUN_09138e3c");
    void resp09138f8c(const int &value) __asm__("FUN_09138f8c");
    void resp09139020(const char &value) __asm__("FUN_09139020");
    void resp091390b4(const char &value) __asm__("FUN_091390b4");
    void resp09139148(const char &value) __asm__("FUN_09139148");
    void resp09138d9c(const int &a, const int &b) __asm__("FUN_09138d9c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void post(int client, void *msg) __asm__("FUN_0806f404");
    char m_0[16];
    CSPHStubClientList m_clients;
};

void CSPHBluetoothStubResp::resp09134694(const int &value)
{
    int client = findClient(0x8000000d);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x8000000d);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp0913472c(const int &value)
{
    int client = findClient(0x8000000c);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x8000000c);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp091347c4(const int &value)
{
    int client = findClient(0x8000000b);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x8000000b);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp0913485c(const int &value)
{
    int client = findClient(0x80000009);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000009);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp091348f4(const int &value)
{
    int client = findClient(0x8000000a);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x8000000a);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp0913498c(const int &value)
{
    int client = findClient(0x80000008);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000008);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp09134bb4(const int &value)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000007);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp09134e94(const int &value)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg1 *msg = new CSPHStubMsg1(address, 0x200, 0x80000006);
        *(int *)(msg->m_data + 0xf0) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp09138d08(const int &value)
{
    int client = findClient(0x80000007);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg2 *msg = new CSPHStubMsg2(address, 0x200, 0x80000007);
        CSPHStubPayload *payload = (CSPHStubPayload *)(msg->m_data + 56);
        payload->m_44 = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp09138e3c(const int &value)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg2 *msg = new CSPHStubMsg2(address, 0x200, 0x80000005);
        CSPHStubPayload *payload = (CSPHStubPayload *)(msg->m_data + 56);
        payload->m_32 = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp09138f8c(const int &value)
{
    int client = findClient(0x80000003);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg2 *msg = new CSPHStubMsg2(address, 0x200, 0x80000003);
        CSPHStubPayload *payload = (CSPHStubPayload *)(msg->m_data + 56);
        payload->m_16 = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp09139020(const char &value)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg2 *msg = new CSPHStubMsg2(address, 0x200, 0x80000002);
        *(char *)(msg->m_data + 68) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp091390b4(const char &value)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg2 *msg = new CSPHStubMsg2(address, 0x200, 0x80000001);
        *(char *)(msg->m_data + 68) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp09139148(const char &value)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg2 *msg = new CSPHStubMsg2(address, 0x200, 0x80000000);
        *(char *)(msg->m_data + 68) = value;
        post(client, msg);
    }
}

void CSPHBluetoothStubResp::resp09138d9c(const int &a, const int &b)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSPHStubMsg2 *msg = new CSPHStubMsg2(address, 0x200, 0x80000006);
        CSPHStubPayload *payload = (CSPHStubPayload *)(msg->m_data + 56);
        payload->m_36 = a;
        payload->m_40 = b;
        post(client, msg);
    }
}
