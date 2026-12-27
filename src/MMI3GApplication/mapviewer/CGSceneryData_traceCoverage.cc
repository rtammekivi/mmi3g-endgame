/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN22CGSceneryCoverageTableC1Ei=0x08d16314 _ZN22CGSceneryCoverageTableD1Ev=0x08d146b8 __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c _ZN11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageEC1ERKS0_RKS1_=0x08d13154 _ZN11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageED1Ev=0x08d13188 _ZN13CHBSortedListI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageE17CHBCompareEntriesIS3_16CGCompareTileIdsEE12insertSortedERKS3_=0x08d194e0 _ZN21CGSceneryTileCoverageC1Ei=0x08d12c34 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageE17CHBCompareEntriesIS3_16CGCompareTileIdsEE4findERKS3_=0x08d163d4 _ZNK7CHBListI11CHBMapEntryI13CGHydraTileId19CGSceneryTileImagesEEixEi=0x08d14420 _ZNK7CHBListI11CHBMapEntryI13CGHydraTileId21CGSceneryTileCoverageEEixEi=0x08d1473c _ZNK7CHBListI11CHBMapEntryIjS_I12CScreenPointEEEixEi=0x08d14610 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZNK7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEixEi=0x08d14708 _ZNK7CHBListIP23CGSceneryImageContainerEixEi=0x08d133b8 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryData.h"

extern template struct CHBList<CGSceneryCoverageEntry>;
extern template struct CHBMapEntry<CGHydraTileId, CGSceneryTileCoverage>;
extern template struct CHBSortedList<CGSceneryCoverageEntry,
                                     CHBCompareEntries<CGSceneryCoverageEntry, CGCompareTileIds> >;

struct CGSceneryCoverageTable : CGSceneryCoverageMap {
    CGSceneryCoverageTable(int capacity) __asm__("FUN_08d16314");
    ~CGSceneryCoverageTable() __asm__("FUN_08d146b8");
    void add(const CGHydraTileId &id, const CGSceneryTileCoverage &coverage)
    {
        insertSorted(CGSceneryCoverageEntry(id, coverage));
    }
    int indexOf(const CGSceneryCoverageEntry &entry) const { return find(entry); }
    CGSceneryTileCoverage &coverageAt(int index) { return const_cast<CGSceneryTileCoverage &>(at(index).m_value); }
};

extern const CHBTraceInfo d_traceCoverage __asm__("d_09d0cbd8");
extern const char s_areaLine[] __asm__("s_09830ff0");
extern const char s_tileRectangle[] __asm__("s_09831108");
extern const char s_imageRectangle[] __asm__("s_09831128");

static inline int toShade(int &distance)
{
    distance *= 32;
    return distance;
}

void CGSceneryData::traceCoverage()
{
    CHBTrace trace(&d_traceCoverage);
    if (trace.isEnabled(8)) {
        CGSceneryLock lock(&m_mutex);
        CGSceneryCoverageTable coverage(m_imageIndex.count());
        for (int i = 0; i < m_imageIndex.count(); i++)
            coverage.add(m_imageIndex.at(i)->id(), CGSceneryTileCoverage());
        for (int i = 0; i < m_layerAreas.count(); i++) {
            const CGSceneryArea &area = m_layerAreas.at(i).m_value;
            if (area.count() != 0) {
                for (int j = 0; j < area.count(); j++)
                    trace.info(s_areaLine, area[j].x() / 100, area[j].y() / 100, area[(j + 1) % area.count()].x() / 100,
                               area[(j + 1) % area.count()].y() / 100, m_layerAreas.at(i).key() * 4);
                for (int j = 0; j < m_images.count(); j++) {
                    const CGSceneryTileImages &images = m_images.at(j).m_value;
                    if (images.m_priority & m_layerAreas.at(i).key()) {
                        const CScreenPoint *points = &area[0];
                        int isVisible[1];
                        isVisible[0] = isAreaIntersecting(points, area.count(), images.m_bounds);
                        const CGSceneryImageContainerSet &containers = m_images.at(j).m_value.m_images;
                        for (int k = 0; k < containers.count(); k++) {
                            int index = coverage.indexOf(
                                CGSceneryCoverageEntry(containers.at(k).m_container->id(), CGSceneryTileCoverage()));
                            if (index >= 0) {
                                CGSceneryTileCoverage &tile = coverage.coverageAt(index);
                                tile.m_priority = tile.m_priority || isVisible[0];
                                tile.m_bounds.unite(images.m_bounds);
                            }
                        }
                        int distance = (m_layerAreas.count() - i) << 1;
                        int margin = distance + 1;
                        trace.info(s_tileRectangle, images.m_bounds.x() / 100 + margin, images.m_bounds.y() / 100 + margin,
                                   images.m_bounds.right() / 100 - margin, images.m_bounds.bottom() / 100 - margin,
                                   isVisible[0] ? 0 : 255, toShade(distance), images.m_priority * 4, margin);
                    }
                }
            }
        }
        for (int i = 0; i < coverage.count(); i++) {
            const CGSceneryTileCoverage &tile = coverage.at(i).m_value;
            trace.info(s_imageRectangle, tile.m_bounds.x() / 100 + 1, tile.m_bounds.y() / 100 + 1,
                       tile.m_bounds.right() / 100 - 1, tile.m_bounds.bottom() / 100 - 1, tile.m_priority ? 0 : 255);
        }
    }
}
