/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: qsort=0x08049718 */
#include "nameCache.h"

enum { MaximumWait = 1000, IsSorted = 1 };

extern SNameCache *g_sortedCache __asm__("d_09a5fa5c");
extern const char g_twoTexts[] __asm__("s_09a1ec94");
extern const char g_sortName[] __asm__("s_09a1ec9c");
extern const char g_conflict[] __asm__("s_09a1ecbc");

void qsort(void *entries, unsigned amount, unsigned size, int (*compare)(const void *first, const void *second));
int sleepMilliseconds(int time) __asm__("FUN_08e880d8");
void printTexts(const SDebprot *config, const char *format, ...) __asm__("FUN_08e832b0");
int compareNames(const void *first, const void *second) __asm__("FUN_0938ff04");

int sortNames(SNameCache *cache) __asm__("FUN_0938ecd4");
int findName(const SNameCache *cache, int name) __asm__("FUN_0938ec14");

static inline int isBusy(int waits)
{
    return g_sortedCache && waits < MaximumWait;
}

int sortNames(SNameCache *cache)
{
    if (!cache) {
        printDebprotLine(&g_error, g_file, 201, 0);
        return -1;
    }
    if (cache->m_state & IsSorted)
        return 0;
    if (cache->m_amount > 1 && cache->m_read) {
        if (g_sortedCache) {
            int waits = 0;
            printTexts(&g_error, g_twoTexts, g_sortName, g_conflict);
            while (isBusy(waits)) {
                sleepMilliseconds(5);
                waits++;
            }
            if (waits >= MaximumWait) {
                printDebprotLine(&g_error, g_file, 216, waits);
                return -1;
            }
        }
        g_sortedCache = cache;
        qsort(cache->m_names, cache->m_amount, sizeof *cache->m_names, compareNames);
        g_sortedCache = 0;
        cache->m_state |= IsSorted;
        if (cache->m_amount > 0)
            cache->m_current->m_name = cache->m_names[0];
    }
    return 0;
}

int findName(const SNameCache *cache, int name)
{
    int index;
    int next;
    if (cache->m_amount == 1)
        return name == cache->m_names[0] ? 0 : -1;
    if (cache->m_amount <= 0)
        return -1;
    index = cache->m_index;
    if (index >= 0 && index < cache->m_amount)
        next = index;
    else
        next = 0;
    next++;
    if (next < cache->m_amount && name == cache->m_names[next])
        return next;
    next -= 2;
    if (next >= 0 && name == cache->m_names[next])
        return next;
    next++;
    if (name == cache->m_names[next])
        return next;
    next += 2;
    while (next < cache->m_amount && name != cache->m_names[next])
        next++;
    if (next >= cache->m_amount) {
        next = 0;
        while (next < (int)cache->m_index - 2 && name != cache->m_names[next])
            next++;
        if (next >= (int)cache->m_index - 2)
            return -1;
    }
    return next;
}
