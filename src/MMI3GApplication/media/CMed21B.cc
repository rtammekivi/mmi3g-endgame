/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#pragma interface
#include "CHBString.h"

extern const char m0878434c[] __asm__("s_095f0584");

struct Pool0878434c {
    int split(int key, CHBString &a, CHBString &b) __asm__("FUN_0878a794");
};

struct Store0878434c {
    void get(CHBString &out) __asm__("FUN_087882e4");
};

struct Env0878434c {
    char m_pad[0x88];
    Store0878434c m_88;
};

struct Cls0878434c {
    void f(int key, const CHBString &path, CHBString &out) __asm__("FUN_0878434c");
    char m_pad[8];
    Env0878434c *m_8;
    char m_pad0c[56 - 12];
    Pool0878434c m_38;
};

void Cls0878434c::f(int key, const CHBString &path, CHBString &out)
{
    CHBString a, b;
    m_38.split(key, a, b);
    if (path.isEmpty()) {
        CHBString t;
        m_8->m_88.get(t);
        out = t + CHBString(m0878434c) + a;
    } else
        out = path + CHBString(m0878434c) + a;
}
