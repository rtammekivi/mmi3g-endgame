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

struct CSGBrowserStubMsg {
    CSGBrowserStubMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) throw();
    char m_raw[128];
};

class CSGBrowserStub {
public:
    void reject(unsigned id) __asm__("FUN_08f69118");
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, CSGBrowserStubMsg *msg) __asm__("FUN_0806f2a0");

private:
    char m_0[16];
    CSGBrowserStubClientList m_clients;
    char m_20[104];
    int m_windowInvalid;
    int m_selectionInvalid;
};

void CSGBrowserStub::reject(unsigned id)
{
    int kind = 0;
    unsigned response = id;
    switch (id) {
    case 0xc0000000:
        kind = 0x203;
        m_windowInvalid = 1;
        break;
    case 0xc0000001:
        kind = 0x203;
        m_selectionInvalid = 1;
        break;
    case 0x8000000b:
        kind = 0x201;
        break;
    case 0x80000008:
        kind = 0x201;
        break;
    case 0x80000003:
        kind = 0x201;
        break;
    case 0x80000007:
        kind = 0x201;
        break;
    case 0x80000005:
        kind = 0x201;
        break;
    case 0x8000000a:
        kind = 0x201;
        break;
    case 0x8000000d:
        kind = 0x201;
        break;
    case 0x80000004:
        kind = 0x201;
        break;
    case 0x80000002:
        kind = 0x201;
        break;
    case 0x80000001:
        kind = 0x201;
        break;
    case 0x80000009:
        kind = 0x201;
        break;
    case 0x80000000:
        kind = 0x201;
        break;
    case 0x8000000c:
        kind = 0x201;
        break;
    case 0x8000000e:
        kind = 0x201;
        break;
    case 0x80000006:
        kind = 0x201;
        break;
    case 33:
        response = 0x8000000b;
        kind = 0x204;
        break;
    case 30:
        response = 0x80000008;
        kind = 0x204;
        break;
    case 15:
        response = 0x80000003;
        kind = 0x204;
        break;
    case 27:
        response = 0x80000007;
        kind = 0x204;
        break;
    case 18:
        response = 0x80000005;
        kind = 0x204;
        break;
    case 32:
        response = 0x8000000a;
        kind = 0x204;
        break;
    case 14:
        response = 0x80000002;
        kind = 0x204;
        break;
    case 13:
        response = 0x80000001;
        kind = 0x204;
        break;
    case 31:
        response = 0x80000009;
        kind = 0x204;
        break;
    case 11:
        response = 0x80000000;
        kind = 0x204;
        break;
    case 34:
        response = 0x8000000c;
        kind = 0x204;
        break;
    case 39:
        response = 0x8000000e;
        kind = 0x204;
        break;
    case 8:
        response = 0x80000006;
        kind = 0x204;
        break;
    }
    int client = findClient(response);
    if (client >= 0) {
        const int &address = m_clients.at(client).m_address;
        CSGBrowserStubMsg *msg = new CSGBrowserStubMsg(address, kind, id);
        send(client, msg);
    }
}
