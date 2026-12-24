/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strchr=0x0804ce00 strlen=0x0804cc08 */
#include "nameCache.h"

enum { HeadSize = 7, AreaMask = 0x0ffc0000, AreaShift = 18 };

extern const char g_noDelimiter[] __asm__("s_09a1ecd4");

char *strchr(const char *text, int character);
unsigned strlen(const char *text);
int isNameId(int name) __asm__("FUN_08282790");

int initNameCache(SNameCache *cache, char *data, int size, int textSize, int options,
    int (*read)(SNameCache *cache, int name, char *text, int size)) __asm__("FUN_0938ea50");
void setNameContext(SNameCache *cache, int name, int area, int (*filter)(int name), int (*order)(int name)) __asm__("FUN_0938eb40");
char *splitRefinement(char *text, int *length, int *refinementLength) __asm__("FUN_0938f774");

int initNameCache(SNameCache *cache, char *data, int size, int textSize, int options,
    int (*read)(SNameCache *cache, int name, char *text, int size))
{
    int entrySize = textSize + HeadSize & ~3;
    if (!cache) {
        printDebprotLine(&g_error, g_file, 68, -2);
        return -1;
    }
    if (!data) {
        printDebprotLine(&g_error, g_file, 69, 0);
        return -1;
    }
    if (size < entrySize * 3) {
        printDebprotLine(&g_error, g_file, 70, size);
        return -1;
    }
    cache->m_data = data;
    cache->m_size = size;
    cache->m_textSize = textSize;
    cache->m_options = options;
    cache->m_state = 0;
    cache->m_current = (SNameEntry *)data;
    cache->m_second = (SNameEntry *)(data + entrySize);
    cache->m_third = (SNameEntry *)(data + entrySize * 2);
    cache->m_index = -1;
    cache->m_amount = 0;
    cache->m_names = (int *)(data + entrySize * 3);
    cache->m_capacity = (size - entrySize * 3) / 4;
    cache->m_current->m_name = NoName;
    cache->m_current->m_text[0] = 0;
    cache->m_second->m_name = NoName;
    cache->m_second->m_text[0] = 0;
    cache->m_third->m_name = NoName;
    cache->m_third->m_text[0] = 0;
    cache->m_text = 0;
    cache->m_56 = 0;
    cache->m_prefix = 0;
    cache->m_64 = 0;
    cache->m_filter = 0;
    cache->m_order = 0;
    cache->m_refinement = NoName;
    cache->m_area = -1;
    cache->m_name = NoName;
    cache->m_read = read;
    cache->m_80 = -1;
    cache->m_68 = 0;
    cache->m_72 = 0;
    cache->m_76 = 0;
    cache->m_84 = 0;
    return 0;
}

void setNameContext(SNameCache *cache, int name, int area, int (*filter)(int name), int (*order)(int name))
{
    if (!cache) {
        printDebprotLine(&g_error, g_file, 121, 0);
        return;
    }
    cache->m_text = 0;
    cache->m_name = name;
    cache->m_area = isNameId(name) ? (name & AreaMask) >> AreaShift : area;
    cache->m_filter = filter;
    cache->m_order = order;
}

char *splitRefinement(char *text, int *length, int *refinementLength)
{
    char *found;
    char *start;
    char *end;
    if (!text) {
        printDebprotLine(&g_error, g_file, 679, 0);
        return 0;
    }
    found = strchr(text, '[');
    if (found) {
        if (length)
            *length = found - text;
        *found = 0;
        start = found + 1;
        end = strchr(start, ']');
        if (end) {
            *end = 0;
            if (refinementLength)
                *refinementLength = end - start;
        } else {
            printDebprotLine(&g_warning, g_noDelimiter, ']');
            if (refinementLength)
                *refinementLength = strlen(start);
        }
    } else {
        if (length)
            *length = strlen(text);
        if (refinementLength)
            *refinementLength = 0;
        start = 0;
    }
    return start;
}
