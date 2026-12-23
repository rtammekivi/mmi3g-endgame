/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _Z16hbListLowerBoundI11CHBMapEntryI17SGLandmarkIconKeyiE17CGLandmarkCompareIS2_S1_EEiPKT_iRS6_T0_=0x092a4a9c _ZN13CHBSortedListI11CHBMapEntryI17SGLandmarkIconKeyiE17CGLandmarkCompareIS2_S1_EE12insertSortedERKS2_=0x092a5020 _Z16hbListLowerBoundI11CHBMapEntryI14SGLandmarkTile16SGLandmarkBoundsE17CGLandmarkCompareIS3_S1_EEiPKT_iRS7_T0_=0x092a4bec _ZNK13CHBSortedListI11CHBMapEntryI14SGLandmarkTile16SGLandmarkBoundsE17CGLandmarkCompareIS3_S1_EE4findERKS3_=0x092a5174 _ZN13CHBSortedListI11CHBMapEntryI14SGLandmarkTile16SGLandmarkBoundsE17CGLandmarkCompareIS3_S1_EE12insertSortedERKS3_=0x092a542c _ZN7CHBListI11CHBMapEntryI14SGLandmarkTile16SGLandmarkBoundsEE6insertEiiPKS3_=0x092a52c0 _ZN7CHBListI11CHBMapEntryI17SGLandmarkIconKeyiEE6insertEiiPKS2_=0x092a4eb8 _ZNK7CHBListI11CHBMapEntryI14SGLandmarkTile16SGLandmarkBoundsEEixEi=0x092a45cc _ZNK7CHBListI11CHBMapEntryI17SGLandmarkIconKeyiEEixEi=0x092a3fc0 _ZN7CHBListI11CHBMapEntryI14SGLandmarkTile16SGLandmarkBoundsEEixEi=0x092a4604 _ZN7CHBListI11CHBMapEntryI17SGLandmarkIconKeyiEEixEi=0x092a4594 */
#include "CHBSortedList.h"

struct SGLandmarkTile {
    int operator>(const SGLandmarkTile &other) const
    {
        if (m_level > other.m_level || (m_level == other.m_level && m_id > other.m_id))
            return 1;
        return 0;
    }
    int operator==(const SGLandmarkTile &other) const { return m_level == other.m_level && m_id == other.m_id; }

    unsigned m_level;
    unsigned long long m_id;
};

struct SGLandmarkIconKey {
    int operator>(const SGLandmarkIconKey &other) const
    {
        if (m_tile > other.m_tile
               || (m_tile == other.m_tile
                   && (m_image > other.m_image || (m_image == other.m_image && m_size > other.m_size))))
            return 1;
        return 0;
    }

    SGLandmarkTile m_tile;
    SGLandmarkTile m_image;
    unsigned m_size;
};

struct SGLandmarkBounds {
    int m_0[4];
};

template <class E, class K> struct CGLandmarkCompare {
    CGLandmarkCompare() {}
    CGLandmarkCompare(const CGLandmarkCompare &) {}
    int operator()(const E &a, const E &b) const { return compare(a.m_key, b.m_key); }
    int compare(const K &a, const K &b) const
    {
        if (a > b)
            return -1;
        return b > a;
    }
};

typedef CHBMapEntry<SGLandmarkIconKey, int> CGLandmarkIconEntry;
typedef CHBMapEntry<SGLandmarkTile, SGLandmarkBounds> CGLandmarkBoundsEntry;
typedef CGLandmarkCompare<CGLandmarkIconEntry, SGLandmarkIconKey> CGLandmarkIconCompare;
typedef CGLandmarkCompare<CGLandmarkBoundsEntry, SGLandmarkTile> CGLandmarkBoundsCompare;

template <> CGLandmarkIconEntry &CHBList<CGLandmarkIconEntry>::operator[](int index);
template <> const CGLandmarkIconEntry &CHBList<CGLandmarkIconEntry>::operator[](int index) const;
template <> CGLandmarkBoundsEntry &CHBList<CGLandmarkBoundsEntry>::operator[](int index);
template <> const CGLandmarkBoundsEntry &CHBList<CGLandmarkBoundsEntry>::operator[](int index) const;
template <> void CHBList<CGLandmarkIconEntry>::insert(int index, int count, const CGLandmarkIconEntry *values);
template <> void CHBList<CGLandmarkBoundsEntry>::insert(int index, int count, const CGLandmarkBoundsEntry *values);

template int hbListLowerBound(const CGLandmarkIconEntry *values, int count, const CGLandmarkIconEntry &value, CGLandmarkIconCompare compare);
template int hbListLowerBound(const CGLandmarkBoundsEntry *values, int count, const CGLandmarkBoundsEntry &value, CGLandmarkBoundsCompare compare);
template int CHBSortedList<CGLandmarkIconEntry, CGLandmarkIconCompare>::insertSorted(const CGLandmarkIconEntry &value);
template int CHBSortedList<CGLandmarkBoundsEntry, CGLandmarkBoundsCompare>::insertSorted(const CGLandmarkBoundsEntry &value);
template int CHBSortedList<CGLandmarkBoundsEntry, CGLandmarkBoundsCompare>::find(const CGLandmarkBoundsEntry &value) const;
