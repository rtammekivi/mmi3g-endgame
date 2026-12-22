/* cflags: -std=gnu99 -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/xaclib */

#include "xacEndian.h"
#include "xacTrace.h"

typedef struct {
    int m_reserved;
    char *m_buffer;
    const char *m_end;
    int m_line;
    const char *m_token;
    int m_size;
    const char *m_position;
} SXacIniReader;

typedef struct {
    char m_section[65];
    char m_key[65];
    char m_value[65];
} SXacIniEntry;

extern const char s_newLine[] __asm__("d_09437bf4");

const char *xacFindCharacter(const char *text, int character, int size) __asm__("FUN_08281eac");
const char *xacFindAny(const char *text, const char *characters, int size) __asm__("FUN_08281ee4");
const char *xacSkipAll(const char *text, const char *characters, int size) __asm__("FUN_08281f3c");
void xacCopyRange(char *to, int size, const char *from, const char *end) __asm__("FUN_08281f98");
int xacReadIniEntry(SXacIniReader *reader, SXacIniEntry *entry) __asm__("FUN_08281fdc");

int xacReadIniEntry(SXacIniReader *reader, SXacIniEntry *entry)
{
    unsigned char first;
    const char *position, *end, *next, *start, *text;
    if (!reader || !entry)
        return -1;
    entry->m_section[0] = 0;
    entry->m_key[0] = 0;
    entry->m_value[0] = 0;
    text = reader->m_position;
    if (!text || !reader->m_token || !(end = reader->m_end))
        return -1;
    position = text;
    if (position >= end)
        return -1;
    if ((first = *text) == ' ')
        return -1;
    if (first == '[') {
        reader->m_token = ++position;
        position = xacFindCharacter(position, ']', 64);
        if (!position || position >= end)
            return -1;
        xacCopyRange(entry->m_section, 65, reader->m_token, position);
        next = xacFindAny(position + 1, s_newLine, 0);
        if (!next || next >= end)
            return -1;
        position = xacSkipAll(next, s_newLine, 2);
        if (!position || position >= end)
            return -1;
    } else {
        next = xacFindCharacter(reader->m_token, ']', 64);
        if (!next || next >= end)
            return -1;
        xacCopyRange(entry->m_section, 65, reader->m_token, next);
    }
    start = position;
    position = xacFindCharacter(position, '=', 64);
    if (!position || position >= end)
        return -1;
    xacCopyRange(entry->m_key, 65, start, position);
    start = ++position;
    position = xacFindAny(position, s_newLine, 64);
    if (!position || position >= end)
        return -1;
    xacCopyRange(entry->m_value, 65, start, position);
    next = xacSkipAll(position, s_newLine, 2);
    if (!next || next > end)
        return -1;
    reader->m_position = next;
    return 0;
}
