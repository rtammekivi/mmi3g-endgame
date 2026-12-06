/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const char sourceFile[] __asm__("s_096524d0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
class CBrowserPresCtrl;
class CBrowserProxy { public: int req88117ac(CBrowserPresCtrl *c, int a, int b, int d, int s0, int s1, int s2, int s3, int s4, int s5, int s6, int s7, int s8) __asm__("FUN_08f6a410"); int req881184c(CBrowserPresCtrl *c, int a, int b, int d, int s0, int s1) __asm__("FUN_08f6a528"); };

class CBrowserPresCtrl {
public:
    int f088117ac(int a, int b, int c, int s0, int s1, int s2, int s3, int s4, int s5, int s6, int s7, int s8) __asm__("FUN_088117ac");
    int f0881184c(int a, int b, int c, int s0, int s1) __asm__("FUN_0881184c");

private:
    char m_pad0[20];
    CBrowserProxy* m_proxy;
};

int CBrowserPresCtrl::f088117ac(int a, int b, int c, int s0, int s1, int s2, int s3, int s4, int s5, int s6, int s7, int s8)
{
    if (m_proxy)
        return m_proxy->req88117ac(this, a, b, c, s0, s1, s2, s3, s4, s5, s6, s7, s8);
    hbAssertFailed(1157, sourceFile);
    return 0;
}

int CBrowserPresCtrl::f0881184c(int a, int b, int c, int s0, int s1)
{
    if (m_proxy)
        return m_proxy->req881184c(this, a, b, c, s0, s1);
    hbAssertFailed(1244, sourceFile);
    return 0;
}
