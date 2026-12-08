/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

struct HmiR33E {
    int bthsId() const __asm__("FUN_08825314");
};

struct FlagList33E {
    int m_count;
    int m_pad[3];
    int &operator[](int i) __asm__("FUN_08839d1c");
};

extern const CHBTraceInfo trace8839d50 __asm__("d_09cfd46c");
extern const char msg8839d50[] __asm__("s_096640ec");

class CBthsR33E {
public:
    int f08839d50(FlagList33E *l, int *flag) __asm__("FUN_08839d50");

private:
    char m_0[0x300];
    HmiR33E *m_hmi;
};

int CBthsR33E::f08839d50(FlagList33E *l, int *flag)
{
    CHBTrace trace(&trace8839d50);
    if (trace.isEnabled(64))
        trace.debug(msg8839d50, m_hmi->bthsId());
    int mask = 0;
    *flag = 0;
    for (int i = 0; i < l->m_count; i++) {
        if ((*l)[i] == 1)
            mask |= 2;
        else if ((*l)[i] == 2)
            mask |= 4;
        else if ((*l)[i] == 4)
            mask |= 0x40;
        else if ((*l)[i] == 8)
            mask |= 0x800;
        else if ((*l)[i] == 16)
            mask |= 8;
        else if ((*l)[i] == 32)
            mask |= 0x10;
        else if ((*l)[i] == 64)
            mask |= 0x20;
        else if ((*l)[i] == 0x80)
            mask |= 0x80;
        else if ((*l)[i] == 0x100)
            mask |= 0x100;
        else if ((*l)[i] == 0x200)
            mask |= 0x200;
        else if ((*l)[i] == 0x400)
            mask |= 0x400;
        else if ((*l)[i] == 0x800)
            mask |= 0x1000;
        else if ((*l)[i] == 0x1000)
            *flag = 1;
    }
    return mask;
}
