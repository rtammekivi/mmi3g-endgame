/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN7CHBListI11CGMapJVSignE6insertEiiPKS0_=0x080c2700 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN13CGMapJVSymbolC1Ev=0x0833fb94 _ZN13CGMapJVSymbolD1Ev=0x0833fb48 _ZN20CGManeuverAppearanceC1Ev=0x08340e70 _ZN20CGManeuverAppearanceD1Ev=0x08052a70 _Z10hbListCopyI11CGMapJVSignEvPT_PKS1_i=0x080c24c0 _ZN7CHBListI11CGMapJVSignE7reserveEi=0x080c256c _ZN7CHBListI11CGMapJVSignE6resizeEiRKS0_=0x080c2658 _ZN7CHBListI11CGMapJVSignED1Ev=0x080c0930 */
#include "CHBList.h"

class CGMapJVSymbol {
public:
    CGMapJVSymbol();
    ~CGMapJVSymbol();
    CGMapJVSymbol &operator=(const CGMapJVSymbol &other) __asm__("FUN_08340234");

private:
    int m_0[6];
};

class CGManeuverAppearance {
public:
    CGManeuverAppearance();
    ~CGManeuverAppearance();
    CGManeuverAppearance &operator=(const CGManeuverAppearance &other) __asm__("FUN_08341458");

private:
    int m_0[6];
};

struct CGMapJVSign {
    CGMapJVSign() : m_combination(0), m_maneuver(0) {}
    CGMapJVSign &operator=(const CGMapJVSign &other)
    {
        if (&other != this) {
            m_symbol = other.m_symbol;
            m_appearance = other.m_appearance;
            m_combination = other.m_combination;
            m_maneuver = other.m_maneuver;
        }
        return *this;
    }

    CGMapJVSymbol m_symbol;
    CGManeuverAppearance m_appearance;
    int m_combination;
    unsigned short m_maneuver;
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_listFile[] __asm__("s_093e150c");

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, s_listFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CGMapJVSign>(CGMapJVSign *dst, const CGMapJVSign *src, int n);
template void CHBList<CGMapJVSign>::reserve(int n);
template void CHBList<CGMapJVSign>::resize(int n, const CGMapJVSign &fill);
template CHBList<CGMapJVSign>::~CHBList();
template void CHBList<CGMapJVSign>::insert(int index, int n, const CGMapJVSign *values);
