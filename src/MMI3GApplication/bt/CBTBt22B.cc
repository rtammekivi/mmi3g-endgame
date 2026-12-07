/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9T0881f21cC2Ev=0x0881f21c strcpy=0x08048cd0 _Znaj=0x0807e760 _ZTV9T0881f21c=0x0965758c */
#include "CHBTrace.h"
#include "CHBString.h"
#pragma interface

extern const CHBTraceInfo trace22B_4a0 __asm__("d_09cfc4a0");
extern const CHBTraceInfo trace22B_864 __asm__("d_09cfc864");
void call1e4e0(void *o, int a, int b) __asm__("FUN_0881e4e0");
void call94afc(void *o, int a, int b) __asm__("FUN_08094afc");
const char **getName22B() __asm__("FUN_0804d424");
char *strcpy(char *d, const char *s) __asm__("FUN_08048cd0");

class CBrowser22B {
public:
    void f08814754() __asm__("FUN_08814754");

private:
    char m_pad0[456];
    char m_1c8[1];
    char m_pad1c9[479];
    int m_3a8;
    char m_pad3ac[316];
    char m_4e8[1];
    char m_pad4e9[15];
    int m_4f8;
};

void CBrowser22B::f08814754()
{
    CHBTrace trace(&trace22B_4a0);
    register int one __asm__("r6") = 1;
    if (m_3a8 == 0)
        call1e4e0(m_1c8, 8, one);
    else
        call94afc(m_4e8, m_4f8, one);
}

void ctor22B(void *s, const char *c) __asm__("FUN_08078040");

class T0881f21c {
public:
    T0881f21c();
    virtual ~T0881f21c();

private:
    char *m_4;
    char *m_8;
};

T0881f21c::T0881f21c()
{
    const char *n = *getName22B();
    ctor22B(&m_4, n);
    m_8 = 0;
    CHBTrace trace(&trace22B_864);
    m_8 = new char[*(int *)(m_4 + 8) + 1];
    strcpy(m_8, m_4 + 17);
}
