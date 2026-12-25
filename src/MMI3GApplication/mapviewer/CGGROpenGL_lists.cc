/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK7CHBListIP13CGGRLineStyleEixEi=0x092d4cb8 _ZN7CHBListIP13CGGRLineStyleEixEi=0x092d4c84 _ZN7CHBListIP13CGGRLineStyleE6insertEiiPKS1_=0x092d80bc _Z16hbListLowerBoundIP13CGGRLineStyle14CHBCompareKeysIS1_EEiPKT_iRS5_T0_=0x092d546c _ZN13CHBSortedListIP13CGGRLineStyle14CHBCompareKeysIS1_EE12insertSortedERKS1_=0x092d81bc _ZNK13CHBSortedListIP13CGGRLineStyle14CHBCompareKeysIS1_EE4findERKS1_=0x092d54b8 _ZNK7CHBListIP13CGGRFillStyleEixEi=0x092d4d54 _ZN7CHBListIP13CGGRFillStyleEixEi=0x092d4d20 _ZN7CHBListIP13CGGRFillStyleE6insertEiiPKS1_=0x092d8310 _Z16hbListLowerBoundIP13CGGRFillStyle14CHBCompareKeysIS1_EEiPKT_iRS5_T0_=0x092d575c _ZN13CHBSortedListIP13CGGRFillStyle14CHBCompareKeysIS1_EE12insertSortedERKS1_=0x092d8410 _ZNK13CHBSortedListIP13CGGRFillStyle14CHBCompareKeysIS1_EE4findERKS1_=0x092d57a8 _ZNK7CHBListIP9CGGRImageEixEi=0x092d4cec _ZN7CHBListIP9CGGRImageEixEi=0x092d53a8 _ZN7CHBListIP9CGGRImageE6insertEiiPKS1_=0x092d85bc _Z16hbListLowerBoundIP9CGGRImage14CHBCompareKeysIS1_EEiPKT_iRS5_T0_=0x092d56ac _ZN13CHBSortedListIP9CGGRImage14CHBCompareKeysIS1_EE12insertSortedERKS1_=0x092d86bc _ZNK13CHBSortedListIP9CGGRImage14CHBCompareKeysIS1_EE4findERKS1_=0x092d56f8 _Z16hbListLowerBoundIP8CGGRTile14CHBCompareKeysIS1_EEiPKT_iRS5_T0_=0x092d5980 */
#include "CGGROpenGL.h"

template <> CGGRLineStyle *const &CHBList<CGGRLineStyle *>::operator[](int index) const;
template <> CGGRLineStyle *&CHBList<CGGRLineStyle *>::operator[](int index);
template <> void CHBList<CGGRLineStyle *>::insert(int index, int count, CGGRLineStyle *const *values);
template <> CGGRFillStyle *const &CHBList<CGGRFillStyle *>::operator[](int index) const;
template <> CGGRFillStyle *&CHBList<CGGRFillStyle *>::operator[](int index);
template <> void CHBList<CGGRFillStyle *>::insert(int index, int count, CGGRFillStyle *const *values);
template <> CGGRImage *const &CHBList<CGGRImage *>::operator[](int index) const;
template <> CGGRImage *&CHBList<CGGRImage *>::operator[](int index);
template <> void CHBList<CGGRImage *>::insert(int index, int count, CGGRImage *const *values);

template int CHBSortedList<CGGRLineStyle *, CHBCompareKeys<CGGRLineStyle *> >::find(CGGRLineStyle *const &value) const;
template int CHBSortedList<CGGRLineStyle *, CHBCompareKeys<CGGRLineStyle *> >::insertSorted(CGGRLineStyle *const &value);
template int CHBSortedList<CGGRFillStyle *, CHBCompareKeys<CGGRFillStyle *> >::find(CGGRFillStyle *const &value) const;
template int CHBSortedList<CGGRFillStyle *, CHBCompareKeys<CGGRFillStyle *> >::insertSorted(CGGRFillStyle *const &value);
template int CHBSortedList<CGGRImage *, CHBCompareKeys<CGGRImage *> >::find(CGGRImage *const &value) const;
template int CHBSortedList<CGGRImage *, CHBCompareKeys<CGGRImage *> >::insertSorted(CGGRImage *const &value);
template int hbListLowerBound(CGGRTile *const *values, int count, CGGRTile *const &value, CHBCompareKeys<CGGRTile *> compare);
