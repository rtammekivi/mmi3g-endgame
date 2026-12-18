/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZNK10CHBCompareI9E0806c1e4E7compareERKS0_S3_=0x0806c1e4 _ZN10CHBCompareI9E0806c1e4EC1ERKS1_=0x0806c274 _ZNK7CHBListI9E0806c1e4EixEi=0x0806bef8 _Z12hbLowerBoundI9E0806c1e410CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x0806c200 _ZNK13CHBSortedListI9E0806c1e410CHBCompareIS0_EE4findERKS0_=0x0806c284 _ZNK13CHBSortedListI9E0806c1e410CHBCompareIS0_EE7indexOfERKS0_=0x0806c2d8 _ZN9E0806c1e4C1ERKiS1_=0x0806bdcc _ZN9E0806c1e4D1Ev=0x0806bde2 _ZNK6CHBMapI9E0806c1e410CHBCompareIS0_EiE10indexOfKeyERKi=0x0806c330 */
#include "CHBSortedList.h"

struct E0806c1e4 {
    E0806c1e4(const int &a, const int &b);
    ~E0806c1e4();
    char m_d[8];
};

template <> int CHBCompare<E0806c1e4>::compare(const E0806c1e4 &a, const E0806c1e4 &b) const;
template <> CHBCompare<E0806c1e4>::CHBCompare(const CHBCompare &compare);
template <> const E0806c1e4 &CHBList<E0806c1e4>::operator[](int i) const;
template int hbLowerBound<E0806c1e4, CHBCompare<E0806c1e4> >(const E0806c1e4 *first, int n, const E0806c1e4 &value, const CHBCompare<E0806c1e4> &compare);
template int CHBSortedList<E0806c1e4, CHBCompare<E0806c1e4> >::find(const E0806c1e4 &value) const;
template int CHBSortedList<E0806c1e4, CHBCompare<E0806c1e4> >::indexOf(const E0806c1e4 &value) const;
template int CHBMap<E0806c1e4, CHBCompare<E0806c1e4>, int>::indexOfKey(const int &key) const;
