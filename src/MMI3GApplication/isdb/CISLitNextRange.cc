/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 */
#include "CISLitSearch.h"

static inline int isUnset(const CISLitLocation &location) { return location.m_block < 0; }

static inline int isBefore(const CISLitLocation &first, const CISLitLocation &second)
{
    if (first.m_block == second.m_block)
        return (unsigned short)first.m_index < (unsigned short)second.m_index;
    return first.m_block < second.m_block;
}

static inline int isSame(int first, int second) { return second == first; }

static inline int isEqual(const CISLitLocation &first, const CISLitLocation &second)
{
    return first.m_block == second.m_block && isSame(first.m_index, second.m_index);
}

static inline int openNextCrossing(CISLitDatabaseIterator *iterator, const CISLitSearchEntry &entry, const CISLitSearch *search)
{
    if (!iterator->next())
        return 0;
    if (!iterator->isCrossing())
        return 0;
    if (iterator->m_textAmount)
        return 0;
    if (!isUnset(entry.m_first) && isBefore(entry.m_first, iterator->getLocation()))
        return 0;
    return !search->isCancelled();
}

int CISLitSearch::nextRange(CISLitDatabaseIterator *iterator)
{
    const CISLitSearchEntry &entry = getCurrent();
    if (iterator->parseNext(getList(), 0))
        return 1;
    if (!openNextCrossing(iterator, entry, this))
        return 0;
    if (iterator->m_recordType == CISLitIterator::RecordCrossingEnd) {
        CISLitLocation next = iterator->getParentLocation();
        if (isTreeWanted()) {
            do {
                if (!iterator->next() || !iterator->isCrossing() || iterator->m_textAmount)
                    return 0;
            } while (iterator->m_recordType == CISLitIterator::RecordCrossingEnd);
            next.reset();
        } else if (!entry.m_filter) {
            if (isCancelled() || !iterator->position(&next, 0, 0))
                return 0;
        } else {
            do {
                iterator->rewind();
                if (isCancelled() || !iterator->parseNext(getList(), 0))
                    return 0;
                next.reset();
                while (!isAccepted(iterator)) {
                    if (isCancelled())
                        return 0;
                    if (!iterator->parseNext(getList(), 0)) {
                        if (!iterator->position(&next, getList(), 0))
                            return 0;
                        if (isCancelled())
                            return 0;
                        if (!iterator->next() || !iterator->isCrossing() || iterator->m_textAmount || (!::isUnset(entry.m_first) && isBefore(entry.m_first, iterator->getLocation())))
                            return 0;
                        next = iterator->getLocation();
                        break;
                    }
                    next = iterator->getElementStart();
                }
                if (isCancelled())
                    return 0;
                CISLitLocation &position = next;
                if (position.m_block < 0) {
                    if (!iterator->next() || !iterator->isCrossing() || iterator->m_textAmount || (!::isUnset(entry.m_first) && isBefore(entry.m_first, iterator->getLocation())))
                        return 0;
                    position = iterator->getLocation();
                } else if (!iterator->position(&position, getList(), 0)) {
                    return 0;
                }
            } while (iterator->m_recordType == CISLitIterator::RecordCrossingEnd);
        }
        if (!isEqual(iterator->getLocation(), next)) {
            if (!::isUnset(next)) {
                int index = next.getIndex() - iterator->m_recordNumber - 1;
                iterator->rewind();
                while (iterator->m_index.m_element != index) {
                    if (isCancelled())
                        return 0;
                    if (!iterator->parseNext(getList(), 0))
                        return 0;
                }
            }
        }
    }
    iterator->rewind();
    return iterator->parseNext(getList(), 0);
}
