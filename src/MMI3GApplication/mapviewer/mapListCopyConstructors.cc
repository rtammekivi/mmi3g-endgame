/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-optimize-sibling-calls -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 memcpy=0x08049910 _Z10hbListCopyI11CGMapVectorEvPT_PKS1_i=0x09276148 _ZN7CHBListI11CGMapVectorEC1ERKS1_=0x092762bc _Z10hbListCopyI11CShortPointEvPT_PKS1_i=0x0926ac90 _ZN7CHBListI11CShortPointEC1ERKS1_=0x092789bc _Z10hbListCopyI14SGMapNamePlaceEvPT_PKS1_i=0x092845b0 _ZN7CHBListI14SGMapNamePlaceEC1ERKS1_=0x0928462c */
#define CGMAPNAMECOLLECTION_LISTS
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"
#include "CGMapVector.h"
#include "CShortPoint.h"

template <> void hbListCopy(CGMapVector *dst, const CGMapVector *src, int n);
template <> void hbListCopy(CShortPoint *dst, const CShortPoint *src, int n);
template <> void hbListCopy(SGMapNamePlace *dst, const SGMapNamePlace *src, int n);

template CHBList<CGMapVector>::CHBList(const CHBList<CGMapVector> &other);
template CHBList<CShortPoint>::CHBList(const CHBList<CShortPoint> &other);
template CHBList<SGMapNamePlace>::CHBList(const CHBList<SGMapNamePlace> &other);
