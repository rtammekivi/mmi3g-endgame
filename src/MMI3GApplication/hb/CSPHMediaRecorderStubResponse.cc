/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN28MediaRecorderStubResponseMsgC1ERKiij=0x0919230c */

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct MediaRecorderPosition {
    int m_0[2];
};

struct MediaRecorderStubResponseMsg {
    MediaRecorderStubResponseMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[332];
        int m_332;
        MediaRecorderPosition m_336;
        int m_344;
    };
    Body &body() { return m_56; }

    char m_0[56];
    Body m_56;
};

class CSPHMediaRecorderStub {
public:
    void responseRecordPosition(const int &a, const MediaRecorderPosition &b, const int &c) __asm__("FUN_0918fb9c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, MediaRecorderStubResponseMsg *msg) __asm__("FUN_0806f404");

    char m_0[16];
    CHBStubClientList m_16;
};

void CSPHMediaRecorderStub::responseRecordPosition(const int &a, const MediaRecorderPosition &b, const int &c)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        MediaRecorderStubResponseMsg *msg = new MediaRecorderStubResponseMsg(m_16.at(client).m_8, 512, 0x80000001);
        msg->body().m_332 = a;
        msg->body().m_336 = b;
        msg->body().m_344 = c;
        send(client, msg);
    }
}
