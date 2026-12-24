/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: strncpy=0x0804b1ac strlen=0x0804cc08 */

#include "xacTrace.h"

extern const char s_nameNoBlock[] __asm__("s_09438000");
#define XAC_TEXT_SIZE 224

typedef struct {
    char m_text[12];
} SXacNameKey;

typedef struct {
    int m_reserved0;
    unsigned short m_version;
    char m_reserved6[14];
    const SXacNameKey *m_keys;
    char m_reserved24[4];
    int m_keyCount;
    char m_reserved32[32];
    int m_count;
    char m_reserved68[132];
} SXacNameChunk;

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
int xacReadNameChunk(SXacGlobals *state, unsigned name, int parts, SXacNameChunk *chunk) __asm__("FUN_08278740");
SXacTextBlock *xacReadNameBlock(SXacGlobals *state, SXacNameChunk *chunk, unsigned name,
                                int parts) __asm__("FUN_08279190");
int xacCompareBegin(const char *a, const char *b, int length) __asm__("FUN_08277c08");
int xacCompareNames(const char *a, const char *b) __asm__("FUN_08277cd4");
int xacCompareKeys(const char *a, const char *b, int length) __asm__("FUN_08277cf0");
int xacTextLength(const char *text) __asm__("FUN_08277d28");
void xacConvertTextInPlace(char *text) __asm__("FUN_08277dcc");
char *xacConvertText(const char *text, char *converted, int size) __asm__("FUN_08277e9c");
char *xacMakeKey(const char *text, char *key) __asm__("FUN_08277ebc");

int xacSearchName(SXacGlobals *state, unsigned name, const char *text, int mode,
                  SXacNameInfo *found) __asm__("FUN_08282cfc");

static inline int xacBeginsConverted(const char *text, const char *full, const char *pattern)
{
    char converted[XAC_TEXT_SIZE];
    int length;

    if (!text)
        return 1;
    if (!full)
        return 1;
    if (!*full)
        full = text;
    length = xacTextLength(pattern);
    if (length < 0)
        return 1;
    if (!xacCompareBegin(full, pattern, length))
        return 1;
    if (!xacConvertText(full, converted, sizeof(converted)))
        return 1;
    if (xacCompareBegin(converted, pattern, length))
        return 1;
    return 0;
}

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

int xacSearchName(SXacGlobals *state, unsigned name, const char *text, int mode, SXacNameInfo *found)
{
    char pattern[XAC_TEXT_SIZE];
    char full[XAC_TEXT_SIZE];
    char key[12];
    SXacNameChunk chunk;
    SXacTextBlock *block;
    const SXacNameKey *entry;
    unsigned id;
    short i;
    const SXacNameKey *keys;
    short length;
    int isOpen;
    int keyLength;
    int low;
    int high;
    int middle;
    int index;
    int difference;
    int size;
    short order;

    if (!text || !found)
        goto unsearched;
    if (xacReadNameChunk(state, name, 1, &chunk))
        goto unsearched;
    if (!chunk.m_count)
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
    if (!xacMakeKey(pattern, key)) {
    unsearched:
        return -1;
    }
    low = 0;
    index = 0;
    keyLength = xacTextLength(key);
    keys = chunk.m_keys;
    high = chunk.m_keyCount - 1;
    while (high >= low) {
        middle = (high + low) / 2;
        index = middle;
        entry = keys + middle;
        size = xacTextLength(entry->m_text);
        order = xacCompareKey(key, entry, size, keyLength);
        if (order == 0) {
            if (middle)
                index = middle - 1;
            break;
        }
        if (order < 0)
            high = middle - 1;
        else
            low = middle + 1;
    }
    while (index) {
        entry = keys;
        entry += index;
        size = xacTextLength(entry->m_text);
        order = xacCompareKey(key, entry, size, keyLength);
        if (order > 0)
            break;
        index--;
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
            if (length > 222) {
                if (xacNameText(id + i, full))
                    goto stopped;
                xacConvertTextInPlace(full);
                difference = xacCompareNames(full, pattern);
            } else {
                full[0] = 0;
                difference = xacCompareNames(block->m_texts[i], pattern);
            }
            if (!mode) {
                if (difference == 0)
                    goto found;
                if (difference > 0) {
                    if (isOpen)
                        if (xacBeginsConverted(block->m_texts[i], full, pattern))
                            goto found;
                    if (difference > 0)
                        if (!isOpen) {
                        stopped:
                            return -1;
                        }
                }
            } else {
                if ((unsigned short)(difference + 1) <= 2)
                    goto found;
                if (difference > 1)
                    if (isOpen)
                        goto found;
                if (difference > 1)
                    goto unfound;
            }
        }
        id += 16;
    } while (xacNameIndex(id) < chunk.m_count);
    return -1;
found:
    xacFillInfo(found, id, block, i);
    return 0;
failed:
    xacTrace(s_nameNoBlock, id);
unfound:
    return -1;
}
