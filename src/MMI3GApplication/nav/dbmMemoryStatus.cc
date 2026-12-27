/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN15CTmcTraceStreamC1EPvPcj=0x08269228 _ZN15CTmcTraceStream5writeEPK15CTmcTraceRecord=0x08f339e8 _ZN18CNavDatabaseRecordC1EPKc=0x08f34cbc _ZN18CNavDatabaseRecordD1Ev=0x08eb7d9c */
#include "../tmc/CTmcTraceStream.h"
#include "dbmMemory.h"

class CNavDatabaseRecord : public CTmcTraceRecord {
public:
    CNavDatabaseRecord(const char *id);
    virtual ~CNavDatabaseRecord();

private:
    char m_36[16];
};

struct SBlockIterator {
    short m_kind;
    short m_index;
    short m_4;
    short m_position;
    int m_8;
    SMemoryBlock *m_first;
    SMemoryBlock *m_block;
    SMemoryBlock *m_last;
};

struct SNavDatabaseInfo {
    char m_version[16];
    char m_id[16];
    char m_name[84];
};

enum {
    STATUS_LEVEL = 6,
    LEVEL_BRIEF = 2,
    LEVEL_DETAILS = 3,
    POWER_DOWN = 4,
    BLOCKS_BY_ADDRESS = 2,
    TEXT_SIZE = 30,
    RECORD_SIZE = 32
};

enum ETotal {
    TOTAL_TABLES,
    TOTAL_HEADER,
    TOTAL_FIRST_LAYER,
    TOTAL_SECOND_LAYER,
    TOTAL_THIRD_LAYER,
    TOTAL_CORRIDOR,
    TOTAL_FIRST_NAMES,
    TOTAL_SECOND_NAMES,
    TOTAL_THIRD_NAMES,
    TOTAL_CENTERS,
    TOTAL_CENTER_NAMES,
    TOTAL_SECOND_VECTORS,
    TOTAL_THIRD_VECTORS,
    TOTAL_RASTER,
    TOTAL_EXTERNAL,
    TOTAL_TEMPORARY,
    TOTAL_GLOBAL,
    TOTAL_FOURTH_LAYER,
    TOTAL_FOURTH_NAMES,
    TOTAL_FOURTH_VECTORS,
    TOTAL_NAV_CD,
    TOTAL_PAGES,
    TOTAL_AREAS,
    TOTAL_OTHERS,
    TOTAL_COUNT
};

int traceLevel(int module) __asm__("FUN_08e854cc");
int isPowerState(int mask) __asm__("FUN_08eb70a4");
int getFreeMemory(int *total) __asm__("FUN_08ebe7b4");
void dumpMemoryStatus(char *buffer, int size, const char *text, int total) __asm__("FUN_08eb75f8");
void initBlockIterator(SBlockIterator *iterator, int kind, SMemoryBlock *first,
                       SMemoryBlock *last) __asm__("FUN_08ec7ae8");
SMemoryBlock *getNextBlock(SBlockIterator *iterator) __asm__("FUN_08ec7b68");
const char *getChunkName(int chunk) __asm__("FUN_08eb5ba4");
int formatText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int getDatabaseInfo(SNavDatabaseInfo *info) __asm__("FUN_08ec0e5c");
void printMemoryStatus(const char *text) __asm__("FUN_08eb7dbc");

extern short isDetailed __asm__("d_09a5be0e");
extern const CNavTraceChannel navNotice __asm__("d_09a5be38");
extern const char detailsEnforcedText[] __asm__("s_0988facc");
extern const char disabledByPowerDownText[] __asm__("s_0988fb08");
extern const char disabledByLevelText[] __asm__("s_0988fb4c");
extern const char memoryStatusText[] __asm__("s_0988fb94");
extern const char noMemoryText[] __asm__("s_0988f97c");
extern const char overviewText[] __asm__("d_0988fbb8");
extern const char headText[] __asm__("s_0988fbe4");
extern const char tailText[] __asm__("s_0988fbec");
extern const char invalidText[] __asm__("s_0988fbf4");
extern const char firstLayerText[] __asm__("s_0988fbfc");
extern const char illegalLayerText[] __asm__("s_0988fc10");
extern const char corridorText[] __asm__("s_0988fc24");
extern const char unexpectedText[] __asm__("s_0988fc38");
extern const char summaryText[] __asm__("s_0988fc44");
extern const char tablesText[] __asm__("s_0988fc50");
extern const char firstLayerSizesText[] __asm__("s_0988fc98");
extern const char secondLayerSizesText[] __asm__("s_0988fccc");
extern const char thirdLayerSizesText[] __asm__("s_0988fd00");
extern const char fourthLayerSizesText[] __asm__("s_0988fd34");
extern const char corridorSizesText[] __asm__("s_0988fd68");
extern const char centerSizesText[] __asm__("s_0988fd80");
extern const char externalSizesText[] __asm__("s_0988fdb0");
extern const char navCdSizesText[] __asm__("s_0988fdd8");
extern const char areaSizesText[] __asm__("s_0988fdf0");
extern const char sortedByAddressText[] __asm__("d_0988fe10");
extern const char numberText[] __asm__("d_0988fe44");
extern const char coresizeText[] __asm__("s_0988fe48");
extern const char fullCategoriesText[] __asm__("s_0988fe74");
extern const char notFullCategoriesText[] __asm__("s_0988fe7c");
extern const char fullNamesText[] __asm__("s_0988fe88");
extern const char notFullNamesText[] __asm__("s_0988fe90");
extern const char startChunkText[] __asm__("s_0988fe9c");
extern const char noStartChunkText[] __asm__("s_0988fea8");
extern const char longJourneyText[] __asm__("s_0988feb4");
extern const char canceledText[] __asm__("s_0988fec8");
extern const char noneText[] __asm__("d_0988ff0c");
extern const char statusFlagsText[] __asm__("s_0988ff10");

inline CNavDatabaseRecord traceDatabaseId(const char *id, char *buffer, unsigned size)
{
    CTmcTraceStream stream((void *)&navInfo, buffer, size);
    CNavDatabaseRecord record(id);
    stream.write(&record);
    return record;
}

void printMemoryStatus(const char *text)
{
    int total;
    int level = traceLevel(STATUS_LEVEL);
    if (isDetailed) {
        if (level == LEVEL_BRIEF) {
            level = LEVEL_DETAILS;
            navTrace(navNotice, detailsEnforcedText, text);
        }
    }
    if (level <= LEVEL_BRIEF && isPowerState(POWER_DOWN)) {
        navTrace(navInfo, disabledByPowerDownText, text);
        return;
    }
    if (level < LEVEL_BRIEF) {
        navTrace(navNotice, disabledByLevelText, level, text);
        return;
    }
    int free = getFreeMemory(&total);
    dumpMemoryStatus(0, 0, text, total);
    navTrace(navInfo, memoryStatusText, text);
    if (!navDatabase) {
        navTrace(navInfo, noMemoryText);
    } else {
        SBlockIterator iterator;
        char name[32];
        short counts[TOTAL_COUNT];
        int sizes[TOTAL_COUNT];
        SMemoryBlock *block;
        navTrace(navInfo, overviewText);
        for (short i = 0; i < TOTAL_COUNT; i++) {
            counts[i] = 0;
            sizes[i] = 0;
        }
        initBlockIterator(&iterator, BLOCKS_BY_ADDRESS, &navDatabase->m_memory.m_head, &navDatabase->m_memory.m_tail);
        while ((block = getNextBlock(&iterator))) {
            if (level <= LEVEL_BRIEF && isPowerState(POWER_DOWN)) {
                navTrace(navInfo, canceledText, text);
                return;
            }
            switch (block->m_kind) {
            case 0:
                switch (block->m_id) {
                case 0:
                    formatText(name, TEXT_SIZE, headText);
                    break;
                case 1:
                    formatText(name, TEXT_SIZE, tailText);
                    break;
                default:
                    formatText(name, TEXT_SIZE, invalidText);
                    break;
                }
                dumpMemoryBlock(name, block);
                counts[TOTAL_TABLES]++;
                sizes[TOTAL_TABLES] += block->m_size;
                break;
            case 8:
            case 9:
            case 41:
                counts[TOTAL_TABLES]++;
                sizes[TOTAL_TABLES] += block->m_size;
                break;
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 31:
            case 32:
            case 33:
            case 34:
            case 35:
            case 36:
            case 37:
            case 38:
            case 39:
            case 40:
            case 55:
                counts[TOTAL_HEADER]++;
                sizes[TOTAL_HEADER] += block->m_size;
                break;
            case 28:
            case 29:
            case 30:
                counts[TOTAL_GLOBAL]++;
                sizes[TOTAL_GLOBAL] += block->m_size;
                break;
            case 44:
                switch (block->m_part) {
                case 1:
                    formatText(name, TEXT_SIZE, firstLayerText, getChunkName(block->m_id), block->m_id);
                    dumpMemoryBlock(name, block);
                    counts[TOTAL_FIRST_LAYER]++;
                    sizes[TOTAL_FIRST_LAYER] += block->m_size;
                    break;
                case 2:
                    counts[TOTAL_SECOND_LAYER]++;
                    sizes[TOTAL_SECOND_LAYER] += block->m_size;
                    break;
                case 3:
                    counts[TOTAL_THIRD_LAYER]++;
                    sizes[TOTAL_THIRD_LAYER] += block->m_size;
                    break;
                case 4:
                    counts[TOTAL_FOURTH_LAYER]++;
                    sizes[TOTAL_FOURTH_LAYER] += block->m_size;
                    break;
                default:
                    dumpMemoryBlock(illegalLayerText, block);
                    break;
                }
                break;
            case 45:
                formatText(name, TEXT_SIZE, corridorText, getChunkName(block->m_id), block->m_id, block->m_part);
                dumpMemoryBlock(name, block);
                counts[TOTAL_CORRIDOR]++;
                sizes[TOTAL_CORRIDOR] += block->m_size;
                break;
            case 46:
                switch (block->m_part) {
                case 1:
                    counts[TOTAL_FIRST_NAMES]++;
                    sizes[TOTAL_FIRST_NAMES] += block->m_size;
                    break;
                case 2:
                    counts[TOTAL_SECOND_NAMES]++;
                    sizes[TOTAL_SECOND_NAMES] += block->m_size;
                    break;
                case 3:
                    counts[TOTAL_THIRD_NAMES]++;
                    sizes[TOTAL_THIRD_NAMES] += block->m_size;
                    break;
                case 4:
                    counts[TOTAL_FOURTH_NAMES]++;
                    sizes[TOTAL_FOURTH_NAMES] += block->m_size;
                    break;
                default:
                    dumpMemoryBlock(illegalLayerText, block);
                    break;
                }
                break;
            case 47:
                counts[TOTAL_PAGES]++;
                sizes[TOTAL_PAGES] += block->m_size;
                break;
            case 48:
                counts[TOTAL_CENTERS]++;
                sizes[TOTAL_CENTERS] += block->m_size;
                break;
            case 49:
            case 50:
            case 51:
            case 52:
                counts[TOTAL_CENTER_NAMES]++;
                sizes[TOTAL_CENTER_NAMES] += block->m_size;
                break;
            case 53:
                switch (block->m_part) {
                case 2:
                    counts[TOTAL_SECOND_VECTORS]++;
                    sizes[TOTAL_SECOND_VECTORS] += block->m_size;
                    break;
                case 3:
                    counts[TOTAL_THIRD_VECTORS]++;
                    sizes[TOTAL_THIRD_VECTORS] += block->m_size;
                    break;
                case 4:
                    counts[TOTAL_FOURTH_VECTORS]++;
                    sizes[TOTAL_FOURTH_VECTORS] += block->m_size;
                    break;
                default:
                    dumpMemoryBlock(illegalLayerText, block);
                    break;
                }
                break;
            case 54:
                counts[TOTAL_RASTER]++;
                sizes[TOTAL_RASTER] += block->m_size;
                break;
            case 2:
            case 3:
                counts[TOTAL_EXTERNAL]++;
                sizes[TOTAL_EXTERNAL] += block->m_size;
                break;
            case 4:
            case 5:
                counts[TOTAL_AREAS]++;
                sizes[TOTAL_AREAS] += block->m_size;
                break;
            case 6:
                counts[TOTAL_TEMPORARY]++;
                sizes[TOTAL_TEMPORARY] += block->m_size;
                break;
            case 7:
                counts[TOTAL_OTHERS]++;
                sizes[TOTAL_OTHERS] += block->m_size;
                break;
            case 42:
            case 43:
                counts[TOTAL_NAV_CD]++;
                sizes[TOTAL_NAV_CD] += block->m_size;
                break;
            default:
                dumpMemoryBlock(unexpectedText, block);
                break;
            }
        }
        navTrace(navInfo, summaryText);
        navTrace(navInfo, tablesText, sizes[TOTAL_TABLES], counts[TOTAL_TABLES], sizes[TOTAL_HEADER],
                 counts[TOTAL_HEADER], sizes[TOTAL_GLOBAL], counts[TOTAL_GLOBAL]);
        navTrace(navInfo, firstLayerSizesText, sizes[TOTAL_FIRST_LAYER], counts[TOTAL_FIRST_LAYER],
                 sizes[TOTAL_FIRST_NAMES], counts[TOTAL_FIRST_NAMES], sizes[TOTAL_RASTER], counts[TOTAL_RASTER]);
        navTrace(navInfo, secondLayerSizesText, sizes[TOTAL_SECOND_LAYER], counts[TOTAL_SECOND_LAYER],
                 sizes[TOTAL_SECOND_NAMES], counts[TOTAL_SECOND_NAMES], sizes[TOTAL_SECOND_VECTORS],
                 counts[TOTAL_SECOND_VECTORS]);
        navTrace(navInfo, thirdLayerSizesText, sizes[TOTAL_THIRD_LAYER], counts[TOTAL_THIRD_LAYER],
                 sizes[TOTAL_THIRD_NAMES], counts[TOTAL_THIRD_NAMES], sizes[TOTAL_THIRD_VECTORS],
                 counts[TOTAL_THIRD_VECTORS]);
        navTrace(navInfo, fourthLayerSizesText, sizes[TOTAL_FOURTH_LAYER], counts[TOTAL_FOURTH_LAYER],
                 sizes[TOTAL_FOURTH_NAMES], counts[TOTAL_FOURTH_NAMES], sizes[TOTAL_FOURTH_VECTORS],
                 counts[TOTAL_FOURTH_VECTORS]);
        navTrace(navInfo, corridorSizesText, sizes[TOTAL_CORRIDOR], counts[TOTAL_CORRIDOR]);
        navTrace(navInfo, centerSizesText, sizes[TOTAL_CENTERS], counts[TOTAL_CENTERS], sizes[TOTAL_CENTER_NAMES],
                 counts[TOTAL_CENTER_NAMES]);
        navTrace(navInfo, externalSizesText, sizes[TOTAL_EXTERNAL], counts[TOTAL_EXTERNAL], sizes[TOTAL_TEMPORARY],
                 counts[TOTAL_TEMPORARY]);
        navTrace(navInfo, navCdSizesText, sizes[TOTAL_NAV_CD], counts[TOTAL_NAV_CD]);
        navTrace(navInfo, areaSizesText, sizes[TOTAL_AREAS], counts[TOTAL_AREAS]);
        if (level > LEVEL_BRIEF) {
            navTrace(navInfo, sortedByAddressText);
            initBlockIterator(&iterator, BLOCKS_BY_ADDRESS, &navDatabase->m_memory.m_head,
                              &navDatabase->m_memory.m_tail);
            formatText(name, TEXT_SIZE, numberText, iterator.m_position);
            while ((block = getNextBlock(&iterator))) {
                dumpMemoryBlock(name, block);
                formatText(name, TEXT_SIZE, numberText, iterator.m_position);
            }
        }
        navTrace(navInfo, coresizeText, free, total,
                 navDatabase->m_memory.m_tail.m_memory - navDatabase->m_memory.m_head.m_memory);
        navTrace(navInfo, statusFlagsText, navDatabase->m_status,
                 (((unsigned int)navDatabase->m_status >> 0) & 1) ? fullCategoriesText : notFullCategoriesText,
                 (navDatabase->m_status & 2) ? fullNamesText : notFullNamesText,
                 (((unsigned int)navDatabase->m_status >> 4) & 1) ? startChunkText : noStartChunkText,
                 (((unsigned int)navDatabase->m_status >> 8) & 1) ? longJourneyText : noneText);
    }
    {
        SNavDatabaseInfo info;
        if (getDatabaseInfo(&info) == 1) {
            char buffer[RECORD_SIZE];
            traceDatabaseId(info.m_id, buffer, sizeof buffer);
        }
    }
}
