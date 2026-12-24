/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin-strcmp */
/* asmtree-syms: strcmp=0x0804bcd4 memmove=0x0804929c */
#include "nameCache.h"

enum { TextSize = 224, NameAmount = 50, IsSorted = 1 };

int strcmp(const char *first, const char *second);
void *memmove(void *target, const void *source, unsigned size);
int isNameId(int name) __asm__("FUN_08282790");
int getSameNames(int text, int (*filter)(int name), int name, int *names, int amount) __asm__("FUN_08eda904");

int removeSameTexts(SNameCache *cache) __asm__("FUN_0938edd4");
int removeSameNames(SNameCache *cache) __asm__("FUN_0938ef44");

int removeSameTexts(SNameCache *cache)
{
    char text[TextSize];
    char nextText[TextSize];
    int i;
    int next;
    if (!cache) {
        printDebprotLine(&g_error, g_file, 247, -1);
        return -1;
    }
    if (!cache->m_read) {
        printDebprotLine(&g_warning, g_file, 248, -2);
        return -2;
    }
    for (i = 0; i < cache->m_amount - 1; i++) {
        if (cache->m_read(cache, cache->m_names[i], text, TextSize)) {
            printDebprotLine(&g_failure, g_file, 252, cache->m_names[i]);
            continue;
        }
        for (next = i + 1; next < cache->m_amount; next++) {
            if (cache->m_read(cache, cache->m_names[next], nextText, TextSize)) {
                printDebprotLine(&g_failure, g_file, 256, cache->m_names[next]);
                continue;
            }
            if (strcmp(text, nextText) == 0) {
                cache->m_amount--;
                if (cache->m_order && cache->m_order(cache->m_names[i]) < cache->m_order(cache->m_names[next]))
                    cache->m_names[i] = cache->m_names[next];
                memmove(&cache->m_names[next], &cache->m_names[next + 1], (cache->m_amount - next) * 4);
                next--;
            } else if (cache->m_state & IsSorted) {
                break;
            }
        }
    }
    return 0;
}

int removeSameNames(SNameCache *cache)
{
    int names[NameAmount];
    int i;
    int next;
 
    if (!cache) {
        printDebprotLine(&g_error, g_file, 318, -1);
        return -1;
    }
    if (cache->m_amount <= 0) {
        printDebprotLine(&g_warning, g_file, 326, 0);
        return 1;
    }
    if (cache->m_amount == 1)
        return 1;
    for (i = 0; i < cache->m_amount; i++) {
        if (isNameId(cache->m_names[i])) {
            int same;
            int sameAmount = (short)getSameNames(cache->m_text, cache->m_filter, cache->m_names[i], names, NameAmount);
            if (sameAmount < 0) {
                printDebprotLine(&g_error, g_file, 336, -2);
                sameAmount = 0;
            }
            for (next = i + 1; next < cache->m_amount; next++) {
                for (same = 1; same < sameAmount; same++) {
                    if (cache->m_names[next] == names[same]) {
                        cache->m_names[next] = NoName;
                        break;
                    }
                }
            }
        }
    }
    for (i = 0, next = 0; i < cache->m_amount; i++) {
        if (cache->m_names[i] != NoName)
            cache->m_names[next++] = cache->m_names[i];
    }
    cache->m_amount = next;
    return next;
}
