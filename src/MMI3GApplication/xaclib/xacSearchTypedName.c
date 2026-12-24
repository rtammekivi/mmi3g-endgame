/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strncpy=0x0804b1ac strlen=0x0804cc08 */

#include "xacTrace.h"

extern const char s_poiSource[] __asm__("s_09438250");
extern const char s_typedNoBlock[] __asm__("s_094382a4");
#define XAC_SOURCE_FILE s_poiSource
#define XAC_TEXT_SIZE 224

typedef struct {
    char m_text[12];
} SXacNameKey;

typedef struct {
    int m_reserved0;
    unsigned short m_version;
    char m_reserved6[14];
    const SXacNameKey *m_keys;
    char m_reserved24[40];
    int m_count;
    char m_reserved68[120];
    const char *m_ranges;
    char m_reserved192[4];
    unsigned short m_rangeCount;
} SXacPoiChunk;

typedef struct {
    int m_name;
    int m_type;
    int m_language;
    short m_parts[16];
    char m_text[XAC_TEXT_SIZE];
} SXacNameInfo;

typedef struct {
    char m_reserved0[6];
    short m_count;
    char m_reserved8[4];
    char m_texts[16][XAC_TEXT_SIZE];
    int m_types[16];
    int m_languages[16];
    char m_reserved3724[256];
    short m_parts[16][16];
} SXacTextBlock;

char *strncpy(char *destination, const char *source, unsigned size);
unsigned strlen(const char *text);
int xacNameIndex(unsigned name) __asm__("FUN_08282844");
int xacNamePlace(unsigned name) __asm__("FUN_0828288c");
int xacNameText(unsigned name, char *text) __asm__("FUN_08279de8");
int xacReadPoiChunk(unsigned poi, int parts, SXacPoiChunk *chunk) __asm__("FUN_08278cac");
SXacTextBlock *xacReadNameBlock(SXacGlobals *state, SXacPoiChunk *chunk, unsigned name,
                                int parts) __asm__("FUN_08279190");
int xacCompareNames(const char *a, const char *b) __asm__("FUN_08277cd4");
int xacCompareKeys(const char *a, const char *b, int length) __asm__("FUN_08277cf0");
int xacTextLength(const char *text) __asm__("FUN_08277d28");
void xacConvertTextInPlace(char *text) __asm__("FUN_08277dcc");
char *xacMakeKey(const char *text, char *key) __asm__("FUN_08277ebc");
unsigned xacReadLong(const char *data) __asm__("FUN_08277f0a");

int xacSearchTypedName(SXacGlobals *state, unsigned name, const char *text, int mode, int type,
                       SXacNameInfo *found) __asm__("FUN_082837ac");

static inline void xacFillInfo(SXacNameInfo *info, unsigned id, const SXacTextBlock *block, short index)
{
    short i = 0;
    const short *from;
    short *to;

    info->m_name = id + index;
    info->m_type = block->m_types[index];
    info->m_language = block->m_languages[index];
    to = info->m_parts;
    from = block->m_parts[index];
    for (; i < 16; i++) {
        *to = *from++;
        if (*to++ == -1)
            break;
    }
    strncpy(info->m_text, block->m_texts[index], sizeof(info->m_text));
}

static inline int xacCompareKey(const char *key, const SXacNameKey *entry, int size, int limit)
{
    if (size > limit)
        size = limit;
    return xacCompareKeys(key, entry->m_text, size);
}

int xacSearchTypedName(SXacGlobals *state, unsigned name, const char *text, int mode, int type,
                       SXacNameInfo *found)
{
    char pattern[XAC_TEXT_SIZE];
    char full[XAC_TEXT_SIZE];
    char key[12];
    SXacPoiChunk chunk;
    SXacTextBlock *block;
    const SXacNameKey *entry;
    unsigned id;
    short i;
    int last;
    const SXacNameKey *keys;
    short length;
    int isOpen;
    int keyLength;
    int first;
    int low;
    int high;
    int middle;
    int index;
    int difference;
    int size;
    short order;
    const char *range;

    int minType;

    if ((text != 0) & (found != 0)) {
    } else
        xacAssertFailed(0, XAC_SOURCE_FILE, 740);
    if (!text || !found)
        goto unsearched;
    if ((name & 0xc0000000) != 0xc0000000)
        goto unsearched;
    minType = -1;
    __asm__("" : "+r"(minType));
    if (!(type > minType))
        goto unsearched;
    if (xacReadPoiChunk(name, 1, &chunk))
        goto unsearched;
    if (chunk.m_version <= 7)
        goto unsearched;
    if (!chunk.m_count)
        goto unsearched;
    if (type >= chunk.m_rangeCount - 1)
        goto unsearched;
    strncpy(pattern, text, sizeof(pattern));
    pattern[sizeof(pattern) - 1] = 0;
    length = strlen(pattern);
    if (length <= 0)
        goto unsearched;
    isOpen = pattern[length - 1] == '*';
    if (isOpen) {
        length--;
        pattern[length] = 0;
    }
    if (!xacMakeKey(pattern, key))
        goto unsearched;
    keyLength = xacTextLength(key);
    keys = chunk.m_keys;
    range = chunk.m_ranges + type * 4;
    first = xacReadLong(range);
    last = xacReadLong(range + 4);
    if (first >= last) {
    unsearched:
        return -1;
    }
    low = first / 16;
    high = (last - 1) / 16;
    index = low;
    if (low < high) {
        if (first > (low << 4))
            low++;
        while (low < high) {
            middle = (low + high) / 2;
            index = middle;
            entry = keys + middle;
            size = xacTextLength(entry->m_text);
            order = xacCompareKey(key, entry, size, keyLength);
            if (order == 0) {
                if (first < (middle << 4))
                    index = middle - 1;
                break;
            }
            if (order < 0)
                high = middle - 1;
            else
                low = middle + 1;
        }
        while (first < index * 16) {
            const SXacNameKey *e = keys;
            e += index;
            size = xacTextLength(e->m_text);
            order = xacCompareKey(key, e, size, keyLength);
            if (order > 0)
                break;
            index--;
        }
    }
    id = xacNamePlace(name);
    id |= xacNameIndex(index << 4);
    xacConvertTextInPlace(pattern);
    length = strlen(pattern);
    do {
        block = xacReadNameBlock(state, &chunk, id, 0x187);
        if (!block)
            goto failed;
        for (i = 0; i < block->m_count; i++) {
            if (xacNameIndex(id + i) < first)
                continue;
            if (xacNameIndex(id + i) >= last)
                goto stopped;
            if (length > 222) {
                if (xacNameText(id + i, full))
                    goto stopped;
                xacConvertTextInPlace(full);
                difference = xacCompareNames(full, pattern);
            } else {
                difference = xacCompareNames(block->m_texts[i], pattern);
            }
            if (!mode) {
                if (difference == 0)
                    goto found;
                if (difference > 0) {
                    if (isOpen)
                        goto found;
                    stopped:
                    return -1;
                }
            } else {
                if ((unsigned short)(difference + 1) <= 2)
                    goto found;
                if (difference > 1)
                    if (isOpen)
                        goto found;
                if (difference > 1)
                    goto stopped;
            }
        }
        id += 16;
        if (xacNameIndex(id) >= last)
            goto unfound;
    } while (xacNameIndex(id) < chunk.m_count);
    return -1;
found:
    xacFillInfo(found, id, block, i);
    return 0;
failed:
    xacTrace(s_typedNoBlock, id);
unfound:
    return -1;
}
