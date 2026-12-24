/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
/* asmtree-syms: strcmp=0x0804bcd4 memmove=0x0804929c */
#include "nameCache.h"

enum { TextSize = 224, IsSorted = 1, SortsNames = 0, MergesNames = 1, Backward = -1, Unchanged, Forward };

int strcmp(const char *first, const char *second);
void *memmove(void *to, const void *from, unsigned size);
int isNameId(int name) __asm__("FUN_08282790");
int readName(int name, char *text, int size) __asm__("FUN_08279acc");
int isNameInArea(int name, int area) __asm__("FUN_08278f28");
int seekName(int text, int name) __asm__("FUN_08f48b44");
int nextName(int name, int parent, int (*filter)(int name)) __asm__("FUN_08ed8784");
int previousName(int name, int parent, int (*filter)(int name)) __asm__("FUN_08ed880c");
int nextTextName(int text, int (*filter)(int name)) __asm__("FUN_08ed8894");
int previousTextName(int text, int (*filter)(int name)) __asm__("FUN_08ed88e8");
int findName(const SNameCache *cache, int name) __asm__("FUN_0938ec14");
int sortNames(SNameCache *cache) __asm__("FUN_0938ecd4");
int removeSameTexts(SNameCache *cache) __asm__("FUN_0938edd4");
int removeSameNames(SNameCache *cache) __asm__("FUN_0938ef44");
int moveToName(SNameCache *cache, int name, int direction) __asm__("FUN_0938f070");

static inline int hasOption(const SNameCache *cache, int option)
{
    return (cache->m_options >> option) & 1;
}

static inline void collectNames(SNameCache *cache, int name, int direction)
{
    char text[TextSize];
    int selected;
    int other;
    if (cache->m_index >= 0 && cache->m_names[cache->m_index] == name)
        return;
    if (readName(cache->m_current->m_name, cache->m_current->m_text, cache->m_textSize)) {
        printDebprotLine(&g_error, g_file, 369, cache->m_current->m_name);
        cache->m_current->m_name = NoName;
        cache->m_current->m_text[0] = 0;
        return;
    }
    selected = name;
    cache->m_names[cache->m_capacity - 1] = name;
    cache->m_amount = 1;
    cache->m_state &= ~IsSorted;
    if (cache->m_text) {
        if (seekName(cache->m_text, name)) {
            printDebprotLine(&g_error, g_file, 379, name);
            return;
        }
        for (other = previousTextName(cache->m_text, cache->m_filter); isNameId(other);
             other = previousTextName(cache->m_text, cache->m_filter)) {
            if (readName(other, text, cache->m_textSize)) {
                printDebprotLine(&g_error, g_file, 383, other);
            } else if (strcmp(text, cache->m_current->m_text) == 0) {
                if (isNameInArea(cache->m_names[cache->m_capacity - cache->m_amount], other)) {
                    cache->m_names[cache->m_capacity - cache->m_amount] = other;
                } else if (!isNameInArea(other, cache->m_names[cache->m_capacity - cache->m_amount])) {
                    cache->m_names[cache->m_capacity - cache->m_amount++ - 1] = other;
                }
            } else {
                break;
            }
        }
    } else {
        for (other = previousName(name, cache->m_name, cache->m_filter); isNameId(other);
             other = previousName(other, cache->m_name, cache->m_filter)) {
            if (readName(other, text, cache->m_textSize)) {
                printDebprotLine(&g_error, g_file, 408, other);
            } else if (strcmp(text, cache->m_current->m_text) == 0) {
                if (isNameInArea(cache->m_names[cache->m_capacity - cache->m_amount], other)) {
                    cache->m_names[cache->m_capacity - cache->m_amount] = other;
                } else if (!isNameInArea(other, cache->m_names[cache->m_capacity - cache->m_amount])) {
                    cache->m_names[cache->m_capacity - cache->m_amount++ - 1] = other;
                }
            } else {
                break;
            }
        }
    }
    memmove(cache->m_names, cache->m_names + cache->m_capacity - cache->m_amount, cache->m_amount * sizeof(int));
    cache->m_index = cache->m_amount - 1;
    other = cache->m_names[cache->m_index];
    if (cache->m_text) {
        if (seekName(cache->m_text, other)) {
            printDebprotLine(&g_error, g_file, 438, other);
            return;
        }
        for (other = nextTextName(cache->m_text, cache->m_filter); isNameId(other);
             other = nextTextName(cache->m_text, cache->m_filter)) {
            if (readName(other, text, cache->m_textSize)) {
                printDebprotLine(&g_error, g_file, 442, other);
            } else if (strcmp(text, cache->m_current->m_text) == 0) {
                if (isNameInArea(cache->m_names[cache->m_amount - 1], other)) {
                    cache->m_names[cache->m_amount - 1] = other;
                } else if (!isNameInArea(other, cache->m_names[cache->m_amount - 1])) {
                    cache->m_names[cache->m_amount++] = other;
                }
            } else {
                break;
            }
        }
    } else {
        for (other = nextName(other, cache->m_name, cache->m_filter); isNameId(other);
             other = nextName(other, cache->m_name, cache->m_filter)) {
            if (readName(other, text, cache->m_textSize)) {
                printDebprotLine(&g_error, g_file, 468, other);
            } else if (strcmp(text, cache->m_current->m_text) == 0) {
                if (isNameInArea(cache->m_names[cache->m_amount - 1], other)) {
                    cache->m_names[cache->m_amount - 1] = other;
                    selected = other;
                } else if (!isNameInArea(other, cache->m_names[cache->m_amount - 1])) {
                    cache->m_names[cache->m_amount++] = other;
                }
            } else {
                break;
            }
        }
    }
    if (cache->m_amount > 1 && hasOption(cache, MergesNames))
        removeSameNames(cache);
    if (cache->m_amount > 1 && cache->m_read) {
        if (hasOption(cache, SortsNames))
            sortNames(cache);
        if (cache->m_order)
            removeSameTexts(cache);
    }
    if (cache->m_amount > 0) {
        switch (direction) {
        default:
            printDebprotLine(&g_error, g_file, 508, 0);
        case Unchanged:
            if (selected != cache->m_names[cache->m_index]) {
                cache->m_index = 0;
                while (cache->m_index < cache->m_amount && selected != cache->m_names[cache->m_index])
                    cache->m_index++;
                if (cache->m_index >= cache->m_amount) {
                    printDebprotLine(&g_warning, g_file, 517, 0);
                    cache->m_index = 0;
                }
            }
            break;
        case Forward:
            cache->m_index = 0;
            break;
        case Backward:
            cache->m_index = cache->m_amount - 1;
            break;
        }
        cache->m_current->m_name = cache->m_names[cache->m_index];
    }
}

int moveToName(SNameCache *cache, int name, int direction)
{
    if (!cache) {
        printDebprotLine(&g_error, g_file, 544, -1);
        return -1;
    }
    if (!isNameId(name)) {
        printDebprotLine(&g_failure, g_file, 549, name);
        return -1;
    }
    if (cache->m_read) {
        int index = findName(cache, name);
        if (index >= 0) {
            cache->m_index = index;
            return 0;
        }
    }
    SNameEntry *entry;
    if (name == cache->m_second->m_name) {
        entry = cache->m_third;
        cache->m_third = cache->m_current;
        cache->m_current = cache->m_second;
        cache->m_second = entry;
        cache->m_second->m_name = NoName;
    } else if (name == cache->m_third->m_name) {
        entry = cache->m_second;
        cache->m_second = cache->m_current;
        cache->m_current = cache->m_third;
        cache->m_third = entry;
        cache->m_third->m_name = NoName;
    } else if (name != cache->m_current->m_name) {
        if (!cache->m_read) {
            int index = findName(cache, name);
            if (index >= 0) {
                cache->m_index = index;
                return 0;
            }
        }
        cache->m_current->m_name = name;
        cache->m_second->m_name = NoName;
        cache->m_second->m_text[0] = 0;
        cache->m_third->m_name = NoName;
        cache->m_third->m_text[0] = 0;
    }
    collectNames(cache, name, direction);
    if (!isNameId(cache->m_second->m_name)) {
        cache->m_second->m_name = cache->m_names[cache->m_amount - 1];
        if (cache->m_text && seekName(cache->m_text, cache->m_second->m_name)) {
            printDebprotLine(&g_error, g_file, 613, cache->m_second->m_name);
            return -1;
        }
        for (;;) {
            if (cache->m_text)
                cache->m_second->m_name = nextTextName(cache->m_text, cache->m_filter);
            else
                cache->m_second->m_name = nextName(cache->m_second->m_name, cache->m_name, cache->m_filter);
            if (isNameId(cache->m_second->m_name)) {
                if (readName(cache->m_second->m_name, cache->m_second->m_text, cache->m_textSize)) {
                    printDebprotLine(&g_error, g_file, 626, cache->m_second->m_name);
                    cache->m_second->m_text[0] = 0;
                } else if (strcmp(cache->m_current->m_text, cache->m_second->m_text)) {
                    break;
                }
            } else {
                cache->m_second->m_text[0] = 0;
                break;
            }
        }
    }
    if (!isNameId(cache->m_third->m_name)) {
        cache->m_third->m_name = cache->m_current->m_name;
        if (cache->m_text && seekName(cache->m_text, cache->m_third->m_name)) {
            printDebprotLine(&g_error, g_file, 644, cache->m_third->m_name);
            return -1;
        }
        for (;;) {
            if (cache->m_text)
                cache->m_third->m_name = previousTextName(cache->m_text, cache->m_filter);
            else
                cache->m_third->m_name = previousName(cache->m_third->m_name, cache->m_name, cache->m_filter);
            if (isNameId(cache->m_third->m_name)) {
                if (readName(cache->m_third->m_name, cache->m_third->m_text, cache->m_textSize)) {
                    printDebprotLine(&g_error, g_file, 657, cache->m_third->m_name);
                    cache->m_third->m_text[0] = 0;
                    break;
                }
                if (strcmp(cache->m_current->m_text, cache->m_third->m_text))
                    break;
            } else {
                cache->m_third->m_text[0] = 0;
                break;
            }
        }
    }
    return 0;
}
