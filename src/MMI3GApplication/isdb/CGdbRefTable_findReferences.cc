/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: _ZN14CBlockIteratorC1EPKvj=0x080b625e _ZN11CGdbLineRefC1Ev=0x08cadd54 */
#include "CGdbRefTable.h"
#include "CBlockIterator.h"
#include "CGdbLineRef.h"
#include "CGdbRefFinder.h"

static inline int isNull(const void *pointer)
{
    return pointer == 0;
}

static inline void readTileId(CBlockIterator &iterator, unsigned char description, int &tileId)
{
    int delta;

    switch (description & 0xc0) {
    case 0x40:
        delta = (signed char)iterator.readUInt8();
        tileId = (tileId & 0xffff0000) | (unsigned short)(tileId + delta * 2);
        break;
    case 0x80: {
        delta = (signed char)iterator.readUInt8();
        unsigned short x = tileId;
        tileId &= 0xffff0000;
        tileId += delta << 17;
        tileId |= x;
        break;
    }
    case 0xc0:
        tileId = iterator.readUInt32();
        break;
    }
}

int CGdbRefTable::findReferences(short level, unsigned twid, CGdbLineRef *references, int maximumReferences,
                                 CGdbMissingBlocks *missingBlocks)
{
    enum { DirectionVersion = 33 };

    if (isNull(m_data) | isNull(references))
        return 0;
    if (level >= m_levelAmount || !m_offsets[level])
        return 0;
    if (missingBlocks) {
        int amount = missingBlocks->find(twid, level, references, maximumReferences);
        if (amount >= 0)
            return amount;
        if (amount == CGdbMissingBlocks::NotFound)
            missingBlocks = 0;
        else if (!missingBlocks->beginBlock(twid >> 16, level, amount == CGdbMissingBlocks::NotComplete))
            missingBlocks = 0;
    }
    CBlockIterator iterator(m_data + m_offsets[level], 0);
    int twidAmount = (short)iterator.readUInt16();
    if (twidAmount == 0) {
        if (missingBlocks)
            missingBlocks->endBlock();
        return 0;
    }
    unsigned wanted = twid & 0xfffe;
    unsigned current = 0x80000000;
    int tileId = -1;
    int element = 0x80000000;
    const unsigned char *lastData = 0;
    int lastTileId = -1;
    int lastElement = 0x80000000;
    unsigned char flags = 0;
    int repeat = 0;
    int amount = -1;
    int result = 0;
    for (int count = twidAmount; count > 0; count--) {
        bool isRepeated = false;
        if (repeat <= 0) {
            flags = iterator.readUInt8();
        } else {
            isRepeated = true;
            repeat--;
        }
        if (flags & 0x80)
            current += iterator.readUInt8();
        else
            current = iterator.readUInt24();
        bool isLink = false;
        if (m_formatVersion > DirectionVersion && (flags >> 6 & 1))
            isLink = true;
        if (m_formatVersion <= DirectionVersion) {
            amount = flags & 63;
            if (amount == 63) {
                amount = iterator.readUInt8();
                if (amount == 255)
                    amount = iterator.readUInt16();
            }
        } else {
            int number = flags & 7;
            if (isLink) {
                if (!isRepeated)
                    repeat = number - 1;
            } else {
                amount = number;
                if (amount == 7) {
                    amount = iterator.readUInt8();
                    if (amount == 255)
                        amount = iterator.readUInt16();
                }
            }
        }
        if (missingBlocks) {
            missingBlocks->addTwid(current);
            if (isLink)
                missingBlocks->addLink();
        }
        bool isWanted = current == wanted;
        if (isWanted || (missingBlocks && !isLink)) {
            const unsigned char *resume = 0;
            if (isLink) {
                resume = iterator.getData();
                if (lastData)
                    iterator.set(lastData, 0);
                tileId = lastTileId;
                element = lastElement;
            } else {
                lastData = iterator.getData();
                lastTileId = tileId;
                lastElement = element;
            }
            const unsigned char *directions = iterator.getData();
            if (amount > 3 && m_formatVersion > DirectionVersion)
                iterator.advance((amount + 4) >> 3);
            for (int index = 0; index < amount; index++) {
                unsigned char description = iterator.readUInt8();
                int firstPoint = 0;
                int lastPoint = 0;
                int direction = 0;
                int isCountUnknown = 0;
                readTileId(iterator, description, tileId);
                if (m_formatVersion == DirectionVersion) {
                    direction = description >> 5 & 1;
                    if (description >> 4 & 1)
                        element += iterator.readChar();
                    else
                        element = iterator.readUInt16();
                } else {
                    switch (description & 0x38) {
                    case 0x20:
                        element = iterator.readUInt16();
                        break;
                    case 0x28:
                        element += iterator.readChar();
                        break;
                    case 0x30:
                        element -= 2;
                        break;
                    case 0x38:
                        element -= 1;
                        break;
                    default:
                        element += description >> 3 & 3;
                        break;
                    }
                }
                switch (description & 7) {
                case 0:
                    firstPoint = 0;
                    lastPoint = -1;
                    isCountUnknown = 1;
                    break;
                case 1:
                    firstPoint = 0;
                    lastPoint = iterator.readUInt8();
                    isCountUnknown = 0;
                    break;
                case 2:
                    firstPoint = iterator.readUInt8();
                    lastPoint = -1;
                    isCountUnknown = 1;
                    break;
                case 3: {
                    int points = iterator.readUInt8();
                    firstPoint = points & 15;
                    lastPoint = points >> 4;
                    isCountUnknown = 0;
                    break;
                }
                case 4:
                    firstPoint = iterator.readUInt8();
                    lastPoint = iterator.readUInt8();
                    isCountUnknown = 0;
                    break;
                case 5:
                    firstPoint = iterator.readUInt16();
                    lastPoint = iterator.readUInt16();
                    isCountUnknown = 0;
                    if (lastPoint == 0) {
                        isCountUnknown = 1;
                        lastPoint = -1;
                    }
                    break;
                case 6:
                    firstPoint = iterator.readUInt8();
                    lastPoint = firstPoint + 1;
                    isCountUnknown = 0;
                    break;
                case 7:
                    firstPoint = iterator.readUInt16();
                    lastPoint = firstPoint + 1;
                    isCountUnknown = 0;
                    break;
                }
                if (m_formatVersion > DirectionVersion) {
                    if (index <= 2)
                        direction = flags >> (index + 3) & 1;
                    else
                        direction = directions[(index - 3) >> 3] >> ((index - 3) & 7) & 1;
                }
                CGdbLineRef unused;
                CGdbLineRef *reference;
                if (isWanted && index < maximumReferences)
                    reference = &references[index];
                else
                    reference = &unused;
                reference->clear();
                reference->setGdbLineReference(tileId, element, firstPoint, lastPoint);
                reference->setCountUnknown(isCountUnknown);
                if (!m_isExternal)
                    reference->clearDirection();
                else
                    reference->setDirection(direction);
                if (missingBlocks && !isLink)
                    missingBlocks->addReference(*reference);
            }
            if (isWanted) {
                result = amount;
                if (!missingBlocks)
                    return amount;
            }
            if (resume)
                iterator.set(resume, 0);
        } else if (!isLink) {
            lastData = iterator.getData();
            lastTileId = tileId;
            lastElement = element;
            if (amount > 3 && m_formatVersion > DirectionVersion)
                iterator.advance((amount + 4) >> 3);
            for (int index = 0; index < amount; index++) {
                unsigned char description = iterator.readUInt8();
                readTileId(iterator, description, tileId);
                if (m_formatVersion == DirectionVersion) {
                    if (description >> 4 & 1)
                        element += iterator.readChar();
                    else
                        element = iterator.readUInt16();
                } else {
                    switch (description & 0x38) {
                    case 0x20:
                        element = iterator.readUInt16();
                        break;
                    case 0x28:
                        element += iterator.readChar();
                        break;
                    case 0x30:
                        element -= 2;
                        break;
                    case 0x38:
                        element -= 1;
                        break;
                    default:
                        element += description >> 3 & 3;
                        break;
                    }
                }
                switch (description & 7) {
                case 1:
                    iterator.advance(1);
                    break;
                case 2:
                    iterator.advance(1);
                    break;
                case 3:
                    iterator.advance(1);
                    break;
                case 4:
                    iterator.advance(2);
                    break;
                case 5:
                    iterator.advance(4);
                    break;
                case 6:
                    iterator.advance(1);
                    break;
                case 7:
                    iterator.advance(2);
                    break;
                }
            }
        }
    }
    if (missingBlocks)
        missingBlocks->endBlock();
    return result;
}
