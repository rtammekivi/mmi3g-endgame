/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

int g08f69ce8(char *self) __asm__("FUN_0806ee48");
int h08f69ce8(char *p, int i) __asm__("FUN_08060c80");
char *i08f69ce8(char *self, int p) __asm__("FUN_08f690d8");
int j08f69ce8(char *dst, char *src) __asm__("FUN_08f66b9c");
int k08f69ce8(char *dst, char *src) __asm__("FUN_08f66bee");
void l08f69ce8(char *self, int idx, char *p) __asm__("FUN_0806ed8c");

void f08f69ce8(char *self, unsigned ev) __asm__("FUN_08f69ce8");

void f08f69ce8(char *self, unsigned ev)
{
    switch (ev) {
    case 0xc0000000: {
        *(int *)(self + 124) = 2;
        int idx = g08f69ce8(self);
        if (idx >= 0) {
            char *p = i08f69ce8(self, h08f69ce8(self + 16, idx));
            j08f69ce8(p + 56, self + 108);
            l08f69ce8(self, idx, p);
        }
        break;
    }
    case 0xc0000001: {
        *(int *)(self + 128) = 2;
        int idx = g08f69ce8(self);
        if (idx >= 0) {
            char *p = i08f69ce8(self, h08f69ce8(self + 16, idx));
            k08f69ce8(p + 64, self + 116);
            l08f69ce8(self, idx, p);
        }
        break;
    }
    }
}

struct X08f6691a {
    X08f6691a &operator=(const X08f6691a &o) __asm__("FUN_08f6691a");
    char m_b[16];
};

struct Payload08f669a4 {
    Payload08f669a4 &operator=(const Payload08f669a4 &o) __asm__("FUN_08f669a4");

    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    int m_52;
    CHBString m_56;
    CHBString m_60;
    X08f6691a m_64;
    X08f6691a m_80;
    X08f6691a m_96;
    X08f6691a m_112;
    int m_128;
};

Payload08f669a4 &Payload08f669a4::operator=(const Payload08f669a4 &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
        m_8 = o.m_8;
        m_12 = o.m_12;
        m_16 = o.m_16;
        m_20 = o.m_20;
        m_24 = o.m_24;
        m_28 = o.m_28;
        m_32 = o.m_32;
        m_36 = o.m_36;
        m_40 = o.m_40;
        m_44 = o.m_44;
        m_48 = o.m_48;
        m_52 = o.m_52;
        m_56 = o.m_56;
        m_60 = o.m_60;
        m_64 = o.m_64;
        m_80 = o.m_80;
        m_96 = o.m_96;
        m_112 = o.m_112;
        m_128 = o.m_128;
    }
    return *this;
}
