/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN20CXacDataBlockPointerC1Ev=0x082341d0 _ZN20CXacDataBlockPointerC1EP22CHeapObjectBasePointer=0x08cf0e38 _ZN20CXacDataBlockPointerC1EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cf0e44 _ZN13CXacFePointerC1Ev=0x08cf17b0 _ZN13CXacFePointerC1EP22CHeapObjectBasePointer=0x08cf17b8 _ZN13CXacFePointerC1EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cf17c4 _ZN21CXacLayerGroupPointerC1Ev=0x08cf17d0 _ZN21CXacLayerGroupPointerC1EP22CHeapObjectBasePointer=0x08cf17d8 _ZN21CXacLayerGroupPointerC1EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cf17e4 _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointer=0x08cc48b4 _ZN22CHeapObjectPointerBaseC2EP22CHeapObjectBasePointerP17CHeapObjectLoaderP13CHeapJobQueuePv=0x08cc48cc _ZN22CHeapObjectPointerBaseD2Ev=0x08cc48ec _ZN22CHeapObjectPointerBaseC2ERKS_=0x08cc4888 _ZN19CXacDataBlockLoaderC1EP6CXacDbPKciiit=0x08cf0e7c _ZN20CXacLayerGroupLoaderC1EP6CXacDbiii=0x08cf17f0 sprintf=0x0804bf58 */
#include "CXacDb.h"

extern "C" int sprintf(char *text, const char *format, ...);

extern const CGnTraceContext traceGetFe __asm__("d_0982ca88");
extern const CGnTraceContext traceGetBlockInfo __asm__("d_0982ca94");
extern const CGnTraceContext traceGetFeOfBlock __asm__("d_0982caa0");
extern const CGnTraceContext traceGetLevel3Group __asm__("d_0982caac");
extern const CGnTraceContext traceGetGlobalPlaces __asm__("d_0982cab8");
extern const CGnTraceContext traceGetGlobalPoi __asm__("d_0982cac4");
extern const CGnTraceContext traceGetGlobalPostalCodes __asm__("d_0982cad0");
extern const CGnTraceContext traceGetGlobalBlock __asm__("d_0982cadc");
extern const CGnTraceContext traceGetGlobalLevel1 __asm__("d_0982cae8");
extern const CGnTraceContext traceGetLayerGroup __asm__("d_0982caf4");
extern const char s_empty[] __asm__("s_0982c06c");
extern const char s_illegalFe[] __asm__("s_0982c274");
extern const char s_featureRange[] __asm__("s_0982c2d8");
extern const char s_illegalLayer[] __asm__("s_0982c360");
extern const char s_illegalBlock[] __asm__("s_0982c458");
extern const char s_groupRange[] __asm__("s_0982c518");
extern const char s_placesFile[] __asm__("s_0982c548");
extern const char s_poiFile[] __asm__("s_0982c5a0");
extern const char s_postalCodesFile[] __asm__("s_0982c5f8");
extern const char s_layerRange[] __asm__("s_0982c668");
extern const char s_level3GroupRange[] __asm__("s_0982c688");
extern const char s_blockFile[] __asm__("s_0982c6b8");
extern const char s_level1File[] __asm__("s_0982c728");

CXacFePointer CXacDb::getFe(int feature, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetFe);
    if (feature < 0 || feature >= m_featureAmount) {
        GN_TRACE(&traceGetFe, GnError, (s_illegalFe, feature));
        return CXacFePointer();
    }
    SXacFeature *entry = &m_features[feature];
    if (loadAndWait)
        return CXacFePointer(&entry->m_pointer, this, m_heap, reinterpret_cast<void *>(feature));
    return CXacFePointer(&entry->m_pointer);
}

void CXacDb::getBlockInfoOfFeLayer(int feature, int layer, int &firstBlock, int &blockAmount)
{
    CGnTraceScope trace(&traceGetBlockInfo);
    int isOutside;
    if (feature < 0 || (isOutside = (feature >= m_featureAmount) | (layer < 0)) || layer > 3) {
        GN_TRACE(&traceGetBlockInfo, GnError, (s_illegalLayer, feature, layer));
        firstBlock = -1;
        blockAmount = -1;
        return;
    }
    firstBlock = m_features[feature].m_layers[layer].m_firstBlock;
    blockAmount = m_features[feature].m_layers[layer].m_blockAmount;
}

void CXacDb::getFeNumberAndLayerOfBlockNumber(int block, int &feature, int &layer)
{
    CGnTraceScope trace(&traceGetFeOfBlock);
    if (block < 0 || block >= m_blockAmount) {
        GN_TRACE(&traceGetFeOfBlock, GnError, (s_illegalBlock, block));
        feature = -1;
        layer = -1;
        return;
    }
    feature = m_blockFeatures[block];
    for (layer = 0; layer < SXacFeature::LayerAmount; layer++) {
        int firstBlock;
        int blockAmount;
        getBlockInfoOfFeLayer(feature, layer, firstBlock, blockAmount);
        if (firstBlock + blockAmount > block)
            return;
    }
}

int CXacDb::getLevel3GroupOfFe(int feature)
{
    CGnTraceScope trace(&traceGetLevel3Group);
    if (feature < 0 || feature >= m_featureAmount) {
        if (!(feature >= 0 && feature < m_featureAmount))
            GN_ASSERT(&traceGetLevel3Group, GnError, 832, s_featureRange, (s_empty));
        return -1;
    }
    return m_features[feature].m_level3Group;
}

CXacDataBlockPointer CXacDb::getGlobalPlaces(int group, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetGlobalPlaces);
    if (group < 0 || group >= m_featureGroupAmount) {
        if (!(group >= 0 && group < m_featureGroupAmount))
            GN_ASSERT(&traceGetGlobalPlaces, GnError, 847, s_groupRange, (s_empty));
        return CXacDataBlockPointer();
    }
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_placesFile, m_name, group);
        CXacDataBlockLoader loader(this, fileName, 0, -1, 10, 0);
        return CXacDataBlockPointer(&m_featureGroups[group].m_places, &loader, m_heap, 0);
    }
    return CXacDataBlockPointer(&m_featureGroups[group].m_places);
}

CXacDataBlockPointer CXacDb::getGlobalPoi(int group, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetGlobalPoi);
    if (group < 0 || group >= m_featureGroupAmount) {
        if (!(group >= 0 && group < m_featureGroupAmount))
            GN_ASSERT(&traceGetGlobalPoi, GnError, 874, s_groupRange, (s_empty));
        return CXacDataBlockPointer();
    }
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_poiFile, m_name, group);
        CXacDataBlockLoader loader(this, fileName, 0, -1, 11, 0);
        return CXacDataBlockPointer(&m_featureGroups[group].m_places, &loader, m_heap, 0);
    }
    return CXacDataBlockPointer(&m_featureGroups[group].m_places);
}

CXacDataBlockPointer CXacDb::getGlobalPostalCodes(int group, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetGlobalPostalCodes);
    if (group < 0 || group >= m_featureGroupAmount) {
        if (!(group >= 0 && group < m_featureGroupAmount))
            GN_ASSERT(&traceGetGlobalPostalCodes, GnError, 901, s_groupRange, (s_empty));
        return CXacDataBlockPointer();
    }
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_postalCodesFile, m_name, group);
        CXacDataBlockLoader loader(this, fileName, 0, -1, 12, 0);
        return CXacDataBlockPointer(&m_featureGroups[group].m_postalCodes, &loader, m_heap, 0);
    }
    return CXacDataBlockPointer(&m_featureGroups[group].m_postalCodes);
}

CXacDataBlockPointer CXacDb::getGlobalBlock(int group, int layer, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetGlobalBlock);
    layer -= 2;
    if (!(layer >= 0 && layer < 2)) {
        GN_ASSERT(&traceGetGlobalBlock, GnError, 928, s_layerRange, (s_empty));
        return CXacDataBlockPointer();
    }
    if (group < 0 || group >= m_level3GroupAmount) {
        if (!(group >= 0 && group < m_level3GroupAmount))
            GN_ASSERT(&traceGetGlobalBlock, GnError, 933, s_level3GroupRange, (s_empty));
        return CXacDataBlockPointer();
    }
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_blockFile, m_name, group, layer + 3);
        CXacDataBlockLoader loader(this, fileName, 0, -1, XacMultiBlockNames, m_level3Groups[group].m_featureAmount);
        return CXacDataBlockPointer(&m_level3Groups[group].m_layers[layer].m_blocks, &loader, m_heap, 0);
    }
    return CXacDataBlockPointer(&m_level3Groups[group].m_layers[layer].m_blocks);
}

CXacDataBlockPointer CXacDb::getGlobalLevel1(int group, int layer, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetGlobalLevel1);
    if (group < 0 || group >= m_level3GroupAmount) {
        if (!(group >= 0 && group < m_featureGroupAmount))
            GN_ASSERT(&traceGetGlobalLevel1, GnError, 966, s_groupRange, (s_empty));
        return CXacDataBlockPointer();
    }
    int index = layer;
    index -= 2;
    if (!(index >= 0 && index < 2)) {
        GN_ASSERT(&traceGetGlobalLevel1, GnError, 971, s_layerRange, (s_empty));
        return CXacDataBlockPointer();
    }
    if (loadAndWait) {
        char fileName[MaximumPathSize];
        sprintf(fileName, s_level1File, m_name, group, index + 3);
        CXacDataBlockLoader loader(this, fileName, 0, -1, XacMultiLayer1, m_level3Groups[group].m_featureAmount);
        return CXacDataBlockPointer(&m_level3Groups[group].m_layers[index].m_level1, &loader, m_heap, 0);
    }
    return CXacDataBlockPointer(&m_level3Groups[group].m_layers[index].m_level1);
}

CXacLayerGroupPointer CXacDb::getLayerGroup(int group, int layer, Bool loadAndWait)
{
    CGnTraceScope trace(&traceGetLayerGroup);
    if (group < 0 || group >= m_level3GroupAmount) {
        if (!(group >= 0 && group < m_featureGroupAmount))
            GN_ASSERT(&traceGetLayerGroup, GnError, 1004, s_groupRange, (s_empty));
        return CXacLayerGroupPointer();
    }
    if (!(layer >= 2 && layer < 4)) {
        GN_ASSERT(&traceGetLayerGroup, GnError, 1009, s_layerRange, (s_empty));
        return CXacLayerGroupPointer();
    }
    if (loadAndWait) {
        CXacLayerGroupLoader loader(this, layer, group, m_level3Groups[group].m_featureAmount);
        CXacLayerGroupPointer pointer(&m_level3Groups[group].m_layers[layer - 2].m_layerGroup, &loader, m_heap, 0);
        if (pointer.isValid()) {
            if (pointer.get()->getFeatureAmount())
                return pointer;
            m_hasLayerGroups = false;
        }
        return CXacLayerGroupPointer();
    }
    return CXacLayerGroupPointer(&m_level3Groups[group].m_layers[layer - 2].m_layerGroup);
}
