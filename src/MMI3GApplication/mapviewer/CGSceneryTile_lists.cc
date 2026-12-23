/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _Z10hbListCopyI15CGSceneryBufferEvPT_PKS1_i=0x0936b2b4 _Z10hbListCopyI14CGSceneryLightEvPT_PKS1_i=0x0936c258 _Z10hbListCopyI20CGSceneryScreenPointEvPT_PKS1_i=0x0936ba50 _Z10hbListCopyI16CGSceneryOutlineEvPT_PKS1_i=0x0936c6ec _Z10hbListCopyI17CGSceneryBuildingEvPT_PKS1_i=0x0936c864 _Z10hbListCopyI14CGSceneryImageEvPT_PKS1_i=0x0936cde4 _Z10hbListCopyI15CGSceneryNormalEvPT_PKS1_i=0x0936b4d4 _Z10hbListCopyI15CGSceneryVertexEvPT_PKS1_i=0x0936b674 _Z10hbListCopyI26CGSceneryTextureCoordinateEvPT_PKS1_i=0x0936b5c0 _ZN7CHBListI15CGSceneryNormalEC1ERKS1_=0x0936b544 _ZN7CHBListI15CGSceneryVertexEC1ERKS1_=0x0936b6e4 _ZN7CHBListI20CGSceneryScreenPointEC1ERKS1_=0x0936c044 _ZN7CHBListI16CGSceneryOutlineEC1ERKS1_=0x0936c780 _ZN7CHBListI15CGSceneryNormalE7reserveEi=0x0936b760 _ZN7CHBListI15CGSceneryVertexE7reserveEi=0x0936b860 _ZN7CHBListI26CGSceneryTextureCoordinateE7reserveEi=0x0936b960 _ZN7CHBListI14CGSceneryLightE7reserveEi=0x0936c2d4 _ZN7CHBListI15CGSceneryBufferE7reserveEi=0x0936b330 _ZN7CHBListI17CGSceneryBuildingE7reserveEi=0x0936c908 _ZN7CHBListI15CGSceneryBufferE6insertEiiPKS0_=0x0936c0dc _ZN7CHBListI17CGSceneryBuildingE6insertEiiPKS0_=0x0936ca14 _ZN7CHBListI14CGSceneryImageE6insertEiiPKS0_=0x0936ce68 _ZN16CGSceneryOutlineC1Ev=0x0936bba4 _ZN17CGSceneryOutlinesC1Ev=0x0936bbcc _ZN17CGSceneryOutlinesD1Ev=0x0936baf4 _ZN19CGSceneryNamingHintC1Ev=0x093c5544 _ZN13CGSceneryAreaC1Ev=0x080bbd60 _ZN7CHBListI20CGSceneryScreenPointEaSERKS1_=0x0936c6ac _ZN7CHBListI20CGSceneryScreenPointED1Ev=0x0936bab8 _ZN12CGSceneryBoxC1Ev=0x093c6244 _ZN7CHBListI15CGSceneryNormalEC1Ev=0x0936a704 _ZN7CHBListI15CGSceneryNormalED1Ev=0x0936a45c _ZN7CHBListI15CGSceneryNormalEaSERKS1_=0x0936c434 _ZN7CHBListI15CGSceneryVertexEC1Ev=0x0936a71a _ZN7CHBListI15CGSceneryVertexED1Ev=0x0936a4ac _ZN7CHBListI15CGSceneryVertexEaSERKS1_=0x0936c4b4 _ZN7CHBListI26CGSceneryTextureCoordinateEC1Ev=0x0936a3f8 _ZN7CHBListI26CGSceneryTextureCoordinateED1Ev=0x0936a484 _ZN7CHBListI26CGSceneryTextureCoordinateEaSERKS1_=0x0936c474 _ZN17CGSceneryRangeMapC1Ev=0x0936d0e8 _ZN17CGSceneryRangeMapD1Ev=0x0936d100 _ZN17CGSceneryMaterialC1Ev=0x0936b0c0 _Z10hbListCopyI11CHBMapEntryI17CGSceneryMaterialiEEvPT_PKS3_i=0x0936dffc _Z10hbListCopyI13CGSceneryMeshEvPT_PKS1_i=0x0936d928 _ZN7CHBListI13CGSceneryMeshE6resizeEiRKS0_=0x0936db64 _ZN7CHBListI13CGSceneryMeshE6insertEiiPKS0_=0x0936dd30 _ZN7CHBListI13CGSceneryMeshE7reserveEi=0x0936da38 _ZN11CHBMapEntryI17CGSceneryMaterialiEaSERKS1_=0x0936df8c _ZN19CGSceneryRangeEntryC1Ev=0x0936d070 _ZN19CGSceneryRangeEntryC1ERKS_=0x0936c52c _ZN19CGSceneryRangeEntryaSERKS_=0x0936d59c _Z10hbListCopyI19CGSceneryRangeEntryEvPT_PKS1_i=0x0936d5bc _ZN7CHBListI19CGSceneryRangeEntryEC1ERKS1_=0x0936d638 _ZN7CHBListI19CGSceneryRangeEntryEaSERKS1_=0x0936d8e8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryGeometry.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_CGSceneryTile_cpp[] __asm__("s_09a1851c");

template <class T> void hbListCopy(T *to, const T *from, int count)
{
    int isInvalid = to == 0 || from == 0 || count < 0;
    if (isInvalid) {
        hbAssertFailed(51, s_CGSceneryTile_cpp);
        return;
    }
    while (count-- > 0)
        to[count] = from[count];
}

template void hbListCopy(CGSceneryBuffer *to, const CGSceneryBuffer *from, int count);
template void hbListCopy(CGSceneryLight *to, const CGSceneryLight *from, int count);
template void hbListCopy(CGSceneryScreenPoint *to, const CGSceneryScreenPoint *from, int count);
template void hbListCopy(CGSceneryOutline *to, const CGSceneryOutline *from, int count);
template void hbListCopy(CGSceneryBuilding *to, const CGSceneryBuilding *from, int count);
template void hbListCopy(CGSceneryImage *to, const CGSceneryImage *from, int count);
template CHBList<CGSceneryNormal>::CHBList(const CHBList &other);
template CHBList<CGSceneryVertex>::CHBList(const CHBList &other);
template CHBList<CGSceneryScreenPoint>::CHBList(const CHBList &other);
template void CHBList<CGSceneryNormal>::reserve(int capacity);
template void CHBList<CGSceneryVertex>::reserve(int capacity);
template void CHBList<CGSceneryTextureCoordinate>::reserve(int capacity);
template void CHBList<CGSceneryLight>::reserve(int capacity);
template void CHBList<CGSceneryBuffer>::reserve(int capacity);
template void CHBList<CGSceneryBuilding>::reserve(int capacity);
template void CHBList<CGSceneryBuffer>::insert(int index, int count, const CGSceneryBuffer *values);
template void CHBList<CGSceneryBuilding>::insert(int index, int count, const CGSceneryBuilding *values);
template void CHBList<CGSceneryImage>::insert(int index, int count, const CGSceneryImage *values);
template void hbListCopy(CGSceneryRangeEntry *to, const CGSceneryRangeEntry *from, int count);
template void hbListCopy(CGSceneryMesh *to, const CGSceneryMesh *from, int count);
template void hbListCopy(CGSceneryMaterialEntry *to, const CGSceneryMaterialEntry *from, int count);
template CHBList<CGSceneryRangeEntry>::CHBList(const CHBList &other);
template void CHBList<CGSceneryMesh>::reserve(int capacity);
template void CHBList<CGSceneryMesh>::resize(int count, const CGSceneryMesh &value);
template void CHBList<CGSceneryMesh>::insert(int index, int count, const CGSceneryMesh *values);

template <>
CHBList<CGSceneryTextureCoordinate>::CHBList() : m_count(0), m_capacity(0), m_data(0), m_default()
{
}

CGSceneryRangeEntry::CGSceneryRangeEntry() : m_key(0), m_value()
{
}

CGSceneryRangeEntry &CGSceneryRangeEntry::operator=(const CGSceneryRangeEntry &other)
{
    if (this != &other) {
        m_key = other.m_key;
        m_value = other.m_value;
    }
    return *this;
}

template <> CGSceneryMaterialEntry &CGSceneryMaterialEntry::operator=(const CHBMapEntry &other)
{
    if (this != &other) {
        m_key = other.m_key;
        m_value = other.m_value;
    }
    return *this;
}
