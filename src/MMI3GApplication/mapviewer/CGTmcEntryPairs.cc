/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CGTmcStringC1ERKS_=0x08121ba0 _ZN12CGTmcDisplayC1ERKS_=0x0934e8a0 _ZN14CGTmcPlacePairI11CGTmcStringEC1ERK10CGTmcPlaceRKS0_=0x09349f58 _ZN14CGTmcPlacePairI12CGTmcDisplayEC1ERK10CGTmcPlaceRKS0_=0x0934e8b4 __movstrSI12_i4=0x0804d180 */
struct CGTmcPlace {
    int m_values[3];
};

struct CGTmcString {
    CGTmcString(const CGTmcString &other);

    int m_values[4];
};

struct CGTmcDisplay {
    CGTmcDisplay(const CGTmcDisplay &other);

    int m_values[4];
};

template <class T> struct CGTmcPlacePair {
    CGTmcPlacePair(const CGTmcPlace &place, const T &value) : m_place(place), m_value(value) {}

    CGTmcPlace m_place;
    T m_value;
};

template CGTmcPlacePair<CGTmcString>::CGTmcPlacePair(const CGTmcPlace &place, const CGTmcString &value);
template CGTmcPlacePair<CGTmcDisplay>::CGTmcPlacePair(const CGTmcPlace &place, const CGTmcDisplay &value);
