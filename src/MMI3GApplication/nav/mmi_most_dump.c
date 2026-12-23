/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostOrder.h"

extern const char s_file[] __asm__("s_0991a3f0");
extern const char s_location[] __asm__("s_0991a464");
extern const char s_locationEntry[] __asm__("s_0991a478");
extern const char s_locationEnd[] __asm__("s_0991a488");
extern const char s_items[] __asm__("s_0991a49c");
extern const char s_empty[] __asm__("s_0991a4ac");
extern const char s_options[] __asm__("s_0991a4b0");
extern const char s_item[] __asm__("s_0991a4c4");
extern const char s_languageId[] __asm__("s_0991a534");
extern const char s_result[] __asm__("s_0991a8f0");
extern const char s_extendedDestination[] __asm__("s_0991abbc");
extern const char s_nextDestination[] __asm__("s_0991abf0");
extern const char s_stampedDestination[] __asm__("s_0991ac24");
extern const char s_finalDestination[] __asm__("s_0991ac5c");
extern const char *optionNames[3] __asm__("d_09a5c100");
extern const char *itemOptionNames[7] __asm__("d_09a5c10c");

typedef struct SMostListFlags {
    unsigned m_0 : 5;
    unsigned m_5 : 1;
    unsigned m_6 : 1;
    unsigned m_7 : 25;
} SMostListFlags;

#define HAS(flags, bit) ((flags) >> (bit) & 1)

void openTrace(CTmcTraceLevel *level) __asm__("FUN_08e8332c");
void closeTrace(CTmcTraceLevel *level) __asm__("FUN_08e83348");

void mostDumpLocation(const SMostLocation *location, CTmcTraceLevel *level) __asm__("FUN_08ef8460");
void mostDumpTexts(const SMostTextList *list, CTmcTraceLevel *level) __asm__("FUN_08ef8518");
void mostDumpLanguage(const SMostLanguageId *language, CTmcTraceLevel *level) __asm__("FUN_08ef8714");
void mostDumpRequest(const SMostOrder *request, CTmcTraceLevel *level) __asm__("FUN_08ef9858");

void mostDumpLocation(const SMostLocation *location, CTmcTraceLevel *level)
{
    if (!location || !level) {
        navTrace(&mostError, s_file, 91, -1);
        return;
    }
    navTrace(level, s_location);
    for (int i = 0; i < 8 && location->m_entries[i].m_kind; i++) {
        const SMostLocationEntry *entry = &location->m_entries[i];
        navTrace(level, s_locationEntry, entry->m_kind, entry->m_text, entry->m_value);
    }
    navTrace(level, s_locationEnd, location->m_1088, location->m_1092);
}

void mostDumpTexts(const SMostTextList *list, CTmcTraceLevel *level)
{
    const SMostText *text = (const SMostText *)list->m_data;
    navTrace(level, s_items, list->m_amount);
    navTrace(level, s_options, ((const SMostListFlags *)&list->m_flags)->m_6 ? optionNames[0] : s_empty, ((const SMostListFlags *)&list->m_flags)->m_5 ? optionNames[1] : s_empty,
        list->m_flags & ~96 ? optionNames[2] : s_empty);
    for (int i = 0; i < list->m_amount; i++) {
        navTrace(level, s_item, text->m_text, text->m_value, text->m_4 & 128 ? itemOptionNames[0] : s_empty,
            HAS((unsigned char)text->m_4, 6) ? itemOptionNames[1] : s_empty, HAS((unsigned char)text->m_4, 5) ? itemOptionNames[2] : s_empty,
            HAS((unsigned char)text->m_4, 4) ? itemOptionNames[3] : s_empty, HAS((unsigned char)text->m_4, 3) ? itemOptionNames[4] : s_empty,
            HAS((unsigned char)text->m_4, 2) ? itemOptionNames[5] : s_empty, text->m_4 & 3 ? itemOptionNames[6] : s_empty);
        text = (const SMostText *)((const char *)text + text->m_size);
    }
}

void mostDumpLanguage(const SMostLanguageId *language, CTmcTraceLevel *level)
{
    if (!language || !level) {
        navTrace(&mostError, s_file, 213, -1);
        return;
    }
    navTrace(level, s_languageId, language->m_high, language->m_low, language->m_country);
}

void mostDumpRequest(const SMostOrder *request, CTmcTraceLevel *level)
{
    if (!request || !level) {
        navTrace(&mostError, s_file, 831, -1);
        return;
    }
    navTrace(level, s_result, request->m_id, request->m_type);
    openTrace(level);
    switch (request->m_type) {
    case 268:
        navTrace(level, s_extendedDestination, request->m_values[1], request->m_values[3], request->m_values[2], request->m_values[4],
            request->m_values[5]);
        break;
    case 222:
        navTrace(level, s_nextDestination, request->m_values[1], request->m_values[3], request->m_values[2], request->m_values[4],
            request->m_values[5]);
        break;
    case 225:
        navTrace(level, s_stampedDestination, request->m_values[2], request->m_values[3], request->m_values[5], request->m_values[4],
            request->m_values[6], request->m_values[7]);
        break;
    case 223:
        navTrace(level, s_finalDestination, request->m_values[1], request->m_values[3], request->m_values[2], request->m_values[4],
            request->m_values[5]);
        break;
    }
    closeTrace(level);
}
