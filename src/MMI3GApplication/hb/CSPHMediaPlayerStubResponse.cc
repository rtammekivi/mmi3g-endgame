/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN26MediaPlayerStubResponseMsgC1ERKiij=0x0918712c */

#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct MediaPlayerValue {
    int m_0[2];
};

struct MediaPlayerTrackInfo {
    MediaPlayerValue m_0;
    CHBString m_8;
    int m_12;
    CHBString m_16;
    long long m_20;
    long long m_28;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
    CHBString m_60;
    long long m_64;
    long long m_72;
    long long m_80;
    int m_88;
};

struct MediaPlayerStubResponseMsg {
    MediaPlayerStubResponseMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[456];
        MediaPlayerTrackInfo m_456;
        char m_548[20];
    };
    Body &body() { return m_56; }

    char m_0[56];
    Body m_56;
};

class CSPHMediaPlayerStub {
public:
    void responseTrackInfo(const MediaPlayerTrackInfo &a) __asm__("FUN_091838fc");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, MediaPlayerStubResponseMsg *msg) __asm__("FUN_0806f404");

    char m_0[16];
    CHBStubClientList m_16;
};

void CSPHMediaPlayerStub::responseTrackInfo(const MediaPlayerTrackInfo &a)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        MediaPlayerStubResponseMsg *msg = new MediaPlayerStubResponseMsg(m_16.at(client).m_8, 512, 0x80000001);
        msg->body().m_456 = a;
        send(client, msg);
    }
}
