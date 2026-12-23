/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMost.h"

extern const char s_file[] __asm__("s_09918b0c");
extern const char s_twoPositions[] __asm__("s_09918bac");
extern const char s_onePosition[] __asm__("s_09918b90");

int scanText(const char *text, const char *format, ...) __asm__("FUN_08e856e8");
int convertCoordinates(int format, int longitude, int latitude, int targetFormat, int *x, int *y) __asm__("FUN_08e81000");
int updatePosition(STmcPosition *position) __asm__("FUN_0827c314");

int mostReadCorners(const SMostLocation *location, int *kind, STmcPosition *first, STmcPosition *second)
{
    int amount = 0;
    const SMostLocationEntry *firstEntry = 0;
    const SMostLocationEntry *secondEntry = 0;
    if (!location) {
        navTrace(&mostError, s_file, 303, 0);
        return 0;
    }
    if (first)
        *(char *)&first->m_area = amount;
    if (second)
        *(char *)&second->m_area = amount;
    int x;
    int y;
    int secondX;
    int secondY;
    const char *text = mostFindEntry(location, 384, 0, 0);
    int type;
    if (text) {
        type = 3;
    } else {
        text = mostFindEntry(location, 385, 0, 0);
        if (text)
            type = 2;
    }
    if (text) {
        if (*text == 'x') {
            int unusedFirstX;
            int unusedFirstY;
            int unusedLastX;
            int unusedLastY;
            int *firstX = &unusedFirstX;
            int *firstY = &unusedFirstY;
            int *lastX = &unusedLastX;
            int *lastY = &unusedLastY;
            if (first) {
                firstY = &first->m_y;
                firstX = &first->m_x;
            }
            if (second) {
                lastX = &second->m_x;
                lastY = &second->m_y;
            }
            if (scanText(text + 1, s_twoPositions, firstX, firstY, lastX, lastY) != 4) {
                navTrace(&mostError, s_file, 343, 1);
                return 0;
            }
        } else {
            if (scanText(text, s_twoPositions, &x, &y, &secondX, &secondY) != 4) {
                navTrace(&mostError, s_file, 349, 1);
                return 0;
            }
            if (first)
                convertCoordinates(5, x, y, 3, &first->m_x, &first->m_y);
            if (second)
                convertCoordinates(5, secondX, secondY, 3, &second->m_x, &second->m_y);
        }
        if (first)
            updatePosition(first);
        if (second)
            updatePosition(second);
        if (kind)
            *kind = type;
        return 2;
    }
    if (kind)
        *kind = 0;
    int i;
    for (i = 0; i < 8 && location->m_entries[i].m_kind != 124; i++)
        ;
    if (i < 8)
        firstEntry = &location->m_entries[i];
    if (!firstEntry)
        navTrace(&mostWarning, s_file, 378, 1);
    for (i++; i < 8 && location->m_entries[i].m_kind != 124; i++)
        ;
    if (i < 8)
        secondEntry = &location->m_entries[i];
    if (!secondEntry)
        navTrace(&mostNotice, s_file, 385, 2);
    if (firstEntry) {
        if (first) {
            if (*firstEntry->m_text == 'x') {
                if (scanText(firstEntry->m_text + 1, s_onePosition, &first->m_x, &first->m_y) != 2) {
                    navTrace(&mostError, s_file, 393, 1);
                    return 0;
                }
            } else {
                if (scanText(firstEntry->m_text, s_onePosition, &x, &y) != 2) {
                    navTrace(&mostError, s_file, 397, 1);
                    return 0;
                }
                convertCoordinates(5, x, y, 3, &first->m_x, &first->m_y);
            }
            updatePosition(first);
            amount = 1;
        }
        if (kind)
            *kind = 1;
    }
    if (secondEntry) {
        if (second) {
            if (*secondEntry->m_text == 'x') {
                if (scanText(secondEntry->m_text + 1, s_onePosition, &second->m_x, &second->m_y) != 2) {
                    navTrace(&mostError, s_file, 415, 1);
                    return 1;
                }
            } else {
                if (scanText(secondEntry->m_text, s_onePosition, &x, &y) != 2) {
                    navTrace(&mostError, s_file, 419, 1);
                    return 1;
                }
                convertCoordinates(5, x, y, 3, &second->m_x, &second->m_y);
            }
            updatePosition(second);
            amount++;
        }
        if (kind)
            *kind = 3;
    }
    return amount;
}
