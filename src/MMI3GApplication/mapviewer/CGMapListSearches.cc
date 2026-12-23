/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: strcmp=0x0804bcd4 _Z16hbListLowerBoundI11CHBMapEntryI9CHBStringiE17CHBCompareEntriesIS2_14CGCompareNamesEEiPKT_iRS7_T0_=0x08d0d6f0 _Z16hbListLowerBoundI11CHBMapEntryItiE17CHBCompareEntriesIS1_14CHBCompareKeysItEEEiPKT_iRS7_T0_=0x08d0e518 _Z16hbListLowerBoundI11CHBMapEntryIj12CGViewLayersE17CHBCompareEntriesIS2_16CGCompareMapKeysIjEEEiPKT_iRS8_T0_=0x08d16838 _Z16hbListLowerBoundI11CHBMapEntryItiE17CHBCompareEntriesIS1_16CGCompareMapKeysItEEEiPKT_iRS7_T0_=0x08d0e518 */
#include "CHBSortedList.h"
#include "CHBString.h"

extern "C" int strcmp(const char *a, const char *b);

struct CGCompareNames {
    int operator()(const CHBString &a, const CHBString &b) const { return strcmp(a.c_str(), b.c_str()); }
};

template <class K> struct CGCompareMapKeys {
    int operator()(const K &a, const K &b) const { return a > b ? -1 : b > a ? 1 : 0; }
};

struct CGViewLayers {
    int m_layers[5];
};

typedef CHBMapEntry<CHBString, int> CGNamedValue;
typedef CHBMapEntry<unsigned short, int> CGShadowCornerEntry;
typedef CHBMapEntry<unsigned, CGViewLayers> CGViewLayersEntry;

template int hbListLowerBound(const CGNamedValue *values, int count, const CGNamedValue &value,
                              CHBCompareEntries<CGNamedValue, CGCompareNames> compare);
template int hbListLowerBound(const CGShadowCornerEntry *values, int count, const CGShadowCornerEntry &value,
                              CHBCompareEntries<CGShadowCornerEntry, CGCompareMapKeys<unsigned short> > compare);
template int hbListLowerBound(const CGViewLayersEntry *values, int count, const CGViewLayersEntry &value,
                              CHBCompareEntries<CGViewLayersEntry, CGCompareMapKeys<unsigned> > compare);
