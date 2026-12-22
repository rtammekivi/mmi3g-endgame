#ifndef TMCTABLECURSOR_H
#define TMCTABLECURSOR_H

enum { TMC_CURSOR_END, TMC_CURSOR_FIRST, TMC_CURSOR_NEXT, TMC_CURSOR_DEFAULT };

typedef struct TmcTableRecord {
    unsigned char m_reserved;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_minor;
    unsigned char m_major;
    unsigned char m_version;
    unsigned char m_data[26];
    char m_name[460];
} TmcTableRecord;

typedef struct TmcTableCursor {
    int m_table;
    int m_state;
    int m_position[6];
    TmcTableRecord m_record;
} TmcTableCursor;

typedef struct TmcTableVersion {
    int m_country;
    int m_table;
    short m_major;
    short m_majorVersion;
    short m_minor;
    short m_minorVersion;
} TmcTableVersion;

void tmcOpenTables(TmcTableCursor *cursor) __asm__("FUN_082585d4");
void tmcOpenTable(TmcTableCursor *cursor, int kind) __asm__("FUN_08258614");
int tmcReadTable(TmcTableCursor *cursor) __asm__("FUN_08258674");
int tmcNextTable(TmcTableCursor *cursor) __asm__("FUN_082586c8");
int tmcCurrentTable(TmcTableCursor *cursor, int advance) __asm__("FUN_0825879c");
int tmcTableLanguage(int country, int table, char *text, int *area) __asm__("FUN_08255e9c");
int tmcTableOfPosition(void *context, int *country, int *table) __asm__("FUN_08256018");
int tmcHasTable(void *context, int country, int table) __asm__("FUN_082560f0");
void tmcReadTableVersion(TmcTableVersion *version) __asm__("FUN_08256154");
int tmcHasUsableTable(int country, int table) __asm__("FUN_08256284");

#endif
