/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "mmiMost.h"

extern const char s_file[] __asm__("s_09918b0c");
extern const char s_two[] __asm__("s_09918b90");
extern const char s_four[] __asm__("s_09918bac");
extern const char s_badPosition[] __asm__("s_09918b98");

int parseText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");
void fromScreen(int x, int y, STmcPosition *position) __asm__("FUN_08ed815c");
int convertCoordinates(int format, int longitude, int latitude, int targetFormat, int *x, int *y) __asm__("FUN_08e81000");
int initScale(STmcPosition *position) __asm__("FUN_0827c314");

int mostReadScreenPosition(STmcPosition *position, const SMostLocation *location)
{
    if (!position) {
        navTrace(&mostError, s_file, 168, 0);
        return -1;
    }
    if (!location) {
        navTrace(&mostError, s_file, 169, 0);
        return -1;
    }
    const char *text = mostFindEntry(location, 266, 0, 0);
    *position = tmcNoPosition;
    if (!text)
        return -1;
    if (*text == 'x') {
        if (parseText(text + 1, s_two, &position->m_x, &position->m_y) != 2) {
            navTrace(&mostNotice, s_badPosition);
            return -2;
        }
    } else {
        int x;
        int y;
        if (parseText(text, s_two, &x, &y) == 2) {
            fromScreen(x, y, position);
        } else {
            navTrace(&mostNotice, s_badPosition);
            return -2;
        }
    }
    *(char *)(&position->m_area) = 0;
    initScale(position);
    return 0;
}

int mostReadPosition(STmcPosition *position, const SMostLocation *location, int kind)
{
    if (!position) {
        navTrace(&mostError, s_file, 222, 0);
        return -1;
    }
    if (!location) {
        navTrace(&mostError, s_file, 223, 0);
        return -1;
    }
    const char *text = mostFindEntry(location, kind, 0, 0);
    *position = tmcNoPosition;
    if (!text)
        return -1;
    if (*text == 'x') {
        if (parseText(text + 1, s_two, &position->m_x, &position->m_y) != 2) {
            navTrace(&mostNotice, s_badPosition);
            return -2;
        }
    } else {
        int x;
        int y;
        if (parseText(text, s_two, &x, &y) == 2) {
            fromScreen(x, y, position);
        } else {
            navTrace(&mostNotice, s_badPosition);
            return -2;
        }
    }
    *(char *)(&position->m_area) = 0;
    initScale(position);
    return 0;
}

#define IS_ADDITION(kind) ((kind) >= 125 && (kind) <= 127)
#define IS_USER(kind) ((kind) >= 16384 && (kind) < 20480)
#define IS_ATTRIBUTE(kind) (IS_ADDITION(kind) || (kind) == 512 || (kind) == 513 || (kind) == 267 || IS_USER(kind))

const SMostLocationEntry *mostLastEntry(const SMostLocation *location, int *kind, const SMostLocationEntry **entry,
    const SMostLocationEntry **addition)
{
    if (entry)
        *entry = 0;
    if (addition)
        *addition = 0;
    if (kind)
        *kind = 0;
    int amount;
    for (amount = 0; amount < 8 && location->m_entries[amount].m_kind > 0; amount++)
        ;
    if (!amount)
        return 0;
    amount--;
    int i;
    for (i = amount; i >= 0 && IS_ATTRIBUTE(location->m_entries[i].m_kind); i--)
        ;
    if (i < 0)
        return 0;
    if (kind)
        *kind = location->m_entries[i].m_kind;
    if (entry)
        *entry = &location->m_entries[i];
    if (amount != i) {
        if (addition) {
            if (IS_ADDITION(location->m_entries[i + 1].m_kind) || IS_USER(location->m_entries[i + 1].m_kind))
                *addition = &location->m_entries[i + 1];
        }
    }
    return &location->m_entries[i];
}
