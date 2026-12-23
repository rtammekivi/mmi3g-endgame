/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CHBMapEntryIjjEC1ERKjS2_=0x08073f18 _ZN11CHBMapEntryIjjED1Ev=0x08052edc _ZNK13CHBSortedListI11CHBMapEntryIjjE17CHBCompareEntriesIS1_14CHBCompareKeysIjEEE4findERKS1_=0x08074bc4 _ZN13CHBSortedListI11CHBMapEntryIjjE17CHBCompareEntriesIS1_14CHBCompareKeysIjEEE12insertSortedERKS1_=0x0807520c _ZN7CHBListI11CHBMapEntryIjjEE6removeEii=0x08fd7ac8 */
#include "CHBSortedList.h"

typedef CHBMapEntry<unsigned, unsigned> CGGROptionEntry;
typedef CHBSortedList<CGGROptionEntry, CHBCompareEntries<CGGROptionEntry, CHBCompareKeys<unsigned> > > CGGROptionMap;

extern CGGROptionMap drawOptions __asm__("d_09d89718");

static inline void remove(CGGROptionMap &map, const unsigned &key)
{
    int index = map.find(CGGROptionEntry(key, 0));
    if (index >= 0)
        map.remove(index, index);
}

static inline void insert(CGGROptionMap &map, const unsigned &key, const unsigned &value)
{
    map.insertSorted(CGGROptionEntry(key, value));
}

void setDrawOption(unsigned key, unsigned value) __asm__("FUN_092d8fcc");

void setDrawOption(unsigned key, unsigned value)
{
    remove(drawOptions, key);
    insert(drawOptions, key, value);
}
