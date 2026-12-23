/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: */
#include "CAtlasSceneryAccessor.h"

extern const CGnTraceContext traceCreateObjectIterator __asm__("d_099f285c");
extern const CGnTraceContext traceCreatePlacementIterator __asm__("d_099f2868");
extern const CGnTraceContext traceCreateGroupIterator __asm__("d_099f2874");
extern const char s_status[] __asm__("s_099f271c");
extern const char s_canNotCreateIterator[] __asm__("s_099f2724");

void CAtlasSceneryAccessor::getModel(unsigned index, SAtlasModelHeader &header) const
{
    CAtlasSceneryPointer model;
    model.assign(m_container, &SAtlasSceneryContainer::m_modelTable, index);
    header.m_key = model.readLong(&SAtlasSceneryContainer::m_modelKey);
    unsigned char format = model.readByte(&SAtlasSceneryContainer::m_modelFormat);
    if (static_cast<signed char>(format) < 0) {
        int type = format & 127;
        header.m_format = type;
        if (type <= 8)
            header.m_type = 32;
        else
            header.m_type = 4;
    } else if (format == 32) {
        header.m_format = format;
        header.m_type = 0;
    } else if (format == 4) {
        header.m_format = format;
        header.m_type = 0;
    } else {
        header.m_format = 0;
        header.m_type = 0;
    }
}

unsigned CAtlasSceneryAccessor::getObjectCount(unsigned index) const
{
    CAtlasSceneryPointer model;
    model.assign(m_container, &SAtlasSceneryContainer::m_modelTable, index);
    return model.readInt(model.m_container->m_lookup.m_count);
}

unsigned CAtlasSceneryAccessor::getObjectIndex(unsigned index, unsigned object) const
{
    CAtlasSceneryPointer model;
    CAtlasSceneryPointer element(0, 0);
    CAtlasSceneryPointer item(0, 0);
    model.assign(m_container, &SAtlasSceneryContainer::m_modelTable, index);
    unsigned number = model.readIndex(model.m_container->m_lookup, object);
    element = item = CAtlasSceneryPointer(model.m_container, &SAtlasSceneryContainer::m_elementTable, number);
    return number;
}

bool CAtlasSceneryAccessor::createObjectIterator(unsigned index, unsigned object, int,
                                                 CAtlasSceneryIterator *&iterator) const
{
    CAtlasSceneryPointer model;
    CAtlasSceneryPointer element(0, 0);
    CAtlasSceneryPointer item(0, 0);
    CAtlasSceneryPointer source(0, 0);
    CAtlasSceneryPointer scenery(0, 0);
    model.assign(m_container, &SAtlasSceneryContainer::m_modelTable, index);
    element = item = CAtlasSceneryPointer(model.m_container, &SAtlasSceneryContainer::m_elementTable,
                                          model.readIndex(model.m_container->m_lookup, object));
    scenery = source = CAtlasSceneryPointer(item.m_container, &SAtlasSceneryContainer::m_elementTable,
                                            item.readInt(&SAtlasSceneryContainer::m_modelIndex));
    bool status = CAtlasSceneryIterator::create(m_container, m_level, scenery, iterator);
    if (!status) {
        GN_LIGHT_ASSERT(status, &traceCreateObjectIterator, GnError, 716, s_status, (s_canNotCreateIterator));
        return false;
    }
    return true;
}

void CAtlasSceneryAccessor::getPlacementFlags(unsigned index, unsigned char &flags) const
{
    CAtlasSceneryPointer placement;
    placement.assign(m_container, &SAtlasSceneryContainer::m_placementTable, index);
    flags = placement.readByte(&SAtlasSceneryContainer::m_placementFlags);
}

bool CAtlasSceneryAccessor::createPlacementIterator(unsigned index, int, CAtlasSceneryIterator *&iterator) const
{
    CGnTraceScope trace(&traceCreatePlacementIterator);
    CAtlasSceneryPointer entry;
    CAtlasSceneryPointer element(0, 0);
    CAtlasSceneryPointer scenery(0, 0);
    entry.assign(m_container, &SAtlasSceneryContainer::m_placementTable, index);
    scenery = element = CAtlasSceneryPointer(entry.m_container, &SAtlasSceneryContainer::m_elementTable,
                                             entry.readInt(&SAtlasSceneryContainer::m_modelIndex));
    if (!CAtlasSceneryIterator::create(m_container, m_level, scenery, iterator)) {
        GN_ASSERT(&traceCreatePlacementIterator, GnError, 774, s_status, (s_canNotCreateIterator));
        return false;
    }
    return true;
}

void CAtlasSceneryAccessor::getGroup(unsigned index, SAtlasGroupHeader &header) const
{
    CAtlasSceneryPointer group;
    group.assign(m_container, &SAtlasSceneryContainer::m_groupTable, index);
    header.m_type = 4;
    header.m_count = group.readInt(&SAtlasSceneryContainer::m_groupCount);
}

bool CAtlasSceneryAccessor::createGroupIterator(unsigned index, int, CAtlasSceneryIterator *&iterator) const
{
    CGnTraceScope trace(&traceCreateGroupIterator);
    CAtlasSceneryPointer entry;
    CAtlasSceneryPointer element(0, 0);
    CAtlasSceneryPointer scenery(0, 0);
    entry.assign(m_container, &SAtlasSceneryContainer::m_groupTable, index);
    scenery = element = CAtlasSceneryPointer(entry.m_container, &SAtlasSceneryContainer::m_elementTable,
                                             entry.readInt(&SAtlasSceneryContainer::m_modelIndex));
    if (!CAtlasSceneryIterator::create(m_container, m_level, scenery, iterator)) {
        GN_ASSERT(&traceCreateGroupIterator, GnError, 833, s_status, (s_canNotCreateIterator));
        return false;
    }
    return true;
}
