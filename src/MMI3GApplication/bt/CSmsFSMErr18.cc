/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN4LstXC1Ev=0x0896a150 _ZN4LstXD1Ev=0x08887738 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace08987ea4 __asm__("d_09d069fc");
extern const char msgA08987ea4[] __asm__("s_096fc650");
extern const char msgB08987ea4[] __asm__("s_096fc67c");

struct LstX {
    LstX();
    ~LstX();
    char m_d[40];
};

typedef void (*SlotFn)(void *, const LstX &, const int &);

class CSmsD {
public:
    void f08987ea4(int a) __asm__("FUN_08987ea4");
};

void CSmsD::f08987ea4(int a)
{
    CHBTrace trace(&trace08987ea4);
    if (a == 0x205)
        trace.warning(msgA08987ea4);
    else
        trace.error(msgB08987ea4, a);
    char *vt = *(char **)this + 124;
    LstX list;
    int code = 3;
    (*(SlotFn *)(vt + 16))(this, list, code);
}
