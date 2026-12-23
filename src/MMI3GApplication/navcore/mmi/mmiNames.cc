/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strncmp=0x0804b0cc */
#include "mmiLibrary.h"

int openNameList(void *list, const unsigned *names, int count) __asm__("FUN_08ed8208");
int checkSelection(const void *selection, const void *text) __asm__("FUN_08ed86b4");
int findSelection(const unsigned *names, int count, const char *text) __asm__("FUN_08ed871c");
unsigned nextNameInArea(unsigned name, unsigned area, SNameFilter filter) __asm__("FUN_08ed8784");
unsigned previousNameInArea(unsigned name, unsigned area, SNameFilter filter) __asm__("FUN_08ed880c");
unsigned nextListName(void *list, SNameFilter filter) __asm__("FUN_08ed8894");
unsigned previousListName(void *list, SNameFilter filter) __asm__("FUN_08ed88e8");
int findSameName(unsigned name, char *text, int size, unsigned *higher, char *buffer, int bufferSize)
    __asm__("FUN_08ed893c");
int fillNames(void *list, const char *text, unsigned *names, int count, SNameFilter filter) __asm__("FUN_08ed8a30");
int startsWith(unsigned name, const char *text, int length) __asm__("FUN_08ed8ef8");
unsigned char roundAngle(int angle) __asm__("FUN_08ed8198");

struct SSelectionIterator {
    int m_values[26];
};

enum { MAX_NAMES = 16, MAX_TEXT = 222 };

extern "C" int strncmp(const char *first, const char *second, unsigned size);

unsigned short shortName(unsigned name) __asm__("FUN_082827ec");
int openShortNames(void *list, const unsigned short *names, int count) __asm__("FUN_08f480b0");
int openNames(void *list, const unsigned *names, int count) __asm__("FUN_08f48144");
int readFirstListName(void *list, const char *text, int flags, unsigned *name) __asm__("FUN_08f48984");
int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
int isSelected(const void *selection, const void *text) __asm__("FUN_08f47fc8");
int firstSelection(SSelectionIterator *iterator, unsigned name) __asm__("FUN_08f49f9c");
int matchesSelection(const SSelectionIterator *iterator, const char *text) __asm__("FUN_08f4a1b4");
int nextSelection(SSelectionIterator *iterator) __asm__("FUN_08f49ec0");
int readFirstInArea(unsigned area, unsigned *name) __asm__("FUN_0827ad00");
int readNextInArea(unsigned name, unsigned area, unsigned *next) __asm__("FUN_0827b1b8");
int readLastInArea(unsigned area, unsigned *name) __asm__("FUN_0827ae78");
int readPreviousInArea(unsigned name, unsigned area, unsigned *previous) __asm__("FUN_0827afec");
int readNextListName(void *list, unsigned *name) __asm__("FUN_08f48490");
int readPreviousListName(void *list, unsigned *name) __asm__("FUN_08f48c0c");
int readHigherArea(unsigned name, unsigned *area) __asm__("FUN_0827a864");
int compareText(const char *first, const char *second) __asm__("FUN_0804bcd4");

unsigned char roundAngle(int angle)
{
    angle -= 90;
    if (angle < 0)
        angle += 360 * 92;
    return (angle * 64 + 45) / 90;
}

int openNameList(void *list, const unsigned *names, int count)
{
    int invalidCount = 0;
    unsigned short shortNames[MAX_NAMES];
    if (count > MAX_NAMES) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 252, count);
        return -10;
    }
    for (int i = 0; i < count; i++) {
        shortNames[i] = shortName(names[i]);
        invalidCount += !isNameId(names[i]);
    }
    if (invalidCount)
        return openShortNames(list, shortNames, count) == 0 ? 0 : -1;
    return openNames(list, names, count) == 0 ? 0 : -1;
}

int checkSelection(const void *selection, const void *text)
{
    if (!selection) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 512, 0);
        return -2;
    }
    if (!text) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 513, 0);
        return -2;
    }
    if (isSelected(selection, text)) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 514, 0);
        return -1;
    }
    return 0;
}

int findSelection(const unsigned *names, int count, const char *text)
{
    for (int i = 0; i < count; i++) {
        SSelectionIterator iterator;
        for (int error = firstSelection(&iterator, names[i]); !error; error = nextSelection(&iterator))
            if (matchesSelection(&iterator, text))
                return i;
    }
    return -1;
}

unsigned nextNameInArea(unsigned name, unsigned area, SNameFilter filter)
{
    if (!isNameId(name)) {
        if (readFirstInArea(area, &name) == -1)
            return NO_NAME;
        if (!filter || filter(name))
            return name;
    }
    while (!readNextInArea(name, area, &name) && isNameId(name))
        if (!filter || filter(name))
            return name;
    return NO_NAME;
}

unsigned previousNameInArea(unsigned name, unsigned area, SNameFilter filter)
{
    if (!isNameId(name)) {
        if (readLastInArea(area, &name) == -1)
            return NO_NAME;
        if (!filter || filter(name))
            return name;
    }
    while (!readPreviousInArea(name, area, &name) && isNameId(name))
        if (!filter || filter(name))
            return name;
    return NO_NAME;
}

unsigned nextListName(void *list, SNameFilter filter)
{
    unsigned name;
    while (!readNextListName(list, &name) && isNameId(name))
        if (!filter || filter(name))
            return name;
    return NO_NAME;
}

unsigned previousListName(void *list, SNameFilter filter)
{
    unsigned name;
    while (!readPreviousListName(list, &name) && isNameId(name))
        if (!filter || filter(name))
            return name;
    return NO_NAME;
}

int findSameName(unsigned name, char *text, int size, unsigned *higher, char *buffer, int bufferSize)
{
    if (!text) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 802, 0);
        return -1;
    }
    if (!buffer) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 803, 1);
        return -1;
    }
    if (bufferSize <= 0) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 804, 2);
        return -1;
    }
    if (!higher) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 805, 3);
        return -1;
    }
    if (isNameId(name) && !*text)
        readNameText(name, text, size);
    for (;;) {
        if (readHigherArea(name, higher) == -1 || readNameText(*higher, buffer, bufferSize) == -1)
            break;
        if (compareText(text, buffer))
            return 0;
        name = *higher;
    }
    return -1;
}

int fillNames(void *list, const char *text, unsigned *names, int count, SNameFilter filter)
{
    char buffer[224];
    if (!list) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 835, 0);
        return -1;
    }
    if (!text) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 836, 1);
        return -1;
    }
    if (!names) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 837, 2);
        return -1;
    }
    if (count <= 0) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 838, 3);
        return -1;
    }
    if (readFirstListName(list, text, 0, names)) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 840, 4);
        return -2;
    }
    if (filter && !filter(names[0]))
        names[0] = nextListName(list, filter);
    if (!isNameId(names[0])) {
        mmiTrace(&traceMmiParameter, s_mmiLibrary, 845, 5);
        return -2;
    }
    int i;
    for (i = 1; i < count; i++) {
        names[i] = nextListName(list, filter);
        if (readFullName(names[i], buffer))
            mmiTrace(&traceMmiParameter, s_mmiLibrary, 850, 6);
        else if (compareText(text, buffer))
            break;
    }
    return i;
}

int startsWith(unsigned name, const char *text, int length)
{
    char buffer[224];
    if (length > MAX_TEXT) {
        mmiTrace(&traceMmiWarning, s_mmiLibrary, 1877, length);
        length = MAX_TEXT + 1;
    }
    if (readNameText(name, buffer, length + 1)) {
        mmiTrace(&traceMmiError, s_mmiLibrary, 1878, name);
        return 0;
    }
    return strncmp(text, buffer, length) == 0;
}
