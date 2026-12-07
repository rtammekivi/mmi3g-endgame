/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X0881fbf0C2Ev=0x0881fbf0 _ZTV9X0881fbf0=0x096577e8 */
#include "CHBTrace.h"
#include "CHBString.h"

extern const CHBTraceInfo trace0881fbf0 __asm__("d_09cfc8ac");
extern const char lit0881fbf0[] __asm__("s_096577f8");
void initList0881fbf0(void *list, int capacity) __asm__("FUN_0881fb30");

class X0881fbf0 {
public:
    X0881fbf0();
    virtual ~X0881fbf0();

    int m_4;
    int m_8;
    CHBString m_12;
    int m_16;
    int m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    int m_48;
    char m_52[12];
};

X0881fbf0::X0881fbf0() : m_4(0), m_8(0), m_16(0), m_20(1), m_44(lit0881fbf0), m_48(0)
{
    initList0881fbf0(m_52, 12);
    CHBTrace trace(&trace0881fbf0);
}
