/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strlen=0x0804cc08 strnicmp=0x0804c2bc */
#include "mmiLibrary.h"

enum { MAX_TEXT = 224 };

extern const char s_empty[] __asm__("s_098a1da8");
extern const char s_startsWith[] __asm__("s_098a1dac");

extern "C" unsigned strlen(const char *text);
extern "C" int strnicmp(const char *first, const char *second, unsigned size);

int printText(char *text, unsigned size, const char *format, ...) __asm__("FUN_08e85840");
int readFirstListName(void *list, const char *text, int flags, unsigned *name) __asm__("FUN_08f48984");
int hasVectors(unsigned name) __asm__("FUN_08ed9bf4");
unsigned nextListName(void *list, SNameFilter filter) __asm__("FUN_08ed8894");
unsigned nearestListName(void *list, const SKdvPoint *point, const char *text) __asm__("FUN_08ed9c20");

static inline int distanceToName(unsigned name, const SKdvPoint *point, SMmiVectorIterator *iterator, SMmiVector *vector)
{
    firstVector(iterator, vector, name);
    int distance = pointDistance(point, &vector->m_first);
    return (pointDistance(point, &vector->m_last) + distance) / 2;
}

unsigned nearestListName(void *list, const SKdvPoint *point, const char *text)
{
    SMmiVectorIterator iterator;
    SMmiVector vector;
    char buffer[MAX_TEXT];
    unsigned name;
    int length = -1;
    if (text)
        length = strlen(text);
    if (length > MAX_TEXT - 1)
        length = MAX_TEXT - 1;
    printText(buffer, MAX_TEXT, s_startsWith, text ? text : s_empty);
    if (readFirstListName(list, buffer, 0, &name) == -1 || !isNameId(name))
        return NO_NAME;
    if (!hasVectors(name))
        name = nextListName(list, hasVectors);
    if (!isNameId(name))
        return NO_NAME;
    if (length > 0) {
        if (readNameText(name, buffer, length + 1)) {
            mmiTrace(&traceMmiError, s_mmiLibrary, 2816, name);
            return NO_NAME;
        }
        if (strnicmp(text, buffer, length)) {
            mmiTrace(&traceMmiWarning, s_mmiLibrary, 2817, name);
            return NO_NAME;
        }
    }
    unsigned nearest = name;
    int nearestDistance = distanceToName(name, point, &iterator, &vector);
    for (name = nextListName(list, hasVectors); isNameId(name); name = nextListName(list, hasVectors)) {
        if (length > 0) {
            if (readNameText(name, buffer, length + 1) == -1)
                break;
            if (strnicmp(text, buffer, length))
                break;
        }
        int distance = distanceToName(name, point, &iterator, &vector);
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearest = name;
        }
    }
    return nearest;
}
