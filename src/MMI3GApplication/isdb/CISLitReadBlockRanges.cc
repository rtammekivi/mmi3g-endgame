/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fno-builtin -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: memcpy=0x08049910 _ZN14CISLitLocationC1Ev=0x0822c3c6 */
#include "CISLitSearchPool.h"
#include "CISLitText.h"

class CISLitRootDatabase : public CISLitDatabase {
public:
    virtual int getPriority();
    virtual void setRootAccess(int isStarted) = 0;
    virtual int getRootBlocks(int maximum, int *blocks) = 0;
};

enum { RangeLimit = 25 };

static inline int isUnset(CISLitLocation location)
{
    return location.m_block < 0;
}

static inline int isUnset(int block)
{
    return block < 0;
}

static inline int isStreetType(unsigned type)
{
    return type == 3 || type == 5;
}

static inline int isSearching(int amount, int steps)
{
    return amount < RangeLimit && steps > 0;
}

int readBlockRanges(CISLitSearchPool *pool, const CISLitColumns *columns, int maximum, CISLitTypedRange *ranges, volatile int *cancelled) __asm__("FUN_08ccd420");

int readBlockRanges(CISLitSearchPool *pool, const CISLitColumns *columns, int maximum, CISLitTypedRange *ranges, volatile int *cancelled)
{
    enum { BlockAmount = 50, StepLimit = 100, RecordRoot = 1, RecordCity = 2, RecordStreet = 3 };
    int blocks[BlockAmount];

    if (!pool->m_database)
        return 0;
    if (pool->m_slots[0])
        pool->m_slots[0]->m_search.restart(columns->m_number);
    ((CISLitRootDatabase *)pool->m_database)->setRootAccess(1);
    if (!pool->prepare(columns, 1)) {
        ((CISLitRootDatabase *)pool->m_database)->setRootAccess(0);
        return 0;
    }
    int amount = 0;
    addLitRange(0, 1, 1, &amount, maximum, ranges);
    int blockAmount = ((CISLitRootDatabase *)pool->m_database)->getRootBlocks(BlockAmount, blocks);
    for (int i = 0; i < blockAmount; i++) {
        if (!addLitRange(blocks[i], 1, 1, &amount, maximum, ranges))
            return amount;
    }
    ((CISLitRootDatabase *)pool->m_database)->setRootAccess(0);
    if (cancelled && *cancelled)
        return amount;
    CISLitSearchSlot *slot = pool->getActive();
    if (slot) {
        if (isStreetType(columns->m_type) && !slot->m_search.search(0, 0))
            return 0;
        if (cancelled && *cancelled)
            return amount;
        CISLitSearch *search = &slot->m_search;
        int current = search->m_current;
        CISLitDatabaseIterator *iterator = &search->m_textIterator;
        CISLitLocation first;
        CISLitLocation next;
        int index = search->findParent(current, 5);
        if (index < 0)
            index = search->findParent(current, 4);
        if (index >= 0) {
            first = search->getEntry(index)->m_previous;
            if (!iterator->position(&first, 0, 0))
                return amount;
            if (cancelled && *cancelled)
                return amount;
            if (iterator->m_recordType == RecordStreet) {
                if (!iterator->m_categoryAmount && isUnset(iterator->getNextText()) != 1) {
                    first = iterator->getNextText();
                    if (!iterator->position(&first, 0, 0))
                        return amount;
                    if (iterator->m_recordType != RecordStreet)
                        return 0;
                }
                next = iterator->getHouseNumber();
                int start = first.m_block;
                int last = start;
                CISLitLocation end = iterator->m_previousText;
                if (isUnset(end) != 1) {
                    last = end.m_block;
                } else {
                    CISLitLocation middle = iterator->m_phone;
                    if (isUnset(middle) != 1) {
                        last = middle.m_block;
                    } else {
                        CISLitLocation begin = iterator->m_brand;
                        if (isUnset(begin) != 1)
                            last = begin.m_block;
                    }
                }
                if (last < start)
                    last = start;
                if (!addLitRange(start, last - start + 1, 1, &amount, maximum, ranges))
                    return amount;
            }
        }
        if (cancelled && *cancelled)
            return amount;
        index = search->findParent(current, 2);
        if (index >= 0) {
            CISLitLocation city = search->getEntry(index)->m_previous;
            if (!iterator->position(&city, 0, 0))
                return amount;
            if (cancelled && *cancelled)
                return amount;
            if (iterator->m_recordType == RecordCity) {
                if (!addLitRange(city.m_block, 1, 2, &amount, maximum, ranges))
                    return amount;
                int last = iterator->m_target.m_block;
                if (isUnset(last) != 1) {
                    int start = last;
                    if (start == city.m_block)
                        start++;
                    CISLitLocation end = iterator->m_firstChild;
                    if (isUnset(end) != 1) {
                        last = end.m_block;
                    } else {
                        CISLitLocation middle = iterator->m_targetText;
                        if (isUnset(middle) != 1)
                            last = middle.m_block;
                    }
                    if (last < start)
                        last = start;
                    if (!addLitRange(start, last - start + 1, 4, &amount, maximum, ranges))
                        return amount;
                }
            }
        }
        int steps = StepLimit;
        while (next.m_block >= 0 && (next.m_block != first.m_block || (unsigned short)next.m_index != (unsigned short)first.m_index) && isSearching(amount, steps)) {
            steps--;
            if (cancelled && *cancelled)
                return amount;
            if (!iterator->position(&next, 0, 0))
                return amount;
            if (iterator->m_recordType != RecordStreet)
                break;
            CISLitLocation end = iterator->m_previousText;
            if (isUnset(end) != 1) {
                int start = next.m_block;
                if (!addLitRange(start, end.m_block - start + 1, 5, &amount, maximum, ranges))
                    break;
            }
            next = iterator->getHouseNumber();
        }
        if (cancelled && *cancelled)
            return amount;
        if (iterator->seek(0, 0, 0, 0) && iterator->m_recordType == RecordRoot) {
            CISLitLocation country = iterator->m_country;
            if (isUnset(country) != 1) {
                if (addLitRange(country.m_block, 1, 7, &amount, maximum, ranges) != 1)
                    return amount;
            }
        }
    }
    return amount;
}
