/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CHBNamePairMsgC1ERKiij=0x08721f20 _ZN13CHBSessionMsgC1ERKiij=0x08727680 _ZN14CHBListPairMsgC1ERKiij=0x0872d504 _ZN13CHBAccountMsgC1ERKiij=0x0872f91c _ZN13CHBContactMsgC1ERKiij=0x087249e8 _ZN15CHBDirectoryMsgC1ERKiij=0x087151c4 */

#include "CHBString.h"

struct CHBStubClient {
    int m_0[2];
    int m_8;
};

struct CHBStubClientList {
    CHBStubClient &at(int index) __asm__("FUN_08060c80");
    int m_0;
};

struct CHBRange {
    int m_0;
    int m_4;
};

struct CHBPairList {
    CHBPairList &operator=(const CHBPairList &list) __asm__("FUN_080b1208");
    int m_0[4];
};

struct CStringList {
    CStringList &operator=(const CStringList &list) __asm__("FUN_0832d5f8");
    int m_0[4];
};

struct CHBFilter {
    CHBFilter &operator=(const CHBFilter &filter) __asm__("FUN_085655c4");
    int m_0[26];
};

struct CHBNamePairMsg {
    CHBNamePairMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[68];
        CHBPairList m_68;
        char m_84;
        char m_85;
        char m_86[114];
    };
    char m_0[56];
    Body m_56;
};

struct CHBSessionMsg {
    CHBSessionMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[68];
        int m_68;
        int m_72;
        char m_76;
        char m_77[3];
        CHBString m_80;
        int m_84;
        char m_88;
        char m_89[3];
        CHBString m_92;
        int m_96;
        CHBString m_100;
        char m_104;
        char m_105[3];
        int m_108;
        int m_112;
        CHBString m_116;
    };
    char m_0[56];
    Body m_56;
};

struct CHBListPairMsg {
    CHBListPairMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[312];
        int m_312;
        CHBRange m_316;
        CHBRange m_324;
        CHBRange m_332;
    };
    char m_0[56];
    Body m_56;
};

struct CHBAccountMsg {
    CHBAccountMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[176];
        CHBString m_176;
        int m_180;
        int m_184;
        CHBString m_188;
    };
    char m_0[56];
    Body m_56;
};

struct CHBContactMsg {
    CHBContactMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[132];
        int m_132;
        CHBString m_136;
        CHBString m_140;
        CHBString m_144;
        char m_148;
        char m_149[3];
        int m_152;
    };
    char m_0[56];
    Body m_56;
};

struct CHBDirectoryMsg {
    CHBDirectoryMsg(const int &address, int kind, unsigned id);
    void *operator new(unsigned size) __asm__("FUN_0807e738");
    struct Body {
        char m_0[1804];
        int m_1804;
        CHBString m_1808;
        int m_1812;
        int m_1816;
        int m_1820;
        CHBString m_1824;
        int m_1828;
        int m_1832;
        int m_1836;
        int m_1840;
        int m_1844;
        CHBFilter m_1848;
        int m_1952;
        int m_1956;
        int m_1960;
        CStringList m_1964;
        char m_1980[196];
        CHBPairList m_2176;
        CHBPairList m_2192;
        int m_2208;
        char m_2212[360];
    };
    char m_0[56];
    Body m_56;
};

class CHBPostStub {
public:
    void postListFlags(const CHBPairList &a, const char &b, const char &c) __asm__("FUN_087205a8");
    void postSessionName(const int &a, const char &b, const CHBString &c) __asm__("FUN_0872602c");
    void postSessionPair(const int &a, const int &b, const char &c, const CHBString &d) __asm__("FUN_087260e8");
    void postSessionDetails(const int &a, const CHBString &b, const char &c, const int &d, const int &e, const CHBString &f) __asm__("FUN_08725f4c");
    void postListRanges(const int &a, const CHBRange &b, const CHBRange &c, const CHBRange &d) __asm__("FUN_08729f2c");
    void postAccount(const CHBString &a, const int &b, const int &c, const CHBString &d) __asm__("FUN_0872e9d0");
    void postContact(const int &a, const CHBString &b, const CHBString &c, const CHBString &d, const char &e, const int &f) __asm__("FUN_08723430");
    void postDirectoryLists(const CHBPairList &a, const CHBPairList &b, const int &c) __asm__("FUN_0870c1c0");
    void postDirectoryFilter(const int &a, const CHBFilter &b, const int &c, const int &d, const int &e, const CStringList &f, const int &g) __asm__("FUN_0870d224");
    void postDirectoryQuery(const CHBString &a, const int &b, const int &c, const int &d, const CHBString &e, const int &f, const int &g, const int &h, const int &i, const int &j) __asm__("FUN_0870bd88");

private:
    int findClient(unsigned id) __asm__("FUN_0806ee48");
    void send(int client, void *msg) __asm__("FUN_0806f404");

    char m_0[16];
    CHBStubClientList m_16;
};

void CHBPostStub::postListFlags(const CHBPairList &a, const char &b, const char &c)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBNamePairMsg *msg = new CHBNamePairMsg(address, 512, 0x80000002);
        CHBNamePairMsg::Body &body = msg->m_56;
        body.m_68 = a;
        body.m_84 = b;
        body.m_85 = c;
        send(client, msg);
    }
}

void CHBPostStub::postSessionName(const int &a, const char &b, const CHBString &c)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBSessionMsg *msg = new CHBSessionMsg(address, 512, 0x80000001);
        CHBSessionMsg::Body &body = msg->m_56;
        body.m_84 = a;
        body.m_88 = b;
        body.m_92 = c;
        send(client, msg);
    }
}

void CHBPostStub::postSessionPair(const int &a, const int &b, const char &c, const CHBString &d)
{
    int client = findClient(0x80000000);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBSessionMsg *msg = new CHBSessionMsg(address, 512, 0x80000000);
        CHBSessionMsg::Body &body = msg->m_56;
        body.m_68 = a;
        body.m_72 = b;
        body.m_76 = c;
        body.m_80 = d;
        send(client, msg);
    }
}

void CHBPostStub::postSessionDetails(const int &a, const CHBString &b, const char &c, const int &d, const int &e, const CHBString &f)
{
    int client = findClient(0x80000002);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBSessionMsg *msg = new CHBSessionMsg(address, 512, 0x80000002);
        CHBSessionMsg::Body &body = msg->m_56;
        body.m_96 = a;
        body.m_100 = b;
        body.m_104 = c;
        body.m_108 = d;
        body.m_112 = e;
        body.m_116 = f;
        send(client, msg);
    }
}

void CHBPostStub::postListRanges(const int &a, const CHBRange &b, const CHBRange &c, const CHBRange &d)
{
    int client = findClient(0x80000012);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBListPairMsg *msg = new CHBListPairMsg(address, 512, 0x80000012);
        CHBListPairMsg::Body &body = msg->m_56;
        body.m_312 = a;
        body.m_316 = b;
        body.m_324 = c;
        body.m_332 = d;
        send(client, msg);
    }
}

void CHBPostStub::postAccount(const CHBString &a, const int &b, const int &c, const CHBString &d)
{
    int client = findClient(0x80000001);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBAccountMsg *msg = new CHBAccountMsg(address, 512, 0x80000001);
        CHBAccountMsg::Body &body = msg->m_56;
        body.m_176 = a;
        body.m_180 = b;
        body.m_184 = c;
        body.m_188 = d;
        send(client, msg);
    }
}

void CHBPostStub::postContact(const int &a, const CHBString &b, const CHBString &c, const CHBString &d, const char &e, const int &f)
{
    int client = findClient(0x80000004);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBContactMsg *msg = new CHBContactMsg(address, 512, 0x80000004);
        CHBContactMsg::Body &body = msg->m_56;
        body.m_132 = a;
        body.m_136 = b;
        body.m_140 = c;
        body.m_144 = d;
        body.m_148 = e;
        body.m_152 = f;
        send(client, msg);
    }
}

void CHBPostStub::postDirectoryLists(const CHBPairList &a, const CHBPairList &b, const int &c)
{
    int client = findClient(0x8000000a);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBDirectoryMsg *msg = new CHBDirectoryMsg(address, 512, 0x8000000a);
        CHBDirectoryMsg::Body &body = msg->m_56;
        body.m_2176 = a;
        body.m_2192 = b;
        body.m_2208 = c;
        send(client, msg);
    }
}

void CHBPostStub::postDirectoryFilter(const int &a, const CHBFilter &b, const int &c, const int &d, const int &e, const CStringList &f, const int &g)
{
    int client = findClient(0x80000006);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBDirectoryMsg *msg = new CHBDirectoryMsg(address, 512, 0x80000006);
        CHBDirectoryMsg::Body &body = msg->m_56;
        body.m_1844 = a;
        body.m_1848 = b;
        body.m_1952 = c;
        body.m_1956 = d;
        body.m_1960 = e;
        body.m_1964 = f;
        body.m_1804 = g;
        send(client, msg);
    }
}

void CHBPostStub::postDirectoryQuery(const CHBString &a, const int &b, const int &c, const int &d, const CHBString &e, const int &f, const int &g, const int &h, const int &i, const int &j)
{
    int client = findClient(0x80000005);
    if (client >= 0) {
        const int &address = m_16.at(client).m_8;
        CHBDirectoryMsg *msg = new CHBDirectoryMsg(address, 512, 0x80000005);
        CHBDirectoryMsg::Body &body = msg->m_56;
        body.m_1808 = a;
        body.m_1812 = b;
        body.m_1816 = c;
        body.m_1820 = d;
        body.m_1824 = e;
        body.m_1828 = f;
        body.m_1832 = g;
        body.m_1836 = h;
        body.m_1840 = i;
        body.m_1804 = j;
        send(client, msg);
    }
}
