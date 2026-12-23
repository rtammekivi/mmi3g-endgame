/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z16hbListLowerBoundI16CGTmcCountryItem16CGCompareTmcKeysIS0_EEiPKT_iRS4_T0_=0x0934cf8c _Z16hbListLowerBoundI13CGTmcTileItem16CGCompareTmcKeysIS0_EEiPKT_iRS4_T0_=0x0934d0ec _Z16hbListLowerBoundI12CGTmcMsgItem16CGCompareTmcKeysIS0_EEiPKT_iRS4_T0_=0x0934d214 _Z16hbListLowerBoundI12CGTmcUseItem16CGCompareTmcKeysIS0_EEiPKT_iRS4_T0_=0x0934d2c4 */
#include "CHBSortedList.h"

struct CGTmcCountryItem {
    unsigned char m_key;
    int m_values[9];
};

struct CGTmcTileItem {
    unsigned m_key;
    int m_value;
};

struct CGTmcMsgItem {
    unsigned m_key;
    int m_values[7];
};

struct CGTmcUseItem {
    unsigned m_key;
    int m_value;
};

template <class T> struct CGCompareTmcKeys {
    CGCompareTmcKeys() {}
    CGCompareTmcKeys(const CGCompareTmcKeys &) {}
    int operator()(const T &a, const T &b) const { return a.m_key > b.m_key ? -1 : b.m_key > a.m_key ? 1 : 0; }
};

template int hbListLowerBound(const CGTmcCountryItem *values, int count, const CGTmcCountryItem &value,
                              CGCompareTmcKeys<CGTmcCountryItem> compare);
template int hbListLowerBound(const CGTmcTileItem *values, int count, const CGTmcTileItem &value,
                              CGCompareTmcKeys<CGTmcTileItem> compare);
template int hbListLowerBound(const CGTmcMsgItem *values, int count, const CGTmcMsgItem &value,
                              CGCompareTmcKeys<CGTmcMsgItem> compare);
template int hbListLowerBound(const CGTmcUseItem *values, int count, const CGTmcUseItem &value,
                              CGCompareTmcKeys<CGTmcUseItem> compare);
