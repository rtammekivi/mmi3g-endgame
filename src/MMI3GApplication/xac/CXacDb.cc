/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN13CXacFePointerC1Ev=0x08cf17b0 _ZN21CXacLayerGroupPointerC1Ev=0x08cf17d0 _ZN22CHeapObjectPointerBaseD2Ev=0x08cc48ec sprintf=0x0804bf58 __udivsi3_i4=0x0804a33c */
#include "CXacFe.h"

extern "C" int sprintf(char *text, const char *format, ...);
unsigned greatestCommonDivisor(unsigned first, unsigned second) __asm__("FUN_08cf180c");

extern const CGnTraceContext traceRecovery __asm__("d_0982ca7c");
extern const CGnTraceContext traceLoadObject __asm__("d_0982cb00");
extern const char s_empty[] __asm__("s_0982c06c");
extern const char s_startRecovery[] __asm__("s_0982c20c");
extern const char s_isPointerOfFeature[] __asm__("s_0982c7e4");
extern const char s_description[] __asm__("s_0982c7fc");

unsigned greatestCommonDivisor(unsigned first, unsigned second)
{
next:
    if (!second)
        return first;
    unsigned remainder = first % second;
    first = second;
    second = remainder;
    goto next;
}

Bool CXacDb::recoverPointers(int offset)
{
    CGnTraceScope trace(&traceRecovery);
    GN_TRACE(&traceRecovery, GnStatus, (s_startRecovery, this, m_size));
    int i;
    for (i = 0; i < m_featureAmount; i++) {
        if (!m_features[i].m_pointer.recover(offset))
            return false;
        CXacFe *feature = static_cast<CXacFe *>(m_features[i].m_pointer.getObject());
        if (feature && !feature->recoverPointers(offset))
            return false;
    }
    for (i = 0; i < m_featureGroupAmount; i++) {
        if (!m_featureGroups[i].m_places.recover(offset))
            return false;
        if (!m_featureGroups[i].m_postalCodes.recover(offset))
            return false;
        if (!m_featureGroups[i].m_poi.recover(offset))
            return false;
    }
    for (i = 0; i < m_level3GroupAmount; i++) {
        if (!m_level3Groups[i].m_layers[0].m_blocks.recover(offset))
            return false;
        if (!m_level3Groups[i].m_layers[0].m_level1.recover(offset))
            return false;
        if (!m_level3Groups[i].m_layers[0].m_layerGroup.recover(offset))
            return false;
        CXacLayerGroup *second = static_cast<CXacLayerGroup *>(m_level3Groups[i].m_layers[0].m_layerGroup.m_object);
        if (second && !second->recoverPointers(offset))
            return false;
        if (!m_level3Groups[i].m_layers[1].m_blocks.recover(offset))
            return false;
        if (!m_level3Groups[i].m_layers[1].m_level1.recover(offset))
            return false;
        if (!m_level3Groups[i].m_layers[1].m_layerGroup.recover(offset))
            return false;
        CXacLayerGroup *third = static_cast<CXacLayerGroup *>(m_level3Groups[i].m_layers[1].m_layerGroup.m_object);
        if (third && !third->recoverPointers(offset))
            return false;
    }
    m_time = getHeapTime();
    return true;
}

void CXacDb::destroyPointers()
{
    UInt16 i;
    for (i = 0; i < m_featureAmount; i++) {
        CXacFePointer feature = getFe(i, false);
        if (feature.isValid()) {
            feature.get()->resetPointers();
            feature = CXacFePointer();
        }
        m_features[i].m_pointer.destroy();
    }
    for (i = 0; i < m_featureGroupAmount; i++) {
        m_featureGroups[i].m_places.destroy();
        m_featureGroups[i].m_poi.destroy();
        m_featureGroups[i].m_postalCodes.destroy();
    }
    for (i = 0; i < m_level3GroupAmount; i++) {
        m_level3Groups[i].m_layers[0].m_blocks.destroy();
        m_level3Groups[i].m_layers[0].m_level1.destroy();
        CXacLayerGroupPointer layerGroup = getLayerGroup(i, 2, false);
        if (layerGroup.isValid()) {
            layerGroup.get()->resetPointers();
            layerGroup = CXacLayerGroupPointer();
        }
        m_level3Groups[i].m_layers[0].m_layerGroup.destroy();
        m_level3Groups[i].m_layers[1].m_blocks.destroy();
        m_level3Groups[i].m_layers[1].m_level1.destroy();
        layerGroup = getLayerGroup(i, 3, false);
        if (layerGroup.isValid()) {
            layerGroup.get()->resetPointers();
            layerGroup = CXacLayerGroupPointer();
        }
        m_level3Groups[i].m_layers[1].m_layerGroup.destroy();
    }
}

Bool CXacDb::loadObject(CHeapObjectBasePointer *pointer, int feature)
{
    CGnTraceScope trace(&traceLoadObject);
    Bool isLoaded = false;
    GN_DISABLED_TRACE(&traceLoadObject);
    if (feature < 0 || feature >= m_featureAmount)
        return false;
    SXacFeature &entry = m_features[feature];
    if (&entry.m_pointer != pointer)
        GN_ASSERT(&traceLoadObject, GnError, 1093, s_isPointerOfFeature, (s_empty));
    if (CXacFe::create(this, &entry, m_name, m_sections[1] + feature * m_featureEntrySize + 24,
                       m_featureEntrySize)) {
        isLoaded = pointer->waitForLoading(m_heap);
        pointer->lock();
    }
    return isLoaded;
}

inline CHeapObject *getObject(const CHeapObjectBasePointer &pointer)
{
    return pointer.m_object;
}

Bool CXacDb::checkIsFree()
{
    if (m_references || m_time == -1)
        return false;
    unsigned short i;
    for (i = 0; i < m_featureAmount; i++) {
        if (getObject(m_features[i].m_pointer) && !getObject(m_features[i].m_pointer)->isFree())
            return false;
    }
    for (i = 0; i < m_featureGroupAmount; i++) {
        if (getObject(m_featureGroups[i].m_places) && !getObject(m_featureGroups[i].m_places)->isFree())
            return false;
        if (getObject(m_featureGroups[i].m_poi) && !getObject(m_featureGroups[i].m_poi)->isFree())
            return false;
        if (getObject(m_featureGroups[i].m_postalCodes) && !getObject(m_featureGroups[i].m_postalCodes)->isFree())
            return false;
    }
    for (i = 0; i < m_level3GroupAmount; i++) {
        if (getObject(m_level3Groups[i].m_layers[0].m_blocks) && !getObject(m_level3Groups[i].m_layers[0].m_blocks)->isFree())
            return false;
        if (getObject(m_level3Groups[i].m_layers[0].m_level1) && !getObject(m_level3Groups[i].m_layers[0].m_level1)->isFree())
            return false;
        if (getObject(m_level3Groups[i].m_layers[1].m_blocks) && !getObject(m_level3Groups[i].m_layers[1].m_blocks)->isFree())
            return false;
        if (getObject(m_level3Groups[i].m_layers[1].m_level1) && !getObject(m_level3Groups[i].m_layers[1].m_level1)->isFree())
            return false;
    }
    return true;
}

void CXacDb::describe(char *description)
{
    sprintf(description, s_description, m_featureAmount, m_blockAmount, m_featureGroupAmount, m_level3GroupAmount);
}
