/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

#include "CHBString.h"

struct CHBProxy {
    char m_0[16];
    int m_16;
};

void proxyTrack(CHBProxy *self, unsigned flags, int id, int token) __asm__("FUN_08094130");
void proxySend(CHBProxy *self, char *msg) __asm__("FUN_08093164");

struct Arg0856acd0 {
    Arg0856acd0 &operator=(const Arg0856acd0 &o) __asm__("FUN_0856acd0");
    int m_0;
};

struct DirectoryBody {
    char m_0[140];
    Arg0856acd0 m_140;
    char m_144[660];
    CHBString m_804;
    char m_808[4];
    int m_812;
    int m_816;
    int m_820;
    CHBString m_824;
    char m_828[516];
    CHBString m_1344;
    char m_1348[4];
    int m_1352;
};

struct DirectoryMsg {
    char m_0[52];
    int m_52;
    DirectoryBody m_56;
};

DirectoryMsg *newDirectoryMsg(CHBProxy *self, int kind) __asm__("FUN_08711134");

void postNamedTriple(CHBProxy *self, const int &a, const int &b, const int &c, const CHBString &d, const CHBString &e) __asm__("FUN_08711b2c");

void postNamedTriple(CHBProxy *self, const int &a, const int &b, const int &c, const CHBString &d, const CHBString &e)
{
    DirectoryMsg *msg = newDirectoryMsg(self, 39);
    DirectoryBody *body = &msg->m_56;
    body->m_812 = a;
    body->m_816 = b;
    body->m_820 = c;
    body->m_824 = d;
    body->m_804 = e;
    proxySend(self, (char *)msg);
}

void postNamedItems(CHBProxy *self, const int &a, const Arg0856acd0 &b, const CHBString &c) __asm__("FUN_087133ec");

void postNamedItems(CHBProxy *self, const int &a, const Arg0856acd0 &b, const CHBString &c)
{
    DirectoryMsg *msg = newDirectoryMsg(self, 75);
    DirectoryBody *body = &msg->m_56;
    body->m_1352 = a;
    body->m_140 = b;
    body->m_1344 = c;
    proxySend(self, (char *)msg);
}
