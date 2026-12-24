/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strlen=0x0804cc08 strcmp=0x0804bcd4 */
#include "nameCache.h"

enum { BufferSize = 224, NameCount = 67 };

unsigned strlen(const char *text);
int strcmp(const char *first, const char *second);
const char *splitRefinement(const char *text, int *length, int *suffixLength) __asm__("FUN_0938f774");
int getCollation(const char *text) __asm__("FUN_08277d28");
int selectEntry(SNameCache *cache, const char *suffix, int suffixLength, const char *text) __asm__("FUN_0938f830");
int moveToName(SNameCache *cache, int name, int isForward) __asm__("FUN_0938f070");
int openNames(int text, const char *pattern, int options, int *name) __asm__("FUN_08f48984");
int findName(int table, const char *pattern, int options, int *name, int parent) __asm__("FUN_08283350");
int isNameId(int name) __asm__("FUN_08282790");
int readName(int name, char *text, int size) __asm__("FUN_08279acc");
int compareNames(const char *first, const char *second, short collation) __asm__("FUN_08277cbc");
int nextName(int name, int parent, int (*filter)(int name)) __asm__("FUN_08ed8784");
int nextTextName(int text, int (*filter)(int name)) __asm__("FUN_08ed8894");
int searchNameCache(SNameCache *cache, char *text, const char *suffix) __asm__("FUN_0938f980");

int searchNameCache(SNameCache *cache, char *text, const char *suffix)
{
    int names[NameCount];
    char buffer[BufferSize];
    int length;
    int suffixLength;
    if (!cache || !text) {
        printDebprotLine(&g_error, g_file, 799, -3);
        return -3;
    }
    if (suffix) {
        length = strlen(text);
        suffixLength = strlen(suffix);
    } else {
        suffix = splitRefinement(text, &length, &suffixLength);
    }
    int collation = getCollation(text);
    if (cache->m_current && cache->m_current->m_text[0] && strcmp(cache->m_current->m_text, text) == 0) {
        int result = selectEntry(cache, suffix, suffixLength, text);
        if (result == 0)
            return 0;
        if (result == 1)
            return moveToName(cache, cache->m_second->m_name, 1);
        printDebprotLine(&g_warning, g_file, 826, 0);
    }
    text[length] = '*';
    char saved = text[length + 1];
    text[length + 1] = 0;
    if (cache->m_text) {
        if (openNames(cache->m_text, text, 0, names)) {
            printDebprotLine(&g_failure, g_file, 841, -1);
            return -1;
        }
    } else if (findName(cache->m_area, text, 0, names, cache->m_name)) {
        printDebprotLine(&g_failure, g_file, 846, -2);
        return -2;
    }
    while (isNameId(names[0])) {
        if (readName(names[0], buffer, length + 1)) {
            printDebprotLine(&g_failure, g_file, 851, names[0]);
            break;
        }
        int order = compareNames(text, buffer, collation);
        if (order == 0)
            break;
        if (order == -2)
            break;
        if (cache->m_text)
            names[0] = nextTextName(cache->m_text, cache->m_filter);
        else
            names[0] = nextName(names[0], cache->m_name, cache->m_filter);
    }
    text[length] = 0;
    text[length + 1] = saved;
    if (cache->m_filter && !cache->m_filter(names[0])) {
        if (cache->m_text)
            names[0] = nextTextName(cache->m_text, cache->m_filter);
        else
            names[0] = nextName(names[0], cache->m_name, cache->m_filter);
    }
    int error = moveToName(cache, names[0], 1);
    if (error) {
        printDebprotLine(&g_failure, g_file, 876, error);
        return error;
    }
    int result = selectEntry(cache, suffix, suffixLength, text);
    if (result == 0)
        return 0;
    if (result == 1)
        return moveToName(cache, cache->m_second->m_name, 1);
    printDebprotLine(&g_failure, g_file, 882, -3);
    return -1;
}
