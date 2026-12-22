/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc */
#include "tmcTableCursor.h"
#include "tmcSourceDriver.h"

extern void *memset(void *data, int value, unsigned size);

typedef struct TmcTableLanguage {
    unsigned char m_country;
    unsigned char m_table;
    char m_text[2];
    int m_area;
} TmcTableLanguage;

extern TmcTableLanguage s_languages[32] __asm__("d_09c8e170");
extern int s_languagesSession __asm__("d_09c8e270");
extern const int s_configuration[] __asm__("d_098749ac");
extern TmcReceiver *const activeReceiver __asm__("d_09874968");
extern const char s_defaultKey[] __asm__("FUN_08261030");

int databaseSession(void) __asm__("FUN_08ea45cc");
int areaOfName(const char *name) __asm__("FUN_0827cde4");
int positionArea(void *context) __asm__("FUN_08261bbc");
int activeTableKind(void) __asm__("FUN_082562e8");
void readTableVersion(TmcTableVersion *version, int country, int table) __asm__("FUN_0825621c");
int firstRecord(int *position, TmcTableRecord *record) __asm__("FUN_08276520");
int findRecord(int *position, const char *key, TmcTableRecord *record) __asm__("FUN_08276494");
int nextRecord(int *position, TmcTableRecord *record) __asm__("FUN_0827653c");

static __inline__ int isEqual(const int left, const int right)
{
    return left == right;
}

static __inline__ int hasName(const TmcTableRecord *const record)
{
    return record->m_name != 0;
}

int tmcTableLanguage(int country, int table, char *text, int *area)
{
    const int session = databaseSession();
    TmcTableLanguage *language;
    if (session != s_languagesSession) {
        memset(s_languages, 0, sizeof(s_languages));
        s_languagesSession = session;
    }
    language = &s_languages[(country ^ table) & 31];
    if (language->m_country != country || language->m_table != table) {
        TmcTableCursor cursor;
        int found;
        tmcOpenTables(&cursor);
        found = 0;
        while (tmcNextTable(&cursor)) {
            const TmcTableRecord *const record = &cursor.m_record;
            if (country == record->m_country) {
                if (isEqual(table, cursor.m_record.m_table) & hasName(record)) {
                    language->m_country = country;
                    language->m_table = table;
                    language->m_text[0] = record->m_name[0];
                    language->m_text[1] = record->m_name[1];
                    language->m_area = areaOfName(record->m_name);
                    found = 1;
                    break;
                }
            }
        }
        if (!found) {
            language->m_country = country;
            language->m_table = table;
            language->m_text[0] = 0;
            language->m_text[1] = 0;
            language->m_area = 0;
        }
    }
    if (area)
        *area = language->m_area;
    if (text) {
        text[0] = language->m_text[0];
        text[1] = language->m_text[1];
        text[2] = 0;
    }
    return (language->m_text[0] << 8) + language->m_text[1];
}

int tmcTableOfPosition(void *context, int *country, int *table)
{
    const int area = positionArea(context);
    int foundCountry;
    int foundTable;
    TmcTableCursor cursor;
    if (!area)
        return 0;
    foundCountry = -1;
    foundTable = -1;
    if (country)
        *country = -1;
    if (table)
        *table = -1;
    tmcOpenTables(&cursor);
    while (tmcNextTable(&cursor)) {
        const TmcTableRecord *const record = &cursor.m_record;
        if (record->m_name && areaOfName(record->m_name) == area) {
            if ((foundCountry != -1 && foundCountry != cursor.m_record.m_country)
                || (foundTable != -1 && foundTable != cursor.m_record.m_table))
                return 0;
            foundCountry = record->m_country;
            foundTable = record->m_table;
        }
    }
    if (country)
        *country = foundCountry;
    if (table)
        *table = foundTable;
    return foundTable > 0 && foundCountry > 0;
}

int tmcHasTable(void *context, int country, int table)
{
    TmcTableCursor cursor;
    tmcOpenTable(&cursor, activeTableKind());
    while (tmcNextTable(&cursor)) {
        if (country == cursor.m_record.m_country && table == cursor.m_record.m_table)
            return 1;
    }
    return 0;
}

void tmcReadTableVersion(TmcTableVersion *version)
{
    TmcTableCursor cursor;
    version->m_majorVersion = -1;
    version->m_major = -1;
    version->m_minorVersion = -1;
    version->m_minor = -1;
    tmcOpenTables(&cursor);
    while (tmcNextTable(&cursor)) {
        const TmcTableRecord *const record = &cursor.m_record;
        if (version->m_country == record->m_country && version->m_table == record->m_table) {
            if (version->m_majorVersion < record->m_version && record->m_major) {
                version->m_major = record->m_major;
                version->m_majorVersion = record->m_version;
            }
            if (version->m_minorVersion < record->m_version && record->m_minor) {
                version->m_minor = record->m_minor;
                version->m_minorVersion = record->m_version;
            }
        }
    }
}

int tmcHasUsableTable(int country, int table)
{
    int result = 0;
    switch (s_configuration[12]) {
    case 2: {
        TmcTableVersion version;
        readTableVersion(&version, country, table);
        switch (version.m_minor) {
        case 1:
            break;
        default:
            if (activeReceiver->m_state != 1)
                break;
        case 2:
            result = 1;
            break;
        }
        break;
    }
    case 3:
        result = 1;
        break;
    }
    return result;
}

int tmcNextTable(TmcTableCursor *cursor)
{
    do {
        switch (cursor->m_state) {
        case TMC_CURSOR_FIRST:
            if (firstRecord(cursor->m_position, &cursor->m_record) > 0) {
                cursor->m_state = TMC_CURSOR_NEXT;
                break;
            }
            if (findRecord(cursor->m_position, s_defaultKey, &cursor->m_record) > 0) {
                cursor->m_state = TMC_CURSOR_DEFAULT;
                break;
            }
            cursor->m_state = TMC_CURSOR_END;
            return 0;
        case TMC_CURSOR_NEXT:
            if (nextRecord(cursor->m_position, &cursor->m_record) > 0)
                break;
            if (findRecord(cursor->m_position, s_defaultKey, &cursor->m_record) > 0) {
                cursor->m_state = TMC_CURSOR_DEFAULT;
                break;
            }
            cursor->m_state = TMC_CURSOR_END;
            return 0;
        case TMC_CURSOR_DEFAULT:
            if (nextRecord(cursor->m_position, &cursor->m_record) > 0)
                break;
            cursor->m_state = TMC_CURSOR_END;
            return 0;
        case TMC_CURSOR_END:
            return 0;
        }
    } while (!tmcReadTable(cursor));
    return 1;
}

int tmcCurrentTable(TmcTableCursor *cursor, int advance)
{
    for (;;) {
        if (!cursor->m_table)
            return 0;
        switch (cursor->m_state) {
        case TMC_CURSOR_END:
        case TMC_CURSOR_DEFAULT:
            return cursor->m_table;
        case TMC_CURSOR_FIRST:
        case TMC_CURSOR_NEXT:
            if (advance && tmcNextTable(cursor))
                continue;
            return 0;
        default:
            return 0;
        }
    }
}
