/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strcmp=0x0804bcd4 */
#include "mmiLibrary.h"

enum { MAX_TEXT = 224, LEVEL_CITY = 8, LEVEL_DISTRICT = 9 };

extern "C" int strcmp(const char *first, const char *second);
int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
int readNameLevel(unsigned name, int *level) __asm__("FUN_0827a0f0");
int readHigherArea(unsigned name, unsigned *area) __asm__("FUN_0827a864");
int readMainName(unsigned name, unsigned *main) __asm__("FUN_0827b38c");
int readNamePath(unsigned name, void *path) __asm__("FUN_0827a9f4");
extern const char s_noPath[] __asm__("s_098a1c6c");

static inline void useMainName(unsigned *name, unsigned *main)
{
    if (!readMainName(*name, main) && isNameId(*main))
        *name = *main;
}

static inline short readCity(unsigned name, unsigned *city)
{
    unsigned other;
    int level;
    char text[MAX_TEXT];
    char otherText[MAX_TEXT];
    useMainName(&name, &other);
    if (readNameLevel(name, &level) == -1)
        return -1;
    switch (level) {
    default:
        *city = name;
        return -1;
    case LEVEL_CITY:
        *city = name;
        return 0;
    case LEVEL_DISTRICT:
        break;
    }
    if (readHigherArea(name, &other) == -1)
        return -1;
    if (readNameLevel(other, &level) == -1)
        return -1;
    if (level != LEVEL_CITY) {
        *city = name;
        return -1;
    }
    if (readFullName(name, text) == -1)
        return -1;
    if (readFullName(other, otherText) == -1)
        return -1;
    if (strcmp(text, otherText)) {
        *city = name;
        return 0;
    }
    *city = other;
    return 0;
}

unsigned readCityPath(void *path, unsigned name) __asm__("FUN_08ed856c");
unsigned readCityPath(void *path, unsigned name)
{
    unsigned city = NO_NAME;
    if (!readCity(name, &city))
        name = city;
    if (readNamePath(name, path) == -1) {
        mmiTrace(&traceMmiError, s_noPath);
        return NO_NAME;
    }
    return name;
}
