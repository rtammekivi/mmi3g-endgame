/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGSceneryData17discardImageTilesEv=0x08d1a1ac _ZN11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageED1Ev=0x08d13188 __movstrSI12_i4=0x0804d180 _Z16hbListLowerBoundI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageE17CHBCompareEntriesIS3_16CGCompareTileIdsEEiPKT_iRS8_T0_=0x08d1632c _ZdaPv=0x0807e79c _ZN11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageEC1ERKS0_RKS1_=0x08d13154 _ZN11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageEC1Ev=0x08d16258 _ZN11CScreenRectC1ERKS_=0x08121ba0 _ZN13CGSceneryData13discardImagesEv=0x08d179b4 _ZN13CGSceneryData13queueRequestsERK7CHBListI16CGSceneryRequestE=0x08d16698 _ZN13CHBSortedListI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageE17CHBCompareEntriesIS3_16CGCompareTileIdsEE12insertSortedERKS3_=0x08d194e0 _ZN21CGSceneryTileCoverageC1Ei=0x08d12c34 _ZN7CHBListI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageEE6insertEiiPKS3_=0x08d19378 _ZN7CHBListI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageEEixEi=0x08d146d0 _ZN7CHBListI16CGSceneryRequestE6insertEiiPKS0_=0x08d16504 _ZN7CHBListI16CGSceneryRequestEC1Ev=0x08d12c58 _ZN7CHBListI16CGSceneryRequestED1Ev=0x08d12dc8 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6removeEii=0x08d137cc _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEixEi=0x08d13568 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZNK13CHBSortedListI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageE17CHBCompareEntriesIS3_16CGCompareTileIdsEE4findERKS3_=0x08d163d4 _ZNK13CHBSortedListIP23CGSceneryImageContainer21CGCompareContainerIdsE4findERKS1_=0x08d14820 _ZNK7CHBListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEEixEi=0x08d14420 _ZNK7CHBListI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageEEixEi=0x08d1473c _ZNK7CHBListI11CHBMapEntryIjS_I12CScreenPointEEEixEi=0x08d14610 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZNK7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEixEi=0x08d14708 _ZNK7CHBListIP23CGSceneryImageContainerEixEi=0x08d133b8 _ZN22CGSceneryCoverageTableC1Ei=0x08d16314 _ZN22CGSceneryCoverageTableD1Ev=0x08d146b8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryData.h"

extern const CHBTraceInfo d_discardImageTile __asm__("d_09d0cc68");
extern const char s_imageReferenceCount[] __asm__("s_098311c8");
extern const char s_sceneryReferencesImage[] __asm__("s_098311f0");
extern const char s_discardingImageTile[] __asm__("s_09831230");

extern template struct CHBMapEntry<CGHydraTileId, CGSceneryTileCoverage>;
extern template struct CHBList<CGSceneryCoverageEntry>;
extern template struct CHBSortedList<CGSceneryCoverageEntry,
                                     CHBCompareEntries<CGSceneryCoverageEntry, CGCompareTileIds> >;

struct CGSceneryCoverageTable : CGSceneryCoverageMap {
    CGSceneryCoverageTable(int capacity) __asm__("FUN_08d16314");
    ~CGSceneryCoverageTable() __asm__("FUN_08d146b8");
    void add(const CGHydraTileId &id, const CGSceneryTileCoverage &coverage)
    {
        insertSorted(CGSceneryCoverageEntry(id, coverage));
    }
    CGSceneryTileCoverage &coverageAt(int index) { return const_cast<CGSceneryTileCoverage &>(at(index).m_value); }
};

void CGSceneryData::discardImageTiles()
{
    CHBTrace trace(&d_discardImageTile);
    CGSceneryLock lock(&m_mutex);
    discardImages();
    CGSceneryCoverageTable coverage(m_imageIndex.count());
    for (int i = 0; i < m_imageIndex.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_imageReferenceCount, m_imageIndex.at(i)->id().m_layer, m_imageIndex.at(i)->id().m_tile,
                        m_imageIndex.at(i)->references());
        coverage.add(m_imageIndex.at(i)->id(), CGSceneryTileCoverage(0));
    }
    for (int i = 0; i < m_viewAreas.count(); i++) {
        const CGSceneryArea &area = m_viewAreas.at(i).m_value;
        if (area.count() != 0) {
            for (int j = 0; j < m_images.count(); j++) {
                const CGSceneryTileImages &tile = m_images.at(j).value();
                if (tile.m_priority & m_viewAreas.at(i).key()) {
                    const CScreenPoint *points = &area[0];
                    int isVisible = isAreaIntersecting(points, area.count(), tile.m_bounds);
                    const CGSceneryImageContainerSet &images = m_images.at(j).value().m_images;
                    for (int k = 0; k < images.count(); k++) {
                        if (trace.isEnabled(64))
                            trace.debug(s_sceneryReferencesImage, m_images.at(j).key().m_layer,
                                        m_images.at(j).key().m_tile, tile.m_priority,
                                        images.at(k).m_container->id().m_layer, images.at(k).m_container->id().m_tile);
                        const CGSceneryCoverageTable &known = coverage;
                        int index = known.find(
                            CGSceneryCoverageEntry(images.at(k).m_container->id(), CGSceneryTileCoverage(0)));
                        if (index >= 0) {
                            CGSceneryTileCoverage &covered = coverage.coverageAt(index);
                            if (isVisible)
                                covered.m_priority = 1;
                            else
                                covered.m_bounds.unite(tile.m_bounds);
                        }
                    }
                }
            }
        }
    }
    CHBList<CGSceneryRequest> requests;
    for (int i = 0; i < coverage.count(); i++) {
        const CGSceneryTileCoverage &covered = coverage.at(i).value();
        if (!covered.m_priority) {
            CGHydraTileId id(coverage.at(i).key());
            if (trace.isEnabled(32))
                trace.alert(s_discardingImageTile, id.m_layer, id.m_tile);
            m_isDiscarding = 1;
            for (int j = m_newImages.count() - 1; j >= 0; j--) {
                const CGHydraTileId &newId = m_newImages[j].m_container->id();
                if (int isSame = newId.m_layer == id.m_layer && newId.m_tile == id.m_tile)
                    m_newImages.remove(j, j);
            }
            CGSceneryImageContainer probe(id);
            if (m_imageIndex.find(&probe) >= 0) {
                CScreenPoint centre(covered.m_bounds.x() / 2 + covered.m_bounds.right() / 2,
                                    covered.m_bounds.y() / 2 + covered.m_bounds.bottom() / 2);
                CGSceneryRequest request(id, 1, centre, covered.m_bounds);
                requests.insert(requests.count(), 1, &request);
            }
        }
    }
    queueRequests(requests);
}
