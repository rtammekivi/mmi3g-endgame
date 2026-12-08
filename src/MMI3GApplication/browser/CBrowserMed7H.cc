/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7HBBase7C2Ev=0x08f64fa0 _ZN10HBDerived7C1ERK9CHBStringiiii=0x083ab528 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN8HBQueue7C1Ei=0x0839ef20 _ZTV10HBDerived7=0x094ec0e0 */
#pragma interface
#include "CHBString.h"

struct HBBase7 {
    HBBase7();
    virtual ~HBBase7();
    int m_4[3];
};

struct HBQueue7 {
    HBQueue7(int n);
    int m_[2];
};

struct HBHandle7 {
    int m_;
};

HBHandle7 *open083ab528(const char *name) __asm__("FUN_08f63f90");

struct HBDerived7 : public HBBase7 {
    HBDerived7(const CHBString &name, int c, int d, int e, int f);
    CHBString m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    HBHandle7 *m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    CHBString m_56;
    int m_60;
    int m_64;
    CHBString m_68;
    int m_72;
    int m_76;
    HBQueue7 m_80;
};

HBDerived7::HBDerived7(const CHBString &name, int c, int d, int e, int f)
    : m_16(name), m_20(0), m_24(e), m_28(d), m_32(c), m_36(0), m_40(0), m_44(0), m_48(0), m_52(0), m_60(0), m_64(0), m_72(0), m_76(0), m_80(f)
{
    m_36 = open083ab528(name.c_str());
}
