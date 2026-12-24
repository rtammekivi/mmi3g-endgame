/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-strlen */
/* asmtree-syms: strlen=0x0804cc08 strcmp=0x0804bcd4 strncpy=0x0804b1ac */
#include "nameCache.h"

enum { TextSize = 224, HasRefinement = 1, MinimumRefinement = 4 };

extern const char g_refined[] __asm__("s_09a1edd0");

unsigned strlen(const char *text);
int strcmp(const char *first, const char *second);
char *strncpy(char *target, const char *source, unsigned size);
int printText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int isNameId(int name) __asm__("FUN_08282790");
int getNameText(int name, char *text) __asm__("FUN_08279de8");
int getParent(int name, int *parent) __asm__("FUN_0827a864");
int getParentText(int name, char *text, int size) __asm__("FUN_08279acc");

int getRefinedText(const SNameCache *cache, char *text, int size) __asm__("FUN_0938fca0");
int getDistinctParent(const SNameCache *cache, int name, char *text, int size) __asm__("FUN_0938fdbc");

static inline int getCurrentName(const SNameCache *cache)
{
    int name = NoName;
    if (cache->m_index >= 0)
        name = cache->m_names[cache->m_index];
    return name;
}

int getRefinedText(const SNameCache *cache, char *text, int size)
{
    char refinement[TextSize];
    if (!cache || !text) {
        printDebprotLine(&g_error, g_file, 891, -1);
        return -1;
    }
    if (cache->m_index < 0) {
        printDebprotLine(&g_error, g_file, 892, cache->m_index);
        return -1;
    }
    if ((cache->m_options & HasRefinement) && cache->m_amount > 1 && cache->m_read) {
        int left = size - strlen(cache->m_current->m_text) - 1;
        if (left > MinimumRefinement
            && cache->m_read((SNameCache *)cache, getCurrentName(cache), refinement, left) == 0)
            return printText(text, size, g_refined, cache->m_current->m_text, '[', refinement, ']');
        strncpy(text, cache->m_current->m_text, size);
        text[size - 1] = 0;
    } else {
        strncpy(text, cache->m_current->m_text, size);
        text[size - 1] = 0;
    }
    return strlen(text);
}

int getDistinctParent(const SNameCache *cache, int name, char *text, int size)
{
    char nameText[TextSize];
    int parent;
    const char *current;
    if (!cache) {
        printDebprotLine(&g_error, g_file, 1124, -1);
        return -1;
    }
    if (!text) {
        printDebprotLine(&g_error, g_file, 1125, 1);
        return -1;
    }
    if (size <= 0) {
        printDebprotLine(&g_error, g_file, 1126, 2);
        return -1;
    }
    if (size > TextSize) {
        printDebprotLine(&g_warning, g_file, 1128, 0);
        size = TextSize;
    }
    if (!isNameId(name)) {
        name = NoName;
        if (cache->m_index >= 0)
            name = cache->m_names[cache->m_index];
    }
    if (cache) {
        if (cache->m_prefix) {
            current = cache->m_prefix;
        } else if (cache->m_current) {
            current = cache->m_current->m_text;
        } else {
            nameText[0] = 0;
            current = nameText;
        }
    } else {
        if (getNameText(name, nameText)) {
            printDebprotLine(&g_error, g_file, 1147, 0);
            nameText[0] = 0;
        }
        current = nameText;
    }
    text[0] = 0;
    for (;;) {
        if (getParent(name, &parent) == -1 || getParentText(parent, text, size) == -1)
            break;
        if (strcmp(current, text))
            return 0;
        name = parent;
    }
    return -1;
}
