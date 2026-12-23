/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 strcpy=0x08048cd0 */
#include "mmiMost.h"

char *strcpy(char *target, const char *source);

extern const char s_file[] __asm__("s_09918dc0");
extern const char s_two[] __asm__("s_09918e30");
extern const char s_noNameType[] __asm__("s_09918e48");
extern const char s_function[] __asm__("s_09918e68");

void toScreen(const STmcPosition *position, int *x, int *y) __asm__("FUN_08ed8134");
int formatText(char *buffer, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int isValidId(int id) __asm__("FUN_08282790");
int readWayLevel(int way, int *level) __asm__("FUN_0827a0f0");

void mostClearDestination(SMostDestination *destination) __asm__("FUN_08ef2aa0");
void mostSetCountry(SMostDestination *destination, const char *text, int value) __asm__("FUN_08ef2bac");
int mostSetCity(SMostDestination *destination, const char *text, const char *addition, int value) __asm__("FUN_08ef2bec");
int mostCutDestination(SMostDestination *destination, int kind, int isComplete) __asm__("FUN_08ef2c60");
int mostSetEntry(SMostLocation *location, const char *text, int value, int kind) __asm__("FUN_08ef2d04");
int mostSetGeoPosition(SMostLocation *location, const STmcPosition *position) __asm__("FUN_08ef2dd4");
int mostSetPosition(SMostDestination *destination, const STmcPosition *position, const STmcPosition *first,
    const STmcPosition *second) __asm__("FUN_08ef2e94");
int mostIsStreet(int way) __asm__("FUN_08ef2fd4");

void mostClearDestination(SMostDestination *destination)
{
    destination->m_48 = 0;
    destination->m_50 = 0;
    destination->m_52 = 0;
    destination->m_54 = 0;
    destination->m_120 = -1;
    destination->m_position = tmcNoPosition;
    destination->m_roadPosition = tmcNoPosition;
    destination->m_firstCorner = tmcNoPosition;
    destination->m_secondCorner = tmcNoPosition;
    destination->m_124 = 0;
    destination->m_126 = 0;
    destination->m_location.m_entries[0].m_kind = 0;
}

const char *mostFindEntry(const SMostLocation *location, int kind, const SMostLocationEntry **entry,
    const SMostLocationEntry **addition)
{
    int i = 0;
    const SMostLocationEntry *found = 0;
    if (entry)
        *entry = 0;
    if (addition)
        *addition = 0;
    if (kind > 0) {
        for (i = 0; i < 8 && location->m_entries[i].m_kind > 0; i++) {
            if (location->m_entries[i].m_kind == kind) {
                found = &location->m_entries[i];
                break;
            }
        }
    } else if (location->m_entries[0].m_kind > 0) {
        found = &location->m_entries[0];
    }
    if (!found)
        return 0;
    if (entry)
        *entry = found;
    if (addition && i < 7) {
        if (found[1].m_kind >= 125 && found[1].m_kind <= 127)
            *addition = found + 1;
    }
    return found->m_text;
}

void mostSetCountry(SMostDestination *destination, const char *text, int value)
{
    SMostLocationEntry *entry = destination->m_location.m_entries;
    strcpy(entry->m_text, text);
    entry->m_kind = 1;
    entry->m_value = value;
    entry++;
    entry->m_kind = 0;
}

int mostSetCity(SMostDestination *destination, const char *text, const char *addition, int value)
{
    SMostLocationEntry *entry;
    if (destination->m_location.m_entries[0].m_kind == 1)
        entry = &destination->m_location.m_entries[1];
    else
        entry = &destination->m_location.m_entries[0];
    strcpy(entry->m_text, text);
    entry->m_kind = 2;
    entry->m_value = value;
    entry++;
    if (addition) {
        strcpy(entry->m_text, addition);
        entry->m_kind = 127;
        entry->m_value = 0;
        entry++;
    }
    entry->m_kind = 0;
    return 0;
}

int mostCutDestination(SMostDestination *destination, int kind, int isComplete)
{
    if (isComplete) {
        destination->m_position = tmcNoPosition;
        destination->m_roadPosition = tmcNoPosition;
        destination->m_126 = 0;
        destination->m_124 = 0;
        destination->m_54 = 0;
        destination->m_52 = 0;
    }
    int i;
    for (i = 0; i < 8 && destination->m_location.m_entries[i].m_kind && destination->m_location.m_entries[i].m_kind != kind; i++)
        ;
    if (i > 7) {
        navTrace(&mostError, s_file, 534, i);
        return -1;
    }
    i++;
    if (i <= 7)
        destination->m_location.m_entries[i].m_kind = 0;
    return 0;
}

int mostSetEntry(SMostLocation *location, const char *text, int value, int kind)
{
    int i;
    if (kind >= 125 && kind <= 127) {
        for (i = 0; i < 8 && location->m_entries[i].m_kind; i++)
            ;
    } else {
        for (i = 0; i < 8 && location->m_entries[i].m_kind && location->m_entries[i].m_kind != kind; i++)
            ;
    }
    if (i > 7) {
        navTrace(&mostError, s_file, 569, i);
        return -1;
    }
    SMostLocationEntry *entry = &location->m_entries[i];
    strcpy(entry->m_text, text);
    entry->m_kind = kind;
    entry->m_value = value;
    i++;
    if (i <= 7)
        location->m_entries[i].m_kind = 0;
    return 0;
}

int mostSetGeoPosition(SMostLocation *location, const STmcPosition *position)
{
    if (!location) {
        navTrace(&mostError, s_file, 646, -1);
        return -1;
    }
    if (!position) {
        navTrace(&mostError, s_file, 647, -2);
        return -2;
    }
    char text[128];
    int x;
    int y;
    toScreen(position, &x, &y);
    formatText(text, sizeof(text), s_two, x, y);
    return mostSetEntry(location, text, 0, 124);
}

int mostSetPosition(SMostDestination *destination, const STmcPosition *position, const STmcPosition *first,
    const STmcPosition *second)
{
    if (!destination || !position) {
        navTrace(&mostError, s_file, 701, 0);
        return -1;
    }
    destination->m_position = *position;
    destination->m_roadPosition = tmcNoPosition;
    if (first && second && (first->m_x || first->m_y) && (second->m_x || second->m_y)) {
        destination->m_firstCorner = *first;
        destination->m_secondCorner = *second;
    } else {
        destination->m_firstCorner = tmcNoPosition;
        destination->m_secondCorner = tmcNoPosition;
    }
    int i;
    for (i = 0; i < 8 && destination->m_location.m_entries[i].m_kind && destination->m_location.m_entries[i].m_kind != 124; i++)
        ;
    if (i > 7) {
        navTrace(&mostError, s_file, 720, i);
        return -2;
    }
    SMostLocationEntry *entry = &destination->m_location.m_entries[i];
    int x;
    int y;
    toScreen(position, &x, &y);
    formatText(entry->m_text, sizeof(entry->m_text), s_two, x, y);
    entry->m_kind = 124;
    i++;
    if (i <= 7)
        destination->m_location.m_entries[i].m_kind = 0;
    return 0;
}

int mostIsStreet(int way)
{
    int level;
    if (!isValidId(way))
        return 0;
    if (readWayLevel(way, &level) == -1) {
        navTrace(&mostWarning, s_noNameType, s_function, way);
        return 0;
    }
    return level >= 8 && level <= 10;
}
