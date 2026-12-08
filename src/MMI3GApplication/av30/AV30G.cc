/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN1WC1EPKc=0x08609af8 _ZN1WD1Ev=0x08609ae0 */
#include "CHBString.h"

struct W {
    W(const char *s);
    ~W();
    W &add(int v) __asm__("FUN_086e3d10");
    W &operator+=(const CHBString &s) __asm__("FUN_08609df0");
    const char *c_str() __asm__("FUN_08609c86");
    CHBString m_s;
    char m_[8];
};

extern const char s0[] __asm__("s_095a5abc");
extern const char s1[] __asm__("s_095a5acc");
extern const char s2[] __asm__("s_095a5adc");
extern const char s3[] __asm__("s_095a5ae4");
extern const char s4[] __asm__("s_095a5af0");
extern const char s5[] __asm__("s_095a5afc");
extern const char s6[] __asm__("s_095a5b0c");
extern const char s7[] __asm__("s_095a5b14");
extern const char s8[] __asm__("s_095a5b20");
extern const char sa[] __asm__("s_095a5b28");
extern const char sb[] __asm__("s_095a5b3c");

CHBString f0860b300(char *self, int v) __asm__("FUN_0860b300");
CHBString f0860b300(char *self, int v)
{
    if (v == 0)
        return CHBString(s0);
    if (v == 1)
        return CHBString(s1);
    if (v == 2)
        return CHBString(s2);
    if (v == 3)
        return CHBString(s3);
    if (v == 4)
        return CHBString(s4);
    if (v == 5)
        return CHBString(s5);
    if (v == 6)
        return CHBString(s6);
    if (v == 7)
        return CHBString(s7);
    if (v == 8)
        return CHBString(s8);
    W a(sa);
    a.add(v) += W(sb).m_s;
    return CHBString(a.c_str());
}
