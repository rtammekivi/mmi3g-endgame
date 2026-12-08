/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9T0881f644C1Ev=0x0881f644 _Znaj=0x0807e760 _ZTV9T0881f644=0x096577d8 _ZN11Out0881f760C1Ev=0x09075774 */
#include "CHBTrace.h"
#include "CHBString.h"
#pragma interface

extern const CHBTraceInfo traceInfo9cfc864 __asm__("d_09cfc864");
extern const CHBTraceInfo traceInfo9cfc87c __asm__("d_09cfc87c");
extern const char text96577f8[] __asm__("s_096577f8");
const char **getName() __asm__("FUN_0804d424");
char *strcpy(char *d, const char *s) __asm__("FUN_08048cd0");

class T0881f644 {
public:
    T0881f644();
    virtual ~T0881f644();

private:
    CHBString m_4;
    CHBString m_8;
    CHBString m_c;
};

T0881f644::T0881f644() : m_4(text96577f8), m_8(text96577f8), m_c(text96577f8)
{
    CHBTrace trace(&traceInfo9cfc87c);
}

struct Out0881f760 {
    int m_x;
    int m_y;
    CHBString m_s;
    int m_z;
    int m_w;
    Out0881f760();
};

class CItem0881f760 {
public:
    Out0881f760 get() __asm__("FUN_0881f760");

private:
    int m_0;
    int m_x;
    int m_y;
    CHBString m_s;
    int m_z;
    int m_w;
};

Out0881f760 CItem0881f760::get()
{
    Out0881f760 o;
    o.m_x = m_x;
    o.m_y = m_y;
    o.m_s = m_s;
    o.m_z = m_z;
    o.m_w = m_w;
    return o;
}
