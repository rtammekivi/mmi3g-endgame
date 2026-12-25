/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/navcore/names */
/* asmtree-syms: sscanf=0x0804b4d8 memset=0x0804b7cc */
#include "CLim.h"
#include "../isdb/CISLitColumns.h"
#include "navNote.h"

extern "C" {
int sscanf(const char *text, const char *format, ...);
void *memset(void *target, int value, unsigned size);
}

extern const char s_noText[] __asm__("s_0991d7d8");
extern const char s_number[] __asm__("s_0991d850");

void copyLitTextRotated(const char *source, char *target, int size, int separator) __asm__("FUN_08cd0238");
void initNote(SNavNote *note) __asm__("FUN_08edda90");
void setPoint(SKdvPoint *point, int x, int y) __asm__("FUN_0827c3b8");
SNavNote *fillNote(SNavNote *note, unsigned short number, const SKdvPoint *point, const char *text, int first, int second,
    int third, int fourth, int fifth) __asm__("FUN_08eddabc");
int parseFlags(const char *text) __asm__("FUN_0938af90");
int writeColumnNote(const CISLitColumns *columns, char *target, int size, int x, int y, char separator, int column)
    __asm__("FUN_08f061fc");
void readPoiFlags(SLimSearch *search, const SLimJob *job) __asm__("FUN_08f06490");

int writeColumnNote(const CISLitColumns *const columns, char *target, int size, int x, int y, char separator, int column)
{
    int index = 34;
    SNavNote note;
    SKdvPoint point;
    initNote(&note);
    setPoint(&point, x, y);
    char text[120];
    text[0] = *s_noText;
    memset(text + 1, 0, sizeof(text) - 1);
    int number = 0;
    int kind = 124;
    if (column == 26 || column == 27) {
        index = column;
        kind = column == 27 ? 5 : 4;
    } else if (columns->m_columns[21].m_text[0]) {
        if (sscanf(columns->m_columns[19].m_text, s_number, &number) == 1) {
            index = 21;
            kind = number + 1281;
        }
    } else if (columns->m_columns[26].m_text[0] || columns->m_columns[32].m_text[0]) {
        index = columns->m_columns[26].m_text[0] ? 26 : 32;
        kind = 4;
        copyLitTextRotated(columns->m_columns[index].m_text, text, sizeof(text), separator);
        number = (unsigned char)text[0] | (unsigned char)text[1] << 8 | (unsigned char)text[2] << 16;
    } else if (columns->m_columns[27].m_text[0] || columns->m_columns[33].m_text[0]) {
        index = columns->m_columns[27].m_text[0] ? 27 : 33;
        if (sscanf(columns->m_columns[index].m_text, s_number, &number) != 1)
            number = 0;
        kind = 5;
    } else if (columns->m_columns[24].m_text[0]) {
        index = 24;
        kind = 3;
    } else if (columns->m_columns[6].m_text[0]) {
        index = 6;
        kind = 16;
    } else if (columns->m_columns[3].m_text[0]) {
        index = 3;
        kind = 2;
    } else if (columns->m_columns[30].m_text[0]) {
        index = 30;
        kind = 2;
    }
    if (kind == 3 || kind == 4 || kind == 5) {
        copyLitTextRotated(columns->m_columns[24].m_text, text, sizeof(text), separator);
        fillNote(&note, kind, &point, text, number, columns->m_areas[2].m_lower.m_x, columns->m_areas[2].m_lower.m_y,
            columns->m_areas[2].m_upper.m_x, columns->m_areas[2].m_upper.m_y);
    } else {
        if ((index != 34 && kind != 124) != 0)
            copyLitTextRotated(columns->m_columns[index].m_text, text, sizeof(text), separator);
        fillNote(&note, kind, &point, text, 0, 0, 0, 0, 0);
    }
    return writeNote(&note, target, size) > 0;
}

void readPoiFlags(SLimSearch *search, const SLimJob *job)
{
    char text[128];
    if (job->m_filter.getText(267, text, sizeof(text)))
        search->m_384[3] = parseFlags(text);
    search->m_384[3] &= 0x298f;
}
