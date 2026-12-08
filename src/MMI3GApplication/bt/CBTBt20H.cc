/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

struct Map0881ffd4 {
    int find(const CHBString &key) const __asm__("FUN_0881ff90");
    int *at(int i) __asm__("FUN_0881fca4");
};

class CBrowserH {
public:
    int f0881ffd4(const CHBString &key) __asm__("FUN_0881ffd4");

private:
    char m_0[52];
    Map0881ffd4 m_34;
};

extern const CHBTraceInfo trace0881ffd4 __asm__("d_09cfc888");
extern const char msgA0881ffd4[] __asm__("s_09657804");
extern const char msgB0881ffd4[] __asm__("s_09657824");

int CBrowserH::f0881ffd4(const CHBString &key)
{
    CHBTrace trace(&trace0881ffd4);
    if (trace.isEnabled(64))
        trace.debug(msgA0881ffd4, key.c_str());
    int i = m_34.find(key);
    if (i >= 0)
        return *m_34.at(i);
    trace.warning(msgB0881ffd4, key.c_str());
    return 0;
}
