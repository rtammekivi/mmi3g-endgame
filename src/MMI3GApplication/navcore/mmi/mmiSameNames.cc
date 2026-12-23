/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiLibrary.h"

enum { MAX_TEXT = 224, MAX_NAMES = 5, LEVEL_CITY = 8, ANY_LANGUAGE = -1 };

struct SNameIterator {
    int m_values[979];
};

struct SShortNames {
    short m_count;
    short m_names[19];
};

extern "C" int strcmp(const char *first, const char *second);

int readGroupNames(unsigned name, char *flags, unsigned *names, int size, short *count) __asm__("FUN_0827a254");
unsigned parentName(unsigned name, int level, int language, int flags) __asm__("FUN_08eda128");
int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
short shortName(unsigned name) __asm__("FUN_082827ec");
int openShortNames(SNameIterator *list, const short *names, int count) __asm__("FUN_08f480b0");
int seekName(SNameIterator *list, unsigned name) __asm__("FUN_08f48b44");
int isStreetName(unsigned name) __asm__("FUN_08ed8b7c");
unsigned nextListName(SNameIterator *list, SNameFilter filter) __asm__("FUN_08ed8894");
unsigned previousListName(SNameIterator *list, SNameFilter filter) __asm__("FUN_08ed88e8");
int addSameNames(unsigned *names, int count, int size) __asm__("FUN_08eda1f0");

int addSameNames(unsigned *names, int count, int size)
{
    char flags;
    short total;
    unsigned cities[MAX_NAMES];
    char cityTexts[MAX_NAMES][MAX_TEXT];
    char cityText[MAX_TEXT];
    char text[MAX_TEXT];
    char otherText[MAX_TEXT];
    SNameIterator list;
    SShortNames shortNames;
    int i;
    int j;
    if (readGroupNames(names[0], &flags, names + count, (short)(size - count), &total)) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 1221, -2);
        total = 0;
    }
    total += count;
    if (count > MAX_NAMES)
        count = MAX_NAMES;
    short cityCount = 0;
    for (i = 0; i < count; i++) {
        cities[cityCount] = parentName(names[i], LEVEL_CITY, ANY_LANGUAGE, 0);
        if (isNameId(cities[cityCount]) && !readFullName(cities[cityCount], cityTexts[cityCount]))
            cityCount++;
    }
    shortNames.m_count = 0;
    for (i = 0; i < count; i++) {
        j = 0;
        short value;
        value = shortName(names[i]);
        for (; j < shortNames.m_count; j++) {
            if ((shortNames.m_names[j] = value))
                break;
        }
        if (j == shortNames.m_count) {
            shortNames.m_count++;
            shortNames.m_names[j] = value;
        }
    }
    if (!openShortNames(&list, shortNames.m_names, shortNames.m_count)) {
        for (i = 0; i < count; i++) {
            unsigned name;
            if (readFullName(names[i], text)) {
                mmiTrace(&traceMmiWarning, s_mmiLibrary, 1265, names[i]);
                continue;
            }
            if (seekName(&list, names[0])) {
                mmiTrace(&traceMmiWarning, s_mmiLibrary, 1266, names[0]);
                continue;
            }
            for (name = nextListName(&list, isStreetName); isNameId(name); name = nextListName(&list, isStreetName)) {
                if (readFullName(name, otherText)) {
                    mmiTrace(&traceMmiWarning, s_mmiLibrary, 1270, name);
                    continue;
                }
                if (strcmp(text, otherText))
                    break;
                if (total < size) {
                    j = 0;
                    while (j < total && names[j] != name)
                        j++;
                    if (j == total) {
                        total++;
                        names[j] = name;
                    }
                }
            }
            if (seekName(&list, names[0])) {
                mmiTrace(&traceMmiWarning, s_mmiLibrary, 1288, names[0]);
                continue;
            }
            for (name = previousListName(&list, isStreetName); isNameId(name); name = previousListName(&list, isStreetName)) {
                if (readFullName(name, otherText)) {
                    mmiTrace(&traceMmiWarning, s_mmiLibrary, 1291, name);
                    continue;
                }
                if (strcmp(text, otherText))
                    break;
                if (total < size) {
                    j = 0;
                    while (j < total && names[j] != name)
                        j++;
                    if (j == total) {
                        total++;
                        names[j] = name;
                    }
                }
            }
        }
    }
    j = count;
    for (i = count; i < total; i++) {
        unsigned city = parentName(names[i], LEVEL_CITY, ANY_LANGUAGE, 0);
        if (!isNameId(city) || readFullName(city, cityText)) {
            names[j++] = names[i];
            continue;
        }
        for (int k = 0; k < cityCount; k++) {
            if (!strcmp(cityTexts[k], cityText)) {
                names[j++] = names[i];
                break;
            }
        }
    }
    return j;
}
