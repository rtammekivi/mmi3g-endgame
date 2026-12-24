/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strlen=0x0804cc08 memset=0x0804b7cc .rodata=0x09a1ecf0 */
#include "nameCache.h"

enum { TextSize = 224, IsSorted = 1 };

unsigned strlen(const char *text);
int comparePrefix(const char *text, const char *prefix, short length) __asm__("FUN_08277cbc");

int findPrefix(SNameCache *cache, const char *prefix, int length, const char *context) __asm__("FUN_0938f830");

int findPrefix(SNameCache *cache, const char *prefix, int length, const char *context)
{
    char text[TextSize] = "";
    int i;
    if (!cache) {
        printDebprotLine(&g_error, g_file, 744, -1);
        return -1;
    }
    if (cache->m_amount <= 0) {
        printDebprotLine(&g_warning, g_file, 745, cache->m_amount);
        return -1;
    }
    if (!prefix || !*prefix) {
        cache->m_index = 0;
        return 0;
    }
    if (cache->m_amount == 1)
        return 1;
    if (length < 0)
        length = strlen(prefix);
    if (length > TextSize - 1) {
        printDebprotLine(&g_error, g_file, 759, length);
        length = TextSize - 1;
    }
    cache->m_prefix = context;
    for (i = 0; i < cache->m_amount; i++) {
        if (cache->m_read(cache, cache->m_names[i], text, length + 1)) {
            printDebprotLine(&g_error, g_file, 766, cache->m_names[i]);
        } else if (cache->m_state & IsSorted) {
            if (comparePrefix(text, prefix, length) >= 0)
                break;
        } else {
            if (comparePrefix(text, prefix, length) == 0)
                break;
        }
    }
    cache->m_prefix = 0;
    if (i < cache->m_amount) {
        cache->m_index = i;
        return 0;
    }
    return 1;
}
