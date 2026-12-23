/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop -fno-builtin-memcpy */
/* asmtree-syms: strcpy=0x08048cd0 strcat=0x0804a8ec strncpy=0x0804b1ac memcpy=0x08049910 */
#include "dbmDatabase.h"
#include "dbmTrace.h"

enum { HEADER_PARTS = 0x800000, MAX_GROUP_BLOCKS = 100, MAX_LAYER = 4, MIN_SIZE = 200 };
enum { TYPE_UNICODE = 39, TYPE_UNICODE_INDEX = 40, FLAG_LOADED = 4 };
enum { ENCODING_LATIN = 2, ENCODING_UTF8 = 4 };

struct SLoadedLayer {
    char *m_data;
    unsigned short m_disc;
};

struct SXacHeader {
    char m_unknown0[2];
    char m_version[16];
    char m_date[16];
    char m_unknown34[6];
    char m_sizes[14];
    short m_feCount;
    short m_groupCount;
    char m_unknown58[42];
};

struct SXacStructure {
    char m_firstOffset[4];
    int m_firstSize;
    int m_thirdOffset;
    int m_secondOffset;
    int m_secondSize;
    int m_fourthOffset;
    int m_fifthOffset;
    int m_values[8];
    int m_unknown60[2];
    int m_last[2];
    int m_unknown76[2];
};

struct SXacLayerEntry {
    int m_box[4];
    unsigned short m_count;
    unsigned short m_first;
    int m_wayOffset;
    int m_waySize;
    int m_nameOffset;
    int m_nameSize;
    int m_lastOffset;
    int m_lastSize;
    int m_unknown44[5];
};

struct SFeLayer {
    unsigned short m_count;
    unsigned short m_first;
    unsigned m_hasWays : 1;
    unsigned m_hasNames : 1;
    unsigned m_hasLast : 1;
    unsigned m_unknown3 : 29;
};

struct SFeEntry {
    int m_offsets[5];
    int m_sizes[2];
    int m_wayOffset;
    int m_waySize;
    int m_nameOffset;
    int m_nameSize;
    int m_values[8];
    int m_last[2];
    int m_box[4];
    unsigned m_kind : 2;
    unsigned m_isLoaded : 1;
    unsigned m_unknown100 : 29;
    SMemoryBlock m_blocks[8];
    short m_areaGroup;
    short m_group;
    int m_country;
    SFeLayer m_layers[MAX_LAYER];
};

extern STraceChannel traceDbmInfo __asm__("d_09a5be38");
extern SLoadedLayer *s_layers __asm__("d_09a5beac");
extern SFeEntry *s_fes __asm__("d_09a5bea8");
extern const char s_notReached[] __asm__("s_0989bf04");
extern const char s_file[] __asm__("s_0989bf88");
extern const char s_openReason[] __asm__("s_0989bfdc");
extern const char s_headerPattern[] __asm__("s_0989bfe4");
extern const char s_noHeader[] __asm__("s_0989bfec");
extern const char s_headerExtension[] __asm__("s_0989c078");
extern const char s_distributeFailed[] __asm__("s_0989c080");
extern const char s_layerName[] __asm__("s_0989c0fc");
extern const char s_noLayer[] __asm__("s_0989c110");
extern const char s_noEntry[] __asm__("s_0989c188");
extern const char s_noSize[] __asm__("s_0989c19c");
extern const char s_illegalSizes[] __asm__("s_0989c218");
extern const char s_sizes[] __asm__("s_0989c2a8");
extern const char s_precedingFe[] __asm__("s_0989c320");
extern const char s_preceding[] __asm__("s_0989c39c");
extern const char s_unicodeGarbage[] __asm__("s_0989c3b4");
extern const char s_noUnicode[] __asm__("s_0989c3c0");
extern const char s_useUnicode[] __asm__("s_0989c3f4");
extern const char s_noStructure[] __asm__("s_0989c43c");

extern "C" char *strcpy(char *to, const char *from);
extern "C" char *strcat(char *to, const char *from);
extern "C" char *strncpy(char *to, const char *from, unsigned size);
extern "C" void *memcpy(void *to, const void *from, unsigned size);

int closeDatabase(int mode) __asm__("FUN_08ec0c44");
void xacResetState() __asm__("FUN_0827d738");
void assertionFailed(int condition, const char *file, int line) __asm__("FUN_08e8ba78");
void initMemory(SDbmHeader *header) __asm__("FUN_08ec6590");
void setMemoryState(int state) __asm__("FUN_08ec6578");
int waitForDisc(const char *reason) __asm__("FUN_08eb235c");
const char *findFile(const char *pattern) __asm__("FUN_08eb1848");
void closeFiles() __asm__("FUN_08eb4a34");
int distributeXacFile(int parts, SMemoryBlock *block, int mode, int group, int fe, int layer) __asm__("FUN_08eb9ec0");
int checkHeader() __asm__("FUN_08280f50");
void openHeader(SDbmHeader *header) __asm__("FUN_082813a8");
int readXacHeader(SXacHeader *header) __asm__("FUN_082806e0");
char *allocateBlock(SMemoryBlock *block, int size) __asm__("FUN_08ec43e0");
int firstDisc() __asm__("FUN_08eac494");
int installedDisc() __asm__("FUN_08eac4a4");
int addDisc(int disc, unsigned short *blockDisc) __asm__("FUN_08ead4b0");
void lockBlock(SMemoryBlock *block) __asm__("FUN_08eae854");
void openBlock(SMemoryBlock *block) __asm__("FUN_08eae600");
void closeBlock(SMemoryBlock *block) __asm__("FUN_08eae668");
void initLayerBlock(SMemoryBlock *block, int type, int fe, int layer) __asm__("FUN_08eae4b4");
void initFeBlock(SMemoryBlock *block, int type, int fe) __asm__("FUN_08eae460");
int xacGetStructure(int fe, SXacStructure *structure) __asm__("FUN_08280afc");
char *xacGetLayerChunk(int layer) __asm__("FUN_08eb37e8");
int xacGetLayerEntry(int fe, int layer, SXacLayerEntry *entry) __asm__("FUN_08280d00");
int xacGetFeKind(int fe, short *kind) __asm__("FUN_08280a04");
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
void collectBlocks(SMemoryBlock *block, int mode, const char *reason) __asm__("FUN_08eb4668");
void restoreBlock(SMemoryBlock *block) __asm__("FUN_08ebe848");
int registerUnicode(char *first, char *second, char *third, char *fourth) __asm__("FUN_08e8074c");
void releaseUnicode(int handle) __asm__("FUN_08e80724");
void setTextEncoding(int encoding) __asm__("FUN_08277ba8");
void traceInfo(const char *text) __asm__("FUN_08e830f0");
void restartJobs() __asm__("FUN_08ead970");
int xacGetAreaGroupOf(int fe) __asm__("FUN_0827dc60");
int xacGetGroupOf(int fe) __asm__("FUN_0827daf4");
int countryOfFe(int fe) __asm__("FUN_0827e02c");
int feTableSize(int count) __asm__("FUN_08ebe8b8");
int reserveBlock(SMemoryBlock *block, int size) __asm__("FUN_08eba620");
void closeGroups() __asm__("FUN_08ea479c");
void closeTmc() __asm__("FUN_08ea4784");
SMemoryBlock *firstGroupBlock(int index) __asm__("FUN_08eaaa30");
SMemoryBlock *secondGroupBlock(int index) __asm__("FUN_08eaa9c4");
SMemoryBlock *thirdGroupBlock(int index) __asm__("FUN_08eaa958");
short loadDatabaseHeader() __asm__("FUN_08ec684c");

static inline void readHeaderName()
{
    const char *name = findFile(s_headerPattern);
    if (!name) {
        dbmTrace(&traceNavError, s_noHeader, -1, 1084);
        s_dbmHeader->m_name[0] = 0;
        return;
    }
    char *to = s_dbmHeader->m_name;
    while (areBoth(*name != '.', *name != 0))
        *to++ = *name++;
    *to = 0;
}

static inline SMemoryBlock *lastUnicodeBlock()
{
    SMemoryBlock *block = &s_dbmData->m_lastBlock;
    do {
        block = block->m_previous;
    } while (block && block->m_type != TYPE_UNICODE && block->m_type != TYPE_UNICODE_INDEX);
    return block;
}

static inline int loadHeader()
{
    char path[24];
    SXacHeader info;
    short fe;
    short layer;
    resetWatch();
    if (s_isDbmValid) {
        dbmTrace(&traceNavError, s_notReached, -1, 188);
        closeDatabase(2);
    }
    xacResetState();
    int error = 0;
    if (s_isDbmValid)
        assertionFailed(0, s_file, 235);
    if (!s_dbmHeader)
        assertionFailed(0, s_file, 236);
    initMemory(s_dbmHeader);
    setMemoryState(1);
    waitForDisc(s_openReason);
    readHeaderName();
    if (!s_dbmHeader->m_name[0]) {
        error = -1;
        goto failed;
    }
    {
        SMemoryBlock *block = &s_dbmData->m_temporaryBlock;
        strcpy(path, s_dbmHeader->m_name);
        strcat(path, s_headerExtension);
        if (!loadFile(block, path)) {
            error = -1;
            goto failed;
        }
        closeFiles();
        error = distributeXacFile(HEADER_PARTS, block, 0, -1, -1, -1);
        if (error) {
            dbmTrace(&traceNavError, s_distributeFailed, error, 294);
            error = -1;
            goto failed;
        }
    }
    error = checkHeader();
    if (error)
        goto failed;
    openHeader(s_dbmHeader);
    error = readXacHeader(&info);
    if (error)
        goto failed;
    strncpy(s_dbmHeader->m_version, info.m_version, 16);
    strncpy(s_dbmHeader->m_date, info.m_date, 16);
    memcpy(&s_dbmHeader->m_sizes, info.m_sizes, 14);
    s_dbmHeader->m_feCount = info.m_feCount;
    s_dbmHeader->m_groupCount = info.m_groupCount;
    s_layers = (SLoadedLayer *)allocateBlock(&s_dbmData->m_layerBlock,
        (unsigned short)s_dbmHeader->m_groupCount * sizeof(SLoadedLayer));
    if (!s_layers) {
        error = -1;
        goto failed;
    }
    for (unsigned short i = 0; i < (unsigned short)s_dbmHeader->m_groupCount; i++) {
        s_layers[i].m_data = 0;
        s_layers[i].m_disc = firstDisc();
        addDisc(installedDisc(), &s_layers[i].m_disc);
    }
    lockBlock(&s_dbmData->m_layerBlock);
    s_fes = (SFeEntry *)allocateBlock(&s_dbmData->m_feBlock, s_dbmHeader->m_feCount * sizeof(SFeEntry));
    if (!s_fes) {
        error = -1;
        goto failed;
    }
    for (fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
        SXacStructure structure;
        initLayerBlock(&s_fes[fe].m_blocks[0], 44, fe, -1);
        initLayerBlock(&s_fes[fe].m_blocks[1], 46, fe, -1);
        initLayerBlock(&s_fes[fe].m_blocks[2], 53, fe, -1);
        initFeBlock(&s_fes[fe].m_blocks[3], 48, fe);
        initFeBlock(&s_fes[fe].m_blocks[4], 49, fe);
        initFeBlock(&s_fes[fe].m_blocks[5], 50, fe);
        initLayerBlock(&s_fes[fe].m_blocks[6], 52, fe, 0);
        initFeBlock(&s_fes[fe].m_blocks[7], 54, fe);
        if (xacGetStructure(fe, &structure)) {
            dbmTrace(&traceNavError, s_noStructure, -1, 377);
            error = -1;
            goto failed;
        }
        memcpy(&s_fes[fe], structure.m_firstOffset, 4);
        s_fes[fe].m_offsets[1] = structure.m_secondOffset;
        s_fes[fe].m_offsets[2] = structure.m_fifthOffset;
        s_fes[fe].m_offsets[3] = structure.m_thirdOffset;
        s_fes[fe].m_offsets[4] = structure.m_fourthOffset;
        s_fes[fe].m_isLoaded = 0;
        s_fes[fe].m_values[0] = structure.m_values[0];
        s_fes[fe].m_values[1] = structure.m_values[1];
        s_fes[fe].m_values[2] = structure.m_values[2];
        s_fes[fe].m_values[3] = structure.m_values[3];
        s_fes[fe].m_values[4] = structure.m_values[4];
        s_fes[fe].m_values[5] = structure.m_values[5];
        s_fes[fe].m_values[6] = structure.m_values[6];
        s_fes[fe].m_values[7] = structure.m_values[7];
        s_fes[fe].m_last[0] = structure.m_last[0];
        s_fes[fe].m_last[1] = structure.m_last[1];
        s_fes[fe].m_sizes[0] = structure.m_firstSize;
        s_fes[fe].m_sizes[1] = structure.m_secondSize;
    }
    for (layer = 1; layer <= MAX_LAYER; layer++) {
        char text[17];
        SXacLayerEntry entry;
        printText(text, sizeof(text), s_layerName, layer);
        if (!xacGetLayerChunk(layer)) {
            for (fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
                SFeLayer *feLayer = &s_fes[fe].m_layers[layer - 1];
                feLayer->m_first = 0;
                feLayer->m_count = 0;
                feLayer->m_hasWays = 0;
                feLayer->m_hasNames = 0;
                feLayer->m_hasLast = 0;
            }
            dbmTrace(&traceNavError, s_noLayer, -1, 468, text);
            continue;
        }
        for (fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
            SFeLayer *feLayer = &s_fes[fe].m_layers[layer - 1];
            if (xacGetLayerEntry(fe, layer, &entry))
                dbmTrace(&traceDbm, s_noEntry, text);
            if (layer == 1) {
                s_fes[fe].m_box[0] = entry.m_box[0];
                s_fes[fe].m_box[1] = entry.m_box[1];
                s_fes[fe].m_box[2] = entry.m_box[2];
                s_fes[fe].m_box[3] = entry.m_box[3];
            }
            feLayer->m_count = entry.m_count;
            feLayer->m_first = entry.m_first;
            int waySize = entry.m_waySize;
            if (feLayer->m_count) {
                feLayer->m_hasWays = waySize > 0;
                feLayer->m_hasNames = entry.m_nameSize > 0;
                feLayer->m_hasLast = entry.m_lastSize > 0;
                if (!feLayer->m_hasWays)
                    dbmTrace(&traceNavError, s_noSize, -1, 509);
            } else {
                int nameSize = entry.m_nameSize;
                int lastSize = entry.m_lastSize;
                if (isEither(waySize != 0, nameSize > MIN_SIZE) || lastSize) {
                    dbmTrace(&traceNavError, s_illegalSizes, -1, 558, fe, layer, feLayer->m_count);
                    dbmTrace(&traceNavError, s_sizes, -1, 559, waySize, nameSize, lastSize);
                }
                feLayer->m_hasWays = 0;
                feLayer->m_hasNames = 0;
                feLayer->m_hasLast = 0;
            }
            if (layer == 1) {
                s_fes[fe].m_wayOffset = entry.m_wayOffset;
                s_fes[fe].m_waySize = entry.m_waySize;
                s_fes[fe].m_nameOffset = entry.m_nameOffset;
                s_fes[fe].m_nameSize = entry.m_nameSize;
            }
        }
    }
    if (s_dbmHeader->m_feCount > 0)
        s_dbmHeader->m_unknown14006 = (unsigned)s_fes[0].m_nameOffset < (unsigned)s_fes[0].m_wayOffset;
    else
        s_dbmHeader->m_unknown14006 = 0;
    for (fe = 1; fe < s_dbmHeader->m_feCount; fe++) {
        short isPreceding = (unsigned)s_fes[fe].m_nameOffset < (unsigned)s_fes[fe].m_wayOffset;
        if (s_dbmHeader->m_unknown14006 != isPreceding) {
            dbmTrace(&traceNavError, s_precedingFe, -1, 623, fe);
            if (!isPreceding)
                s_dbmHeader->m_unknown14006 = isPreceding;
        }
    }
    dbmTrace(&traceDbmInfo, s_preceding, s_dbmHeader->m_unknown14006);
    ((short *)&s_dbmHeader->m_unknown14008)[0] = -1;
    ((short *)&s_dbmHeader->m_unknown14008)[1] = -1;
    for (fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
        short kind;
        xacGetFeKind(fe, &kind);
        s_fes[fe].m_kind = kind;
    }
    lockBlock(&s_dbmData->m_feBlock);
    discardBlock(&s_dbmHeader->m_unknown176);
    discardBlock(&s_dbmHeader->m_unknown208);
    for (layer = 1; layer <= MAX_LAYER; layer++)
        discardBlock(&s_dbmHeader->m_layerBlocks[layer - 1]);
    discardBlock(&s_dbmHeader->m_unknown368);
    {
        SMemoryBlock *unicode = lastUnicodeBlock();
        if (unicode)
            collectBlocks(unicode, -1, s_unicodeGarbage);
    }
    restoreBlock(&s_dbmHeader->m_unicodeBlocks[0]);
    restoreBlock(&s_dbmHeader->m_unicodeBlocks[1]);
    restoreBlock(&s_dbmHeader->m_unicodeBlocks[3]);
    restoreBlock(&s_dbmHeader->m_unicodeBlocks[2]);
    s_dbmHeader->m_unicodeHandle = registerUnicode(s_dbmHeader->m_unicodeBlocks[0].m_data,
        s_dbmHeader->m_unicodeBlocks[1].m_data, s_dbmHeader->m_unicodeBlocks[3].m_data,
        s_dbmHeader->m_unicodeBlocks[2].m_data);
    if (s_dbmHeader->m_unicodeHandle == -1) {
        setTextEncoding(ENCODING_LATIN);
        traceInfo(s_noUnicode);
    } else {
        setTextEncoding(ENCODING_UTF8);
        traceInfo(s_useUnicode);
    }
    validateDatabase(1);
    s_dbmData->m_isValid = 1;
    s_currentState = (SDbmState *)&s_dbmData->m_generation;
    restartJobs();
    signalLoadedArea();
    openBlock(&s_dbmData->m_layerBlock);
    openBlock(&s_dbmData->m_feBlock);
    for (fe = 0; fe < s_dbmHeader->m_feCount; fe++) {
        s_fes[fe].m_areaGroup = xacGetAreaGroupOf(fe);
        s_fes[fe].m_group = xacGetGroupOf(fe);
        s_fes[fe].m_country = countryOfFe(fe);
    }
    closeBlock(&s_dbmData->m_feBlock);
    closeBlock(&s_dbmData->m_layerBlock);
    int size = feTableSize(s_dbmHeader->m_feCount);
    reserveBlock(&s_dbmData->m_unknown14472[4], size);
    return 0;
failed:
    discardBlock(&s_dbmHeader->m_unknown176);
    discardBlock(&s_dbmHeader->m_unknown628);
    discardBlock(&s_dbmHeader->m_unknown208);
    for (layer = 1; layer <= MAX_LAYER; layer++)
        discardBlock(&s_dbmHeader->m_layerBlocks[layer - 1]);
    discardBlock(&s_dbmHeader->m_unknown368);
    discardBlock(&s_dbmData->m_temporaryBlock);
    discardBlock(&s_dbmHeader->m_unknown564);
    discardBlock(&s_dbmHeader->m_unknown596);
    discardBlock(&s_dbmHeader->m_unknown628);
    discardBlock(&s_dbmHeader->m_unknown660);
    discardBlock(&s_dbmHeader->m_unknown692);
    discardBlock(&s_dbmHeader->m_unknown724);
    closeGroups();
    int i;
    for (i = 0; i < MAX_GROUP_BLOCKS; i++) {
        freeBlock(firstGroupBlock(i));
        freeBlock(secondGroupBlock(i));
        freeBlock(thirdGroupBlock(i));
    }
    for (i = 0; i < TMC_BLOCK_COUNT; i++)
        freeBlock(&s_dbmHeader->m_tmcTables[i]);
    for (i = 0; i < TMC_BLOCK_COUNT; i++)
        freeBlock(&s_dbmHeader->m_tmcRows[i]);
    closeTmc();
    discardBlock(&s_dbmHeader->m_unknown1140);
    discardBlock(&s_dbmHeader->m_unknown1172);
    discardBlock(&s_dbmHeader->m_unknown14012);
    discardBlock(&s_dbmHeader->m_unknown14044);
    discardBlock(&s_dbmHeader->m_unknown400);
    discardBlock(&s_dbmHeader->m_unicodeBlocks[0]);
    discardBlock(&s_dbmHeader->m_unicodeBlocks[1]);
    discardBlock(&s_dbmHeader->m_unicodeBlocks[2]);
    discardBlock(&s_dbmHeader->m_unicodeBlocks[3]);
    if (s_dbmHeader->m_unicodeHandle != -1) {
        releaseUnicode(s_dbmHeader->m_unicodeHandle);
        s_dbmHeader->m_unicodeHandle = -1;
    }
    for (short font = 0; font < FONT_COUNT; font++) {
        SFontBlocks *blocks = &s_dbmHeader->m_fonts[font];
        discardBlock(&blocks->m_index);
        discardBlock(&blocks->m_table);
        discardBlock(&blocks->m_data);
    }
    discardBlock(&s_dbmData->m_layerBlock);
    discardBlock(&s_dbmData->m_feBlock);
    s_layers = 0;
    s_dbmHeader->m_groupCount = 0;
    s_fes = 0;
    s_dbmHeader->m_feCount = 0;
    discardBlock(&s_dbmHeader->m_unknown14076);
    return error;
}

short loadDatabaseHeader()
{
    return loadHeader();
}
