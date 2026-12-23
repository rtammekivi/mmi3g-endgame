/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _Z10hbListCopyI15CGSceneryBufferEvPT_PKS1_i=0x0936b2b4 _Z10hbListCopyI14CGSceneryLightEvPT_PKS1_i=0x0936c258 _Z10hbListCopyI20CGSceneryScreenPointEvPT_PKS1_i=0x0936ba50 _Z10hbListCopyI16CGSceneryOutlineEvPT_PKS1_i=0x0936c6ec _Z10hbListCopyI17CGSceneryBuildingEvPT_PKS1_i=0x0936c864 _Z10hbListCopyI14CGSceneryImageEvPT_PKS1_i=0x0936cde4 _Z10hbListCopyI15CGSceneryNormalEvPT_PKS1_i=0x0936b4d4 _Z10hbListCopyI15CGSceneryVertexEvPT_PKS1_i=0x0936b674 _Z10hbListCopyI26CGSceneryTextureCoordinateEvPT_PKS1_i=0x0936b5c0 _ZN7CHBListI15CGSceneryNormalEC1ERKS1_=0x0936b544 _ZN7CHBListI15CGSceneryVertexEC1ERKS1_=0x0936b6e4 _ZN7CHBListI20CGSceneryScreenPointEC1ERKS1_=0x0936c044 _ZN7CHBListI16CGSceneryOutlineEC1ERKS1_=0x0936c780 _ZN7CHBListI15CGSceneryNormalE7reserveEi=0x0936b760 _ZN7CHBListI15CGSceneryVertexE7reserveEi=0x0936b860 _ZN7CHBListI26CGSceneryTextureCoordinateE7reserveEi=0x0936b960 _ZN7CHBListI14CGSceneryLightE7reserveEi=0x0936c2d4 _ZN7CHBListI15CGSceneryBufferE7reserveEi=0x0936b330 _ZN7CHBListI17CGSceneryBuildingE7reserveEi=0x0936c908 _ZN7CHBListI15CGSceneryBufferE6insertEiiPKS0_=0x0936c0dc _ZN7CHBListI17CGSceneryBuildingE6insertEiiPKS0_=0x0936ca14 _ZN7CHBListI14CGSceneryImageE6insertEiiPKS0_=0x0936ce68 _ZN16CGSceneryOutlineC1Ev=0x0936bba4 _ZN17CGSceneryOutlinesC1Ev=0x0936bbcc _ZN17CGSceneryOutlinesD1Ev=0x0936baf4 _ZN19CGSceneryNamingHintC1Ev=0x093c5544 _ZN13CGSceneryAreaC1Ev=0x080bbd60 _ZN7CHBListI20CGSceneryScreenPointEaSERKS1_=0x0936c6ac _ZN7CHBListI20CGSceneryScreenPointED1Ev=0x0936bab8 _ZN12CGSceneryBoxC1Ev=0x093c6244 _ZN7CHBListI15CGSceneryNormalEC1Ev=0x0936a704 _ZN7CHBListI15CGSceneryNormalED1Ev=0x0936a45c _ZN7CHBListI15CGSceneryNormalEaSERKS1_=0x0936c434 _ZN7CHBListI15CGSceneryVertexEC1Ev=0x0936a71a _ZN7CHBListI15CGSceneryVertexED1Ev=0x0936a4ac _ZN7CHBListI15CGSceneryVertexEaSERKS1_=0x0936c4b4 _ZN7CHBListI26CGSceneryTextureCoordinateEC1Ev=0x0936a3f8 _ZN7CHBListI26CGSceneryTextureCoordinateED1Ev=0x0936a484 _ZN7CHBListI26CGSceneryTextureCoordinateEaSERKS1_=0x0936c474 _ZN17CGSceneryRangeMapC1Ev=0x0936d0e8 _ZN17CGSceneryRangeMapD1Ev=0x0936d100 _ZN17CGSceneryMaterialC1Ev=0x0936b0c0 _Z10hbListCopyI11CHBMapEntryI17CGSceneryMaterialiEEvPT_PKS3_i=0x0936dffc _Z10hbListCopyI13CGSceneryMeshEvPT_PKS1_i=0x0936d928 _ZN7CHBListI13CGSceneryMeshE6resizeEiRKS0_=0x0936db64 _ZN7CHBListI13CGSceneryMeshE6insertEiiPKS0_=0x0936dd30 _ZN7CHBListI13CGSceneryMeshE7reserveEi=0x0936da38 _ZN11CHBMapEntryI17CGSceneryMaterialiEaSERKS1_=0x0936df8c _ZN19CGSceneryRangeEntryC1Ev=0x0936d070 _ZN19CGSceneryRangeEntryC1ERKS_=0x0936c52c _ZN19CGSceneryRangeEntryaSERKS_=0x0936d59c _Z10hbListCopyI19CGSceneryRangeEntryEvPT_PKS1_i=0x0936d5bc _ZN7CHBListI19CGSceneryRangeEntryEC1ERKS1_=0x0936d638 _ZN7CHBListI19CGSceneryRangeEntryEaSERKS1_=0x0936d8e8 memcmp=0x0804b44c _ZN15CGSceneryMeshesC1Ev=0x0936d118 _ZN16CGSceneryBuffersC1Ev=0x0936afe0 _ZN18CGSceneryBuildingsC1Ev=0x0936bbec _ZN16CGSceneryFiguresC1Ev=0x0936b260 _ZN15CGSceneryImagesC1Ev=0x0936b42c _ZN13CGSceneryTileC1Ev=0x0936d364 _ZN13CGSceneryTileC2Ev=0x0936d444 _ZTV13CGSceneryTile=0x09a1850c */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryTile.h"

extern template class CHBList<CGSceneryNormal>;
extern template class CHBList<CGSceneryTextureCoordinate>;
extern template class CHBList<CGSceneryVertex>;
extern template class CHBList<CGSceneryMesh>;

extern "C" int memcmp(const void *first, const void *second, unsigned size);

inline int CGSceneryMaterial::compare(const CGSceneryMaterial &other) const
{
    int difference = m_pass - other.m_pass;
    if (difference)
        return difference;
    difference = memcmp(&m_texture, &other.m_texture, sizeof(m_texture));
    if (difference)
        return difference;
    difference = m_flags - other.m_flags;
    if (difference)
        return difference;
    difference = compareColors(other);
    if (difference)
        return difference;
    difference = m_mode - other.m_mode;
    if (difference)
        return difference;
    difference = m_level - other.m_level;
    if (difference)
        return difference;
    return m_landUse - other.m_landUse;
}

bool CGSceneryMaterial::operator>(const CGSceneryMaterial &other) const
{
    return compare(other) > 0;
}

int CGSceneryMaterial::isInvisible() const
{
    return ((m_ambient >> 24) & 0xff) == 0 && ((m_diffuse >> 24) & 0xff) == 0 && ((m_specular >> 24) & 0xff) == 0;
}

CGSceneryTile::CGSceneryTile() : m_radius(0), m_isLoaded(0), m_height(0), m_hasSides(0)
{
}

void CGSceneryTile::clear()
{
    m_meshes.removeAll();
    m_isLoaded = 0;
}
