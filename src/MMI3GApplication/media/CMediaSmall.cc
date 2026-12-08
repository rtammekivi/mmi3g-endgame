/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

extern const char *const nameTable[] __asm__("d_09a38130");
extern const char unknownName[] __asm__("s_095924b4");

CHBString &nameOf(unsigned code, CHBString &out) __asm__("FUN_085dcad0");

CHBString &nameOf(unsigned code, CHBString &out)
{
    if (code <= 0x93)
        return out = nameTable[code];
    return out = unknownName;
}

struct S087d18f8 {
    void clear() __asm__("FUN_087d18f8");
    long long m_v;
};

void S087d18f8::clear() { m_v = -1; }

struct T087cbc {
    int c() __asm__("FUN_087ccedc");
    int d() __asm__("FUN_087ccfe4");
    int e() __asm__("FUN_087ccffa");
    char m_0[16];
    int m_16;
    char m_20[8];
    int m_28;
};

int T087cbc::c() { return m_16 != 0; }
int T087cbc::d() { return m_16 != 0; }
int T087cbc::e() { return m_16 != 0; }
