/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-optimize-sibling-calls -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBString.h"

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxyTrack(CHBProxy *self, unsigned flags, int id, int token) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

static inline void put(short &dst, const short &value) { dst = value; }

static inline void put(bool &dst, const bool &value) { dst = value; }

struct ObjectKey {
    int m_0;
    int m_4;
};

struct Arg085be3e0 {
    Arg085be3e0 &operator=(const Arg085be3e0 &o) __asm__("FUN_085be3e0");
    int m_0;
};

struct Arg08444368 {
    Arg08444368 &operator=(const Arg08444368 &o) __asm__("FUN_08444368");
    int m_0;
};

struct Arg0832d5f8 {
    Arg0832d5f8 &operator=(const Arg0832d5f8 &o) __asm__("FUN_0832d5f8");
    int m_0;
};

struct Arg080b1208 {
    Arg080b1208 &operator=(const Arg080b1208 &o) __asm__("FUN_080b1208");
    int m_0;
};

struct DirectoryBody {
    char m_0[968];
    bool m_968;
    char m_969[3];
    Arg085be3e0 m_972;
    char m_976[332];
    bool m_1308;
};

struct DirectoryMsg {
    char m_0[52];
    int m_52;
    DirectoryBody m_56;
};

DirectoryMsg *newDirectoryMsg(CHBProxy *self, int kind) __asm__("FUN_08711134");

void postFlaggedList(CHBProxy *self, const bool a, const Arg085be3e0 &b, const bool c) __asm__("FUN_08711fd0");

void postFlaggedList(CHBProxy *self, const bool a, const Arg085be3e0 &b, const bool c)
{
    DirectoryMsg *msg = newDirectoryMsg(self, 61);
    DirectoryBody *body = &msg->m_56;
    put(body->m_968, a);
    body->m_972 = b;
    put(body->m_1308, c);
    proxySend(self, (char *)msg);
}

struct SpeechBody {
    short m_0;
    char m_2[2];
    int m_4;
    CHBString m_8;
};

struct SpeechMsg {
    char m_0[52];
    int m_52;
    SpeechBody m_56;
};

SpeechMsg *newSpeechMsg(CHBProxy *self, int kind) __asm__("FUN_087059fc");

void postSpeechText(CHBProxy *self, const short a, const int b, const CHBString &c) __asm__("FUN_08705a4c");

void postSpeechText(CHBProxy *self, const short a, const int b, const CHBString &c)
{
    SpeechMsg *msg = newSpeechMsg(self, 0);
    SpeechBody *body = &msg->m_56;
    put(body->m_0, a);
    body->m_4 = b;
    body->m_8 = c;
    proxySend(self, (char *)msg);
}

struct PositionBody {
    int m_0;
    int m_4;
    int m_8;
};

struct PositionMsg {
    char m_0[52];
    int m_52;
    PositionBody m_56;
};

PositionMsg *newPositionMsg(CHBProxy *self, int kind) __asm__("FUN_08708218");

void postPosition(CHBProxy *self, const int &a, const int &b, const int c) __asm__("FUN_08708268");

void postPosition(CHBProxy *self, const int &a, const int &b, const int c)
{
    PositionMsg *msg = newPositionMsg(self, 0);
    PositionBody *body = &msg->m_56;
    body->m_0 = a;
    body->m_4 = b;
    body->m_8 = c;
    proxySend(self, (char *)msg);
}

struct BrowseBody {
    int m_0;
    ObjectKey m_4;
    int m_12;
    Arg08444368 m_16;
    char m_20[12];
    CHBString m_32;
    Arg0832d5f8 m_36;
    char m_40[12];
    int m_52;
    Arg0832d5f8 m_56;
    char m_60[12];
    Arg080b1208 m_72;
};

struct BrowseMsg {
    char m_0[52];
    int m_52;
    BrowseBody m_56;
};

BrowseMsg *newBrowseMsg(CHBProxy *self, int kind) __asm__("FUN_08719630");

void postBrowseStart(CHBProxy *self, const int a, const ObjectKey b, const int c) __asm__("FUN_08719684");

void postBrowseStart(CHBProxy *self, const int a, const ObjectKey b, const int c)
{
    BrowseMsg *msg = newBrowseMsg(self, 0);
    BrowseBody *body = &msg->m_56;
    body->m_0 = a;
    body->m_4.m_0 = b.m_0;
    body->m_4.m_4 = b.m_4;
    body->m_12 = c;
    proxySend(self, (char *)msg);
}

void postBrowseIndex9(CHBProxy *self, const int a, const ObjectKey b, const int c) __asm__("FUN_0871984c");

void postBrowseIndex9(CHBProxy *self, const int a, const ObjectKey b, const int c)
{
    BrowseMsg *msg = newBrowseMsg(self, 9);
    BrowseBody *body = &msg->m_56;
    body->m_0 = a;
    body->m_4.m_0 = b.m_0;
    body->m_4.m_4 = b.m_4;
    body->m_52 = c;
    proxySend(self, (char *)msg);
}

void postBrowseIndex11(CHBProxy *self, const int a, const ObjectKey b, const int c) __asm__("FUN_08719898");

void postBrowseIndex11(CHBProxy *self, const int a, const ObjectKey b, const int c)
{
    BrowseMsg *msg = newBrowseMsg(self, 11);
    BrowseBody *body = &msg->m_56;
    body->m_0 = a;
    body->m_4.m_0 = b.m_0;
    body->m_4.m_4 = b.m_4;
    body->m_52 = c;
    proxySend(self, (char *)msg);
}

void postBrowseText(CHBProxy *self, const int a, const ObjectKey b, const CHBString &c) __asm__("FUN_08719760");

void postBrowseText(CHBProxy *self, const int a, const ObjectKey b, const CHBString &c)
{
    BrowseMsg *msg = newBrowseMsg(self, 4);
    BrowseBody *body = &msg->m_56;
    body->m_0 = a;
    body->m_4.m_0 = b.m_0;
    body->m_4.m_4 = b.m_4;
    body->m_32 = c;
    proxySend(self, (char *)msg);
}

void postBrowseData(CHBProxy *self, const int a, const ObjectKey b, const Arg08444368 &c) __asm__("FUN_08719c9c");

void postBrowseData(CHBProxy *self, const int a, const ObjectKey b, const Arg08444368 &c)
{
    BrowseMsg *msg = newBrowseMsg(self, 2);
    BrowseBody *body = &msg->m_56;
    body->m_0 = a;
    body->m_4.m_0 = b.m_0;
    body->m_4.m_4 = b.m_4;
    body->m_16 = c;
    proxySend(self, (char *)msg);
}

void postBrowseIndexedPath(CHBProxy *self, const int a, const ObjectKey b, const int c, const Arg0832d5f8 &d) __asm__("FUN_08719cf8");

void postBrowseIndexedPath(CHBProxy *self, const int a, const ObjectKey b, const int c, const Arg0832d5f8 &d)
{
    BrowseMsg *msg = newBrowseMsg(self, 8);
    BrowseBody *body = &msg->m_56;
    body->m_0 = a;
    body->m_4.m_0 = b.m_0;
    body->m_4.m_4 = b.m_4;
    body->m_52 = c;
    body->m_56 = d;
    proxySend(self, (char *)msg);
}

void postBrowsePath(CHBProxy *self, const int a, const ObjectKey b, const Arg0832d5f8 &c) __asm__("FUN_08719d58");

void postBrowsePath(CHBProxy *self, const int a, const ObjectKey b, const Arg0832d5f8 &c)
{
    BrowseMsg *msg = newBrowseMsg(self, 6);
    BrowseBody *body = &msg->m_56;
    body->m_0 = a;
    body->m_4.m_0 = b.m_0;
    body->m_4.m_4 = b.m_4;
    body->m_36 = c;
    proxySend(self, (char *)msg);
}

void postBrowseIndexedList(CHBProxy *self, const int a, const int b, const int c, const int d, const Arg080b1208 &e) __asm__("FUN_0871a164");

void postBrowseIndexedList(CHBProxy *self, const int a, const int b, const int c, const int d, const Arg080b1208 &e)
{
    BrowseMsg *msg = newBrowseMsg(self, 10);
    BrowseBody *body = &msg->m_56;
    body->m_4.m_0 = b;
    body->m_4.m_4 = c;
    body->m_0 = a;
    body->m_52 = d;
    body->m_72 = e;
    proxySend(self, (char *)msg);
}
