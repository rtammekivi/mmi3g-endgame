/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 memcpy=0x08049910 labs=0x08049574 */
#include "CLwtPoiDatabase.h"

extern "C" long labs(long value);

static inline const CLwtTileArea *getTileArea(const CISLitDatabaseIterator *iterator)
{
    return (const CLwtTileArea *)&iterator->m_tileArea;
}

static inline const CLwtTileArea *getPoiArea(const CISLitDatabaseIterator *iterator)
{
    return (const CLwtTileArea *)&iterator->m_poiArea;
}

int CLwtPoiDatabase::openTile(int x, int y, int isFirst, CLwtTileArea *const area)
{
    if (!isNullLocation(&m_tileLocation) && m_tileArea.contains(x, y)) {
        int isOpen = 0;
        if (m_iterator.position(&m_tileLocation, 0, 0) && m_iterator.m_recordType == RecordTile)
            isOpen = 1;
        *area = m_tileArea;
        return isOpen;
    }
    if (!m_iterator.position(&m_tree, 0, 0) || m_iterator.m_recordType != RecordTypeTree || m_iterator.getTileStart().m_block < 0)
        return 0;
    m_level = m_iterator.m_priority;
    CISLitLocation location = m_iterator.getTileStart();
    if (!m_iterator.position(&location, 0, 0))
        return 0;
    for (int depth = 0; depth <= MaximumDepth; depth++) {
        if (m_iterator.m_recordType == RecordTreeNode) {
            if (!depth) {
                m_bounds.m_left = getTileArea(&m_iterator)->m_left;
                m_bounds.m_right = getPoiArea(&m_iterator)->m_right;
                m_bounds.m_bottom = getTileArea(&m_iterator)->m_bottom;
                m_bounds.m_top = getPoiArea(&m_iterator)->m_top;
            }
            CISLitLocation next;
            const CLwtTileArea *first = getTileArea(&m_iterator);
            if (first->contains(x, y)) {
                next = m_iterator.getTileStart();
                *area = *first;
            } else if (getPoiArea(&m_iterator)->contains(x, y)) {
                next = m_iterator.getTileEnd();
                *area = *getPoiArea(&m_iterator);
            } else if (isFirst) {
                const CLwtTileArea *second = getPoiArea(&m_iterator);
                int firstX = (first->m_left + first->m_right) / 2;
                int firstY = (first->m_bottom + first->m_top) / 2;
                int secondX = (second->m_left + second->m_right) / 2;
                int secondY = (second->m_bottom + second->m_top) / 2;
                int firstDistance = labs(x - firstX) + labs(y - firstY);
                int secondDistance = labs(x - secondX) + labs(y - secondY);
                if (firstDistance < secondDistance) {
                    next = m_iterator.getTileStart();
                    *area = *first;
                } else {
                    next = m_iterator.getTileEnd();
                    *area = *second;
                }
            } else {
                return 0;
            }
            if (!m_iterator.position(&next, 0, 0))
                return 0;
        } else if (m_iterator.m_recordType == RecordTile) {
            m_tileLocation = m_iterator.getLocation();
            m_tileArea = *area;
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}
