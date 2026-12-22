/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBNamePairMsgC1ERKiij=0x08721f20 _ZN14CHBListPairMsgC1ERKiij=0x0872d504 */

#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBPairList {
    CHBPairList &operator=(const CHBPairList &list) __asm__("FUN_080b1208");
    int m_0[4];
};

struct CHBNamePairMsg {
    CHBNamePairMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[192];
        CHBString m_192;
        CHBString m_196;
    };
    char m_0[56];
    Body m_56;
};

struct CHBListPairMsg {
    CHBListPairMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[212];
        CHBPairList m_212;
        CHBPairList m_228;
        char m_244[96];
    };
    char m_0[56];
    Body m_56;
};

class CHBPairStub {
public:
    void postNames(const CHBString &first, const CHBString &second) __asm__("FUN_0871ff84");
    void postLists(const CHBPairList &first, const CHBPairList &second) __asm__("FUN_0872a70c");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *msg) __asm__("FUN_0806f404");

    char m_0[16];
    CHBStubClientList m_16;
};

void CHBPairStub::postNames(const CHBString &first, const CHBString &second)
{
    int client = findClient(0x8000000b);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBNamePairMsg *msg = new CHBNamePairMsg(address, 512, 0x8000000b);
        CHBNamePairMsg::Body &body = msg->m_56;
        body.m_192 = first;
        body.m_196 = second;
        send(client, msg);
    }
}

void CHBPairStub::postLists(const CHBPairList &first, const CHBPairList &second)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBListPairMsg *msg = new CHBListPairMsg(address, 512, 0x80000004);
        CHBListPairMsg::Body &body = msg->m_56;
        body.m_212 = first;
        body.m_228 = second;
        send(client, msg);
    }
}
