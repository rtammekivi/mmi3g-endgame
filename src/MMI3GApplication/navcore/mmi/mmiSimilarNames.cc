/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiLibrary.h"

enum { MAX_TEXT = 224, MAX_AREAS = 16, MAX_DISTRICTS = 10 };

struct SNameIterator;

extern "C" int strcmp(const char *first, const char *second);

int xacGetGroupNames(unsigned name, unsigned char *flags, unsigned *names, short size, short *count)
    __asm__("FUN_0827a254");
short keepNamesOfCity(unsigned name, unsigned *names, int count) __asm__("FUN_08eda600");
int readListAreas(SNameIterator *list, unsigned *areas, short *count) __asm__("FUN_08f48220");
int readGroupNames(const unsigned *areas, int areaCount, unsigned group, unsigned char *flags, unsigned *names,
    short size) __asm__("FUN_08eda6c0");
int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
int seekName(SNameIterator *list, unsigned name) __asm__("FUN_08f48b44");
unsigned nextListName(SNameIterator *list, SNameFilter filter) __asm__("FUN_08ed8894");
unsigned previousListName(SNameIterator *list, SNameFilter filter) __asm__("FUN_08ed88e8");
int collectDistricts(const unsigned *names, int count, unsigned *districts, int size) __asm__("FUN_08eda858");
int readSimilarNames(SNameIterator *list, SNameFilter filter, unsigned name, unsigned *names, short maxNames)
    __asm__("FUN_08eda904");

int readSimilarNames(SNameIterator *list, SNameFilter filter, unsigned name, unsigned *names, short maxNames)
{
    unsigned districts[MAX_DISTRICTS];
    char nameText[MAX_TEXT];
    char text[MAX_TEXT];
    char districtText[MAX_TEXT];
    unsigned char flags;
    unsigned areas[MAX_AREAS];
    short areaCount;
    short nameCount;
    unsigned id;
    unsigned district;
    int size = maxNames;
    int i;
    int groupCount;
    int districtCount = -1;
    if (!isNameId(name)) {
        mmiTrace(&traceMmiError, s_mmiLibrary, 1055, -1);
        return -1;
    }
    if (!names) {
        mmiTrace(&traceMmiError, s_mmiLibrary, 1056, -1);
        return -1;
    }
    if (size <= 0) {
        mmiTrace(&traceMmiError, s_mmiLibrary, 1057, -1);
        return -1;
    }
    names[0] = name;
    if (!list) {
        size--;
        if (xacGetGroupNames(name, &flags, names + 1, size, &nameCount)) {
            mmiTrace(&traceMmiParameter, s_mmiLibrary, 1066, -2);
            nameCount = 0;
        }
        nameCount = keepNamesOfCity(names[0], names + 1, nameCount);
        return nameCount + 1;
    }
    if (readListAreas(list, areas, &areaCount)) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 1074, -1);
        return -1;
    }
    int total = readGroupNames(areas, areaCount, names[0], &flags, names + 1, size - 1);
    if (total < 0) {
        mmiTrace(&traceMmiWarning, s_mmiLibrary, 1078, total);
        total = 0;
    }
    groupCount = ++total;
    if (readFullName(name, nameText)) {
        mmiTrace(&traceMmiError, s_mmiLibrary, 1084, -1);
        return -1;
    }
    int j;
    for (i = 0; i < groupCount; i++) {
        if (seekName(list, names[i])) {
            mmiTrace(&traceMmiWarning, s_mmiLibrary, 1088, names[i]);
            continue;
        }
        for (id = nextListName(list, filter); isNameId(id); id = nextListName(list, filter)) {
            if (readFullName(id, text)) {
                mmiTrace(&traceMmiError, s_mmiLibrary, 1092, -2);
                continue;
            }
            if (strcmp(nameText, text))
                break;
            j = 0;
            while (j < total && id != names[j])
                j++;
            if (j != total)
                continue;
            if (districtCount < 0) {
                districtCount = collectDistricts(names, groupCount, districts, MAX_DISTRICTS);
                if (districtCount <= 0) {
                    mmiTrace(&traceMmiError, s_mmiLibrary, 1102, districtCount);
                    districtCount = 0;
                }
            }
            if (collectDistricts(&id, 1, &district, 1) != 1) {
                mmiTrace(&traceMmiError, s_mmiLibrary, 1105, 0);
                continue;
            }
            if (readFullName(district, districtText)) {
                mmiTrace(&traceMmiError, s_mmiLibrary, 1106, district);
                continue;
            }
            for (j = 0; j < districtCount; j++) {
                if (district == districts[j])
                    break;
                if (readFullName(districts[j], text)) {
                    mmiTrace(&traceMmiError, s_mmiLibrary, 1114, districts[j]);
                    break;
                }
                if (!strcmp(districtText, text))
                    break;
            }
            if (j < districtCount) {
                names[total++] = id;
                if (total >= size) {
                    mmiTrace(&traceMmiWarning, s_mmiLibrary, 1124, total);
                    return total;
                }
            }
        }
        if (seekName(list, names[i])) {
            mmiTrace(&traceMmiParameter, s_mmiLibrary, 1128, names[i]);
            return -1;
        }
        for (id = previousListName(list, filter); isNameId(id); id = previousListName(list, filter)) {
            if (readFullName(id, text)) {
                mmiTrace(&traceMmiError, s_mmiLibrary, 1132, -2);
                continue;
            }
            if (strcmp(nameText, text))
                break;
            j = 0;
            while (j < total && id != names[j])
                j++;
            if (j != total)
                continue;
            if (districtCount < 0) {
                districtCount = collectDistricts(names, groupCount, districts, MAX_DISTRICTS);
                if (districtCount <= 0) {
                    mmiTrace(&traceMmiError, s_mmiLibrary, 1142, districtCount);
                    districtCount = 0;
                }
            }
            if (collectDistricts(&id, 1, &district, 1) != 1) {
                mmiTrace(&traceMmiError, s_mmiLibrary, 1145, 0);
                continue;
            }
            if (readFullName(district, districtText)) {
                mmiTrace(&traceMmiError, s_mmiLibrary, 1146, district);
                continue;
            }
            for (j = 0; j < districtCount; j++) {
                if (district == districts[j])
                    break;
                if (readFullName(districts[j], text)) {
                    mmiTrace(&traceMmiError, s_mmiLibrary, 1153, districts[j]);
                    break;
                }
                if (!strcmp(districtText, text))
                    break;
            }
            if (j < districtCount) {
                names[total++] = id;
                if (total >= size) {
                    mmiTrace(&traceMmiWarning, s_mmiLibrary, 1163, total);
                    return total;
                }
            }
        }
    }
    return total;
}
