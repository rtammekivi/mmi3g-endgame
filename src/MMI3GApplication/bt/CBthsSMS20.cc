/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN6TmpObjC1Ei=0x088303d0 _ZN6TmpObjD1Ev=0x08830364 */
#include "CHBTrace.h"
#include "CEnumName.h"

extern const CHBTraceInfo trace08830708 __asm__("d_09cfcfb0");
extern const char msg08830708[] __asm__("s_0965fb30");
extern const CEnumName table08830708[] __asm__("s_0965fdc4");
const char *hmiValueName(const CEnumName *table, int value) __asm__("FUN_08825140");

struct TmpObj {
    TmpObj(int a);
    ~TmpObj();
    char m_d[84];
};

class CBthsSMS20 {
public:
    void f08830708(int a) __asm__("FUN_08830708");
    void use(const TmpObj &o) __asm__("FUN_0883046c");

private:
    char m_0[64];
    char m_40[52];
    int m_74;
};

void CBthsSMS20::f08830708(int a)
{
    CHBTrace trace(&trace08830708);
    trace.info(msg08830708, hmiValueName(table08830708, m_74));
    if (m_74 == 0) {
        TmpObj o(a);
        use(o);
    }
}
