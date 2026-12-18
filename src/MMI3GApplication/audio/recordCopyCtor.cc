/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN9R09085edcC2ERKS_=0x09085edc _ZN7CHBListI9CHBStringEaSERKS1_=0x080b1208 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZN9X0906abd4C1ERKS_=0x0831b288 _ZN9Y0906abd4C1ERKS_=0x080bbb08 _ZTV9R0906abd4=0x09985d10 _ZN9R0906abd4C2ERKS_=0x0906abd4 _ZTV9R0860ced0=0x095af270 _ZN9R0860ced0C2ERKS_=0x0860ced0 _ZN9CHBStringD1Ev=0x08077774 _ZN9W08609bb0C1Ev=0x08609ac0 */
#include "../hb/CHBString.h"

template <class T> class CHBList {
public:
    CHBList();
    CHBList(const CHBList &o);
    CHBList &operator=(const CHBList &o);
    char m[16];
};

class R09085edc {
public:
    R09085edc(const R09085edc &o);
    CHBString m_0;
    CHBString m_4;
    int m_8;
    CHBList<CHBString> m_12;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBList<CHBString> m_40;
    CHBString m_56;
    CHBList<CHBString> m_60;
    short m_76;
    short m_78;
    short m_80;
    int m_84;
    CHBString m_88;
    int m_92;
    char m_96;
};

R09085edc::R09085edc(const R09085edc &o)
{
    *this = o;
}

struct X0906abd4 {
    X0906abd4(const X0906abd4 &o);
    char m[16];
};
struct Y0906abd4 {
    Y0906abd4(const Y0906abd4 &o);
    char m[16];
};

class R0906abd4 {
public:
    R0906abd4(const R0906abd4 &o);
    virtual ~R0906abd4();
    int m_4;
    int m_8;
    CHBString m_12;
    CHBString m_16;
    CHBList<CHBString> m_20;
    X0906abd4 m_36;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    CHBString m_84;
    CHBString m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    CHBString m_112;
    int m_116;
    CHBString m_120;
    int m_124;
    int m_128;
    CHBString m_132;
    int m_136;
    int m_140;
    int m_144;
    CHBString m_148;
    char m_152;
    CHBString m_156;
    Y0906abd4 m_160;
    CHBString m_176;
    int m_180;
};

R0906abd4::R0906abd4(const R0906abd4 &o)
    : m_4(o.m_4), m_8(o.m_8), m_12(o.m_12), m_16(o.m_16), m_20(o.m_20), m_36(o.m_36), m_52(o.m_52),
      m_56(o.m_56), m_60(o.m_60), m_64(o.m_64), m_68(o.m_68), m_72(o.m_72), m_76(o.m_76), m_80(o.m_80),
      m_84(o.m_84), m_88(o.m_88), m_92(o.m_92), m_96(o.m_96), m_100(o.m_100), m_104(o.m_104),
      m_108(o.m_108), m_112(o.m_112), m_116(o.m_116), m_120(o.m_120), m_124(o.m_124), m_128(o.m_128),
      m_132(o.m_132), m_136(o.m_136), m_140(o.m_140), m_144(o.m_144), m_148(o.m_148), m_152(o.m_152),
      m_156(o.m_156), m_160(o.m_160), m_176(o.m_176), m_180(o.m_180)
{
}

class R0860ced0 {
public:
    R0860ced0(const R0860ced0 &o);
    virtual ~R0860ced0();
    int m_4;
    int m_8;
    CHBString m_12;
    CHBString m_16;
    int m_20;
    int m_24;
    CHBList<CHBString> m_28;
};

R0860ced0::R0860ced0(const R0860ced0 &o)
    : m_4(o.m_4), m_8(o.m_8), m_12(o.m_12), m_16(o.m_16), m_20(o.m_20), m_24(o.m_24), m_28(o.m_28)
{
}

CHBString left08609bb0(const CHBString *s, int n) __asm__("FUN_080793a8");

class W08609bb0 : public CHBString {
public:
    W08609bb0();
    int len() const __asm__("FUN_08609b70");
    W08609bb0 sub(int from, int to) const __asm__("FUN_08609bb0");
};

W08609bb0 W08609bb0::sub(int from, int to) const
{
    W08609bb0 r;
    (CHBString &)r = left08609bb0(&mid(len() - from), to - from);
    return r;
}
