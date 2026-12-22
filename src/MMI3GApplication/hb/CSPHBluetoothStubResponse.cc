/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24BluetoothStubResponseMsgC1ERKiij=0x09137364 */

#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct BluetoothStubResponseMsg {
    BluetoothStubResponseMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[172];
        CHBString m_172;
        CHBString m_176;
        char m_180[4];
        int m_184;
        char m_188[20];
    };
    Body &body() { return m_56; }

    char m_0[56];
    Body m_56;
};

class CSPHBluetoothStub {
public:
    void responsePasskeyResponse(const CHBString &a, const CHBString &b, const int &c) __asm__("FUN_09134aec");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, BluetoothStubResponseMsg *msg) __asm__("FUN_0806f404");

    char m_0[16];
    CHBStubClientList m_16;
};

void CSPHBluetoothStub::responsePasskeyResponse(const CHBString &a, const CHBString &b, const int &c)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        BluetoothStubResponseMsg *msg = new BluetoothStubResponseMsg(m_16.at(client).m_8, 512, 0x80000000);
        msg->body().m_172 = a;
        msg->body().m_176 = b;
        msg->body().m_184 = c;
        send(client, msg);
    }
}
