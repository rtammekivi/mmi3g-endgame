/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostLocin.h"

extern const char s_file[] __asm__("s_09919e04");
extern const char s_noCountry[] __asm__("s_09919fc4");
extern const char s_unknownMode[] __asm__("s_09919fe0");
extern const int cityNames[] __asm__("s_0991a008");
extern const int crossingNames[] __asm__("s_0991a014");
extern const int streetNames[] __asm__("s_0991a020");
extern int nameCache[] __asm__("d_09d2e608");

void *allocateNames(int *cache, int size) __asm__("FUN_09390028");
int initNames(SMostLocin *locin, void *names, int size, int amount, int isSorted, int (*compare)(void)) __asm__("FUN_0938ea50");
int compareNames(void) __asm__("FUN_0938fdbc");
int selectCountry(const char *name, int kind) __asm__("FUN_09390d78");
int getCountry(void) __asm__("FUN_09390b4c");
int getCurrentArea(void) __asm__("FUN_09390b28");
void addCities(SMostLocin *locin, int country, int area, int (*isUsed)(int), int kind) __asm__("FUN_0938eb40");
void addStreets(SMostLocin *locin, const void *names, int (*isUsed)(int), int (*isValid)(int)) __asm__("FUN_0938ebd0");
int isCity(int name) __asm__("FUN_08ef2fd4");
int isStreet(int name) __asm__("FUN_08ef3034");
int isStreetValid(int name) __asm__("FUN_08ef3090");
int isCrossing(int name) __asm__("FUN_08ef30f8");

int mostReadMode(const SMostLocation *location, int *mode, const SMostLocationEntry **entry, const SMostLocationEntry **addition)
    __asm__("FUN_08ef736c");

#define IS_TARGET(kind) (((kind) >= 17 && (kind) <= 97) || ((kind) >= 1281 && (kind) <= 4095) || ((kind) >= 1024 && (kind) <= 1279))
#define IS_USER(kind) ((kind) >= 16384 && (kind) < 20480)

int mostReadMode(const SMostLocation *location, int *mode, const SMostLocationEntry **entry, const SMostLocationEntry **addition)
{
    int hasCity = 0;
    int hasStreet = 0;
    int kind = 0;
    int hasPosition = 0;
    if (entry)
        *entry = 0;
    if (addition)
        *addition = 0;
    for (int i = 0; i < 8 && location->m_entries[i].m_kind; i++) {
        switch (location->m_entries[i].m_kind) {
        case 1:
            hasCity = 1;
            break;
        case 2:
            hasStreet = 1;
            break;
        case 124:
            hasPosition = 1;
            break;
        case 383:
            hasCity = 1;
            break;
        default:
            if (!IS_TARGET(location->m_entries[i].m_kind))
                break;
        case 1280:
        case 1281:
            kind = location->m_entries[i].m_kind;
            if (entry)
                *entry = &location->m_entries[i];
            if (addition && i < 7 && IS_USER(location->m_entries[i + 1].m_kind))
                *addition = &location->m_entries[i + 1];
            break;
        }
    }
    if (mode) {
        *mode = 0;
        if (hasPosition)
            *mode = 1;
        else if (hasStreet)
            *mode = 2;
        else if (hasCity)
            *mode = 3;
        else
            *mode = 1;
    }
    return kind;
}

int mostInitLocin(const SMostLocation *location, const void *names, SMostLocin *locin, int mode)
{
    int isSorted = 0;
    void *data = allocateNames(nameCache, 1396);
    if (!data) {
        navTrace(&mostError, s_file, 735, -100);
        return -100;
    }
    switch (mode) {
    case 0:
        if (initNames(locin, data, 1396, 128, isSorted, 0)) {
            navTrace(&mostError, s_file, 740, -1);
            return -1;
        }
        break;
    case 2:
        if (initNames(locin, data, 1396, 128, mostGlobals.m_12[5] & 1, compareNames)) {
            navTrace(&mostError, s_file, 744, -1);
            return -1;
        }
        if (location) {
            const char *country = mostFindEntry(location, 1, 0, 0);
            if (country && *country)
                selectCountry(country, 0);
            else
                navTrace(&mostWarning, s_noCountry);
            addCities(locin, getCountry(), getCurrentArea(), isCity, 0);
            locin->m_names = cityNames;
        }
        break;
    case 16:
        if (initNames(locin, data, 1396, 128, isSorted, 0)) {
            navTrace(&mostError, s_file, 760, -1);
            return -1;
        }
        if (names) {
            addStreets(locin, names, isCrossing, 0);
            locin->m_names = crossingNames;
        }
        break;
    case 3:
    case 4:
    case 5:
        if (initNames(locin, data, 1396, 128, mostGlobals.m_12[5] & 1 ? 3 : 2, compareNames)) {
            navTrace(&mostError, s_file, 771, -1);
            return -1;
        }
        if (names) {
            addStreets(locin, names, isStreet, isStreetValid);
            locin->m_names = streetNames;
        }
        break;
    default:
        navTrace(&mostWarning, s_unknownMode);
        if (initNames(locin, data, 1396, 128, 0, 0)) {
            navTrace(&mostError, s_file, 781, -1);
            return -1;
        }
        break;
    }
    return 0;
}
