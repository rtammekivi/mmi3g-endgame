/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z10hbListCopyI19CGMapTmcMarkerEntryEvPT_PKS1_i=0x09279248 _Z16hbListLowerBoundI19CGMapTmcMarkerEntry21CGMapTmcMarkerCompareEiPKT_iRS3_T0_=0x092790f8 _ZNK13CHBSortedListI19CGMapTmcMarkerEntry21CGMapTmcMarkerCompareE4findERKS0_=0x09279194 _ZNK7CHBListI19CGMapTmcMarkerEntryEixEi=0x09278c6c _ZN7CHBListI19CGMapTmcMarkerEntryEixEi=0x09278ca4 _ZN7CHBListI19CGMapTmcMarkerEntryE6insertEiiPKS0_=0x092792c4 _ZN13CHBSortedListI19CGMapTmcMarkerEntry21CGMapTmcMarkerCompareE12insertSortedERKS0_=0x09279430 */
#include "CGMapStyleTMCMarkerLists.h"

extern const char tmcMarkerFile[] __asm__("s_099fcbe0");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <> const CGMapTmcMarkerEntry &CHBList<CGMapTmcMarkerEntry>::operator[](int index) const;
template <> CGMapTmcMarkerEntry &CHBList<CGMapTmcMarkerEntry>::operator[](int index);
template <> void CHBList<CGMapTmcMarkerEntry>::insert(int index, int count, const CGMapTmcMarkerEntry *values);

CGMapTmcMarkerEntry &CGMapTmcMarkerEntry::operator=(const CGMapTmcMarkerEntry &other)
{
    if (this != &other) {
        m_key = other.m_key;
        m_value = other.m_value;
    }
    return *this;
}

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, tmcMarkerFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template void hbListCopy<CGMapTmcMarkerEntry>(CGMapTmcMarkerEntry *dst, const CGMapTmcMarkerEntry *src, int n);
template int hbListLowerBound(const CGMapTmcMarkerEntry *values, int count, const CGMapTmcMarkerEntry &value, CGMapTmcMarkerCompare compare);
template int CGMapTmcMarkerList::find(const CGMapTmcMarkerEntry &value) const;
template int CGMapTmcMarkerList::insertSorted(const CGMapTmcMarkerEntry &value);
