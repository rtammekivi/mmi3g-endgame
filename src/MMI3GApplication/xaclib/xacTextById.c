/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-gcse -fno-rerun-cse-after-loop -fno-cse-follow-jumps -fno-cse-skip-blocks -fno-optimize-sibling-calls */

#include "xacTrace.h"

typedef struct SXacText SXacText;

extern char g_textMutex[] __asm__("d_09437f3c");
extern char g_textCountryMutex[] __asm__("d_09437f64");

unsigned xacReadNumber(const char *data, int size) __asm__("FUN_08277f3c");
const char *xacStringTable(void) __asm__("FUN_082825c8");
const char *xacGetStringEntry(const char *table, int index) __asm__("FUN_0828260c");
int xacGetTextById(const int *id, SXacText *text) __asm__("FUN_0828266c");
int xacGetTextCountry(const int *id, int *country) __asm__("FUN_082826f0");
int xacReadText(SXacText *text, int offset) __asm__("FUN_08282c48");
int xacSetCountry(int *country, int value) __asm__("FUN_08285d32");

int xacGetTextById(const int *id, SXacText *text)
{
    int none = -1;
    int offset;
    const char *entry;
    if (!id || !text)
        return none;
    offset = none;
    xacLock(g_textMutex);
    entry = xacGetStringEntry(xacStringTable(), *id);
    if (entry)
        offset = xacReadNumber(entry + 2, 4);
    xacUnlock(g_textMutex, 145);
    return xacReadText(text, offset);
}

int xacGetTextCountry(const int *id, int *country)
{
    int none = 0;
    int value;
    const char *entry;
    if (!id || !country)
        return -1;
    value = none;
    xacLock(g_textCountryMutex);
    entry = xacGetStringEntry(xacStringTable(), *id);
    if (entry)
        value = xacReadNumber(entry, 2);
    xacUnlock(g_textCountryMutex, 122);
    return xacSetCountry(country, value);
}
