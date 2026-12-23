/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
#include "dbmDatabase.h"
#include "dbmTrace.h"

enum { ALL_BLOCKS = 1, BLOCK_RANGE = 2, MAX_STEPS = 10000, DATA_BLOCK_COUNT = 16 };

struct SFeBlocks {
    char m_unknown0[104];
    SMemoryBlock m_blocks[9];
    int m_unknown392[2];
};

extern const char s_illegalKind[] __asm__("s_0989ce5c");
extern const char s_noStep[] __asm__("s_0989ced8");
extern const char s_illegalIndexes[] __asm__("s_0989cf60");
extern const char s_illegalFe[] __asm__("s_0989cfe8");
extern const char s_illegalIndex[] __asm__("s_0989d06c");
extern const char s_loopDetected[] __asm__("s_0989d0ec");
extern const char s_illegalBlock[] __asm__("s_0989d168");
extern const char s_noTail[] __asm__("s_0989d1f0");
extern const char s_tailNotLast[] __asm__("s_0989d26c");

SMemoryBlock *firstGroupBlock(int index) __asm__("FUN_08eaaa30");
SMemoryBlock *secondGroupBlock(int index) __asm__("FUN_08eaa9c4");
SMemoryBlock *thirdGroupBlock(int index) __asm__("FUN_08eaa958");

SMemoryBlock *nextBlock(SBlockIterator *iterator)
{
    if (!iterator) {
        dbmTrace(&traceNavError, s_noStep, -1, 266);
        return 0;
    }
    SMemoryBlock *block;
    SMemoryBlock *entry;
restart:
    switch (iterator->m_kind) {
    case ALL_BLOCKS:
        short fe = iterator->m_index;
        short part = iterator->m_unknown4;
        if (fe < 0) {
            switch (iterator->m_unknown6) {
            case 0:
                switch (++iterator->m_unknown8) {
                case 1:
                    return &s_dbmData->m_firstBlock;
                case 2:
                    return &s_dbmData->m_lastBlock;
                case 3:
                    return &s_dbmData->m_layerBlock;
                case 4:
                    return &s_dbmData->m_feBlock;
                case 5:
                    return &s_dbmData->m_walkBlock;
                case 6:
                    return &s_dbmData->m_unknown14472[0];
                case 7:
                    return &s_dbmData->m_unknown14472[1];
                case 8:
                    return &s_dbmData->m_unknown14472[2];
                case 9:
                    return &s_dbmData->m_unknown14472[3];
                case 10:
                    return &s_dbmData->m_unknown14472[4];
                case 11:
                    if (&s_dbmData->m_unknown15176[1])
                        return &s_dbmData->m_unknown15176[1];
                    iterator->m_unknown8++;
                case 12:
                    if (&s_dbmData->m_unknown15176[2])
                        return &s_dbmData->m_unknown15176[2];
                    iterator->m_unknown8++;
                case 13:
                    iterator->m_unknown8++;
                case 14:
                    iterator->m_unknown8++;
                case 15:
                    if (&s_dbmData->m_unknown14344[1])
                        return &s_dbmData->m_unknown14344[1];
                    iterator->m_unknown8++;
                case 16:
                    iterator->m_unknown6++;
                    iterator->m_unknown8 = 0;
                    return &s_dbmData->m_temporaryBlock;
                default:
                    dbmTrace(&traceNavError, s_illegalIndexes, -1, 368, iterator->m_unknown6, iterator->m_unknown6);
                    return 0;
                }
            case 1:
                switch (++iterator->m_unknown8) {
                case 1:
                    return &s_dbmHeader->m_unknown176;
                case 2:
                    return &s_dbmHeader->m_unknown208;
                case 3:
                    return &s_dbmHeader->m_unknown368;
                case 4:
                    return &s_dbmHeader->m_unknown564;
                case 5:
                    if (&s_dbmHeader->m_unknown596)
                        return &s_dbmHeader->m_unknown596;
                    iterator->m_unknown8++;
                case 6:
                    return &s_dbmHeader->m_unknown628;
                case 7:
                    return &s_dbmHeader->m_unknown660;
                case 8:
                    return &s_dbmHeader->m_unknown692;
                case 9:
                    return &s_dbmHeader->m_unknown724;
                case 10:
                    iterator->m_unknown8++;
                case 11:
                    if (&s_dbmHeader->m_unknown14012)
                        return &s_dbmHeader->m_unknown14012;
                    iterator->m_unknown8++;
                case 12:
                    if (&s_dbmHeader->m_unknown14044)
                        return &s_dbmHeader->m_unknown14044;
                    iterator->m_unknown8++;
                case 13:
                    iterator->m_unknown8++;
                case 14:
                    if (&s_dbmHeader->m_unknown400)
                        return &s_dbmHeader->m_unknown400;
                    iterator->m_unknown8++;
                case 15:
                    iterator->m_unknown8++;
                case 16:
                    return &s_dbmHeader->m_unknown1140;
                case 17:
                    if (&s_dbmHeader->m_unknown756)
                        return &s_dbmHeader->m_unknown756;
                    iterator->m_unknown8++;
                case 18:
                    if (&s_dbmHeader->m_unknown788)
                        return &s_dbmHeader->m_unknown788;
                    iterator->m_unknown8++;
                case 19:
                    if (&s_dbmHeader->m_unknown820)
                        return &s_dbmHeader->m_unknown820;
                    iterator->m_unknown8++;
                case 20:
                    if (&s_dbmHeader->m_unknown852)
                        return &s_dbmHeader->m_unknown852;
                    iterator->m_unknown8++;
                case 21:
                    if (&s_dbmHeader->m_unicodeBlocks[0])
                        return &s_dbmHeader->m_unicodeBlocks[0];
                    iterator->m_unknown8++;
                case 22:
                    if (&s_dbmHeader->m_unicodeBlocks[1])
                        return &s_dbmHeader->m_unicodeBlocks[1];
                    iterator->m_unknown8++;
                case 23:
                    if (&s_dbmHeader->m_unicodeBlocks[2])
                        return &s_dbmHeader->m_unicodeBlocks[2];
                    iterator->m_unknown8++;
                case 24:
                    if (&s_dbmHeader->m_unicodeBlocks[3])
                        return &s_dbmHeader->m_unicodeBlocks[3];
                    iterator->m_unknown8++;
                case 25:
                    return &s_dbmHeader->m_unknown14076;
                case 26:
                    iterator->m_unknown6++;
                    iterator->m_unknown8 = 0;
                    return &s_dbmHeader->m_unknown1172;
                default:
                    dbmTrace(&traceNavError, s_illegalIndexes, -1, 439, iterator->m_unknown6, iterator->m_unknown6);
                    return 0;
                }
            case 2:
                iterator->m_unknown6++;
            case 3:
                entry = &s_dbmHeader->m_fonts[iterator->m_unknown8].m_table;
                if (iterator->m_unknown8 < FONT_COUNT - 1) {
                    iterator->m_unknown8++;
                } else {
                    iterator->m_unknown6++;
                    iterator->m_unknown8 = 0;
                }
                return entry;
            case 4:
                entry = &s_dbmHeader->m_fonts[iterator->m_unknown8].m_index;
                if (iterator->m_unknown8 < FONT_COUNT - 1) {
                    iterator->m_unknown8++;
                } else {
                    iterator->m_unknown6++;
                    iterator->m_unknown8 = 0;
                }
                return entry;
            case 5:
                if (iterator->m_unknown8 < FONT_COUNT && &s_dbmHeader->m_fonts[iterator->m_unknown8].m_data) {
                    iterator->m_unknown8++;
                    return iterator->m_unknown8 - 1 < FONT_COUNT
                        ? &s_dbmHeader->m_fonts[iterator->m_unknown8 - 1].m_data : 0;
                }
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 6:
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 7:
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 8:
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 9:
                if (firstGroupBlock(iterator->m_unknown8)) {
                    iterator->m_unknown8++;
                    return firstGroupBlock(iterator->m_unknown8 - 1);
                }
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 10:
                if (secondGroupBlock(iterator->m_unknown8)) {
                    iterator->m_unknown8++;
                    return secondGroupBlock(iterator->m_unknown8 - 1);
                }
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 11:
                if (thirdGroupBlock(iterator->m_unknown8)) {
                    iterator->m_unknown8++;
                    return thirdGroupBlock(iterator->m_unknown8 - 1);
                }
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 12:
                if (iterator->m_unknown8 < TMC_BLOCK_COUNT && &s_dbmHeader->m_tmcTables[iterator->m_unknown8]) {
                    iterator->m_unknown8++;
                    return iterator->m_unknown8 - 1 < TMC_BLOCK_COUNT
                        ? &s_dbmHeader->m_tmcTables[iterator->m_unknown8 - 1] : 0;
                }
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 13:
                if (iterator->m_unknown8 < TMC_BLOCK_COUNT && &s_dbmHeader->m_tmcRows[iterator->m_unknown8]) {
                    iterator->m_unknown8++;
                    return iterator->m_unknown8 - 1 < TMC_BLOCK_COUNT
                        ? &s_dbmHeader->m_tmcRows[iterator->m_unknown8 - 1] : 0;
                }
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 14:
                if (iterator->m_unknown8 < DATA_BLOCK_COUNT && &s_dbmData->m_unknown14472[iterator->m_unknown8 + 5]) {
                    iterator->m_unknown8++;
                    return iterator->m_unknown8 - 1 < DATA_BLOCK_COUNT
                        ? &s_dbmData->m_unknown14472[iterator->m_unknown8 + 4] : 0;
                }
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 15:
                if (iterator->m_unknown8 < LAYER_COUNT && &s_dbmHeader->m_layerBlocks[iterator->m_unknown8]) {
                    iterator->m_unknown8++;
                    return iterator->m_unknown8 - 1 < LAYER_COUNT
                        ? &s_dbmHeader->m_layerBlocks[iterator->m_unknown8 - 1] : 0;
                }
                iterator->m_unknown6++;
                iterator->m_unknown8 = 0;
            case 16:
                iterator->m_unknown6 = 0;
                iterator->m_index = 0;
                iterator->m_unknown8 = 0;
                iterator->m_unknown4 = 0;
                goto restart;
            default:
                dbmTrace(&traceNavError, s_illegalIndexes, -1, 601, iterator->m_unknown6, iterator->m_unknown6);
                return 0;
            }
        }
        if (fe >= s_dbmHeader->m_feCount || !s_dbmFes) {
            if (areBoth(fe == s_dbmHeader->m_feCount, part == 0)) {
                iterator->m_index++;
                return 0;
            }
            dbmTrace(&traceNavError, s_illegalFe, -1, 625, fe);
            return 0;
        }
        if (part == 0) {
            switch (++iterator->m_unknown6) {
            case 1:
                return &((SFeBlocks *)s_dbmFes)[fe].m_blocks[3];
            case 2:
                return &((SFeBlocks *)s_dbmFes)[fe].m_blocks[4];
            case 3:
                return &((SFeBlocks *)s_dbmFes)[fe].m_blocks[5];
            case 4:
                iterator->m_unknown6++;
            case 5:
                return &((SFeBlocks *)s_dbmFes)[fe].m_blocks[6];
            case 6:
                iterator->m_unknown6++;
            case 7:
                iterator->m_unknown6++;
            case 8:
                iterator->m_unknown6 = 0;
                iterator->m_unknown4++;
                return &((SFeBlocks *)s_dbmFes)[fe].m_blocks[7];
            default:
                dbmTrace(&traceNavError, s_illegalIndex, -1, 657, iterator->m_unknown6);
                return 0;
            }
        }
        iterator->m_unknown6++;
        switch (iterator->m_unknown6 - 1) {
        case 0:
            return &((SFeBlocks *)s_dbmFes)[fe].m_blocks[0];
        case 1:
            return &((SFeBlocks *)s_dbmFes)[fe].m_blocks[1];
        case 2:
            iterator->m_unknown6 = 0;
            iterator->m_unknown4 = 0;
            iterator->m_index++;
            return &((SFeBlocks *)s_dbmFes)[fe].m_blocks[2];
        default:
            dbmTrace(&traceNavError, s_illegalIndex, -1, 707, iterator->m_unknown6);
            return 0;
        }
    case BLOCK_RANGE:
        block = iterator->m_current;
        if (!block)
            return 0;
        if (iterator->m_unknown6 > MAX_STEPS) {
            dbmTrace(&traceNavError, s_loopDetected, -1, 742);
            return 0;
        }
        iterator->m_unknown6++;
        if ((char *)block >= iterator->m_first->m_data && (char *)block <= iterator->m_last->m_data) {
            iterator->m_current = block->m_next;
        } else {
            dbmTrace(&traceNavError, s_illegalBlock, -1, 754, block);
            iterator->m_current = 0;
        }
        if (!iterator->m_current) {
            if (block != iterator->m_last)
                dbmTrace(&traceNavError, s_noTail, -1, 763);
        } else if (block == iterator->m_last) {
            dbmTrace(&traceNavError, s_tailNotLast, -1, 770);
        }
        return block;
    default:
        dbmTrace(&traceNavError, s_illegalKind, -1, 778, iterator->m_kind);
        return 0;
    }
}
