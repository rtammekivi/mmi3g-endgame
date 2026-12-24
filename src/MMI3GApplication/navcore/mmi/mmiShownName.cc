/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strlen=0x0804cc08 strchr=0x0804ce00 strtol=0x0804a400 */
#include "mmiLibrary.h"

enum { MAX_WAY_NAMES = 32, MAX_TEXT = 224, MAX_DIGITS = 3, IS_DIGIT = 4 };
enum { KIND_NUMBER = 0, KIND_ALTERNATE = 3, KIND_CITY = 10, KIND_STREET = 11, KIND_AREA = 12, KIND_PLACE = 13 };

extern const char s_characterTypes[] __asm__("d_098758f5");

extern "C" unsigned strlen(const char *text);
extern "C" char *strchr(const char *text, int character);
extern "C" long strtol(const char *text, char **end, int base);

int toUpper(int character) __asm__("FUN_08e85614");
int toLower(int character) __asm__("FUN_08e855f8");
int readAllNames(unsigned way, int language, int size, short *count, unsigned *names, int *kinds)
    __asm__("FUN_08274558");
int readMainName(unsigned name, unsigned *mainName) __asm__("FUN_0827b38c");
int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
int databaseMark() __asm__("FUN_08235cbc");
void mmiPrint(const char *format, ...) __asm__("FUN_08e830f0");
void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");
int showNameOfVector(unsigned way, const char *selection, unsigned name, unsigned *found) __asm__("FUN_08274c50");

extern const char s_vectorSource[] __asm__("s_09432a7c");
extern const char s_defaultSelection[] __asm__("s_0943318c");
extern const char s_noMark[] __asm__("s_094331a4");
extern const char s_markChanged[] __asm__("s_094331d8");

static inline int isAreaName(unsigned name)
{
    return (name & 0xf0000000) == 0x80000000;
}

static inline int isWayName(unsigned name)
{
    return (name & 0xc0000000) == 0x40000000;
}

static inline int isDigit(char character)
{
    return s_characterTypes[(unsigned char)character] >> 2 & 1;
}

static inline int toNumber(const char *text)
{
    return strtol(text, 0, 10);
}

int showNameOfVector(unsigned way, const char *selection, unsigned name, unsigned *found)
{
    unsigned names[MAX_WAY_NAMES];
    int kinds[MAX_WAY_NAMES];
    unsigned mainNames[MAX_WAY_NAMES];
    short count;
    int mark;
    int i;
    if (!found) {
        assertFailed(0, s_vectorSource, 4382);
        return -1;
    }
    if (!selection)
        selection = s_defaultSelection;
    mark = databaseMark();
    if (mark < 0) {
        mmiPrint(s_noMark, way);
    isFailed:
        return -1;
    }
    if (readAllNames(way, 3, MAX_WAY_NAMES, &count, names, kinds))
        goto isFailed;
    for (i = 0; i < count; i++) {
        if (readMainName(names[i], &mainNames[i]))
            mainNames[i] = NO_NAME;
    }
    while (*selection) {
        switch (*selection) {
        case 'S':
            for (i = 0; i < count; i++) {
                if (isAreaName(names[i]) && kinds[i] == KIND_STREET && names[i] == mainNames[i])
                    goto isFound;
            }
            break;
        case 's':
            for (i = 0; i < count; i++) {
                if (isAreaName(names[i]) && kinds[i] == KIND_STREET && names[i] != mainNames[i])
                    goto isFound;
            }
            break;
        case 'C':
            for (i = 0; i < count; i++) {
                if (isAreaName(names[i]) && kinds[i] == KIND_CITY && names[i] == mainNames[i])
                    goto isFound;
            }
            break;
        case 'c':
            for (i = 0; i < count; i++) {
                if (isAreaName(names[i]) && kinds[i] == KIND_CITY && names[i] != mainNames[i])
                    goto isFound;
            }
            break;
        case 'P':
            for (i = 0; i < count; i++) {
                if (isAreaName(names[i]) && kinds[i] == KIND_PLACE && names[i] == mainNames[i])
                    goto isFound;
            }
            break;
        case 'p':
            for (i = 0; i < count; i++) {
                if (isAreaName(names[i]) && kinds[i] == KIND_PLACE && names[i] != mainNames[i])
                    goto isFound;
            }
            break;
        case 'A':
            for (i = 0; i < count; i++) {
                if (isAreaName(names[i]) && kinds[i] == KIND_AREA && names[i] == mainNames[i])
                    goto isFound;
                if (isWayName(names[i]) && kinds[i] == KIND_ALTERNATE && names[i] == mainNames[i])
                    goto isFound;
            }
            break;
        case 'a': {
            char digits[MAX_DIGITS + 1];
            int digitCount = 0;
            while (digitCount < MAX_DIGITS && isDigit(selection[digitCount + 1])) {
                digits[digitCount] = selection[digitCount + 1];
                digitCount++;
            }
            if (digitCount > 0) {
                char text[MAX_TEXT];
                int longest = -1;
                int best = -1;
                selection += digitCount;
                digits[digitCount] = 0;
                int limit = toNumber(digits);
                for (i = 0; i < count; i++) {
                    if ((isAreaName(names[i]) && kinds[i] == KIND_AREA)
                        || (isWayName(names[i]) && kinds[i] == KIND_ALTERNATE)) {
                        if (!readFullName(names[i], text)) {
                            int length = strlen(text);
                            if (length < limit) {
                                if (length > longest) {
                                    longest = length;
                                    best = i;
                                }
                            }
                        }
                    }
                }
                if (best >= 0) {
                    i = best;
                    goto isFound;
                }
                break;
            }
            for (i = 0; i < count; i++) {
                if (isAreaName(names[i]) && kinds[i] == KIND_AREA && names[i] != mainNames[i])
                    goto isFound;
                if (isWayName(names[i]) && kinds[i] == KIND_ALTERNATE && names[i] != mainNames[i])
                    goto isFound;
            }
            break;
        }
        case '#': {
            char text[MAX_TEXT + 28];
            int letter = *++selection;
            if (!letter)
                return -1;
            for (i = 0; i < count; i++) {
                if (isWayName(names[i]) && kinds[i] == KIND_NUMBER && !readFullName(names[i], text)
                    && (strchr(text, toUpper(letter)) || strchr(text, toLower(letter))))
                    goto isFound;
            }
            break;
        }
        case 'N':
            for (i = 0; i < count; i++) {
                if (isWayName(names[i]) && kinds[i] == KIND_NUMBER && names[i] == mainNames[i])
                    goto isFound;
            }
            break;
        case 'n':
            for (i = 0; i < count; i++) {
                if (isWayName(names[i]) && kinds[i] == KIND_NUMBER && names[i] != mainNames[i])
                    goto isFound;
            }
            break;
        case 'V':
            if (isNameId(name)) {
                for (i = 0; i < count; i++) {
                    if (names[i] == name && name == mainNames[i])
                        goto isFound;
                }
            }
            break;
        case 'v':
            if (isNameId(name)) {
                for (i = 0; i < count; i++) {
                    if (names[i] == name && names[i] != mainNames[i])
                        goto isFound;
                }
            }
            break;
        }
        if (*selection)
            selection++;
    }
    if (mark != databaseMark()) {
        mmiPrint(s_markChanged, way);
        return -1;
    }
    *found = NO_NAME;
    return 0;
isFound:
    if (mark != databaseMark()) {
        mmiPrint(s_markChanged, way);
        return -1;
    }
    *found = names[i];
    return 0;
}
