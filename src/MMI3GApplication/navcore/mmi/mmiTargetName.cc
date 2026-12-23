/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memset=0x0804b7cc strncmp=0x0804b0cc strncpy=0x0804b1ac strcmp=0x0804bcd4 */
#include "mmiLibrary.h"

enum { MAX_TEXT = 224, LEVEL_PLACE = 10, LEVEL_DISTRICT = 11 };
enum { TAKE_PART = 0, TAKE_FIRST_PLACE, TAKE_FIRST_DISTRICT };

struct SShortInfo {
    unsigned m_name;
    int m_level;
    int m_unknown8[9];
    char m_text[MAX_TEXT];
};

struct SMmiNameList {
    int m_unknown0[3];
    unsigned m_area;
};

extern STraceChannel traceMmiSearch __asm__("d_09d2aa48");
extern const char s_noText[] __asm__("s_098a1af0");
extern const char s_firstResult[] __asm__("s_098a1bd0");
extern const char s_firstPlace[] __asm__("s_098a1bfc");
extern const char s_firstDistrict[] __asm__("s_098a1c40");

extern "C" void *memset(void *to, int value, unsigned size);
extern "C" int strcmp(const char *first, const char *second);
extern "C" int strncmp(const char *first, const char *second, unsigned size);
extern "C" char *strncpy(char *to, const char *from, unsigned size);

int readFullName(unsigned name, char *text) __asm__("FUN_08279de8");
int readShortInfo(unsigned name, SShortInfo *info) __asm__("FUN_0827a190");
int readNameLevel(unsigned name, int *level) __asm__("FUN_0827a0f0");
int readFirstListName(SMmiNameList *list, const char *text, int flags, unsigned *name) __asm__("FUN_08f48984");
int readNextListName(SMmiNameList *list, unsigned *name) __asm__("FUN_08f48490");
int restartList(SMmiNameList *list, unsigned *name) __asm__("FUN_08f48830");
unsigned targetName(SMmiNameList *list, const char *wanted, int options) __asm__("FUN_08ed82bc");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline void clearText(char *text)
{
    *text = *s_noText;
    memset(text + 1, 0, MAX_TEXT - 1);
}

static inline int isBitSet(unsigned value, int bit)
{
    return value >> bit & 1;
}

unsigned targetName(SMmiNameList *list, const char *wanted, int options)
{
    SShortInfo info;
    char text[MAX_TEXT];
    char pattern[4];
    unsigned target = NO_NAME;
    clearText(text);
    if (wanted && *wanted) {
        strncpy(text, wanted, MAX_TEXT);
        text[MAX_TEXT - 1] = 0;
    } else if (readFullName(list->m_area, text) == -1) {
        return NO_NAME;
    }
    if (!readFirstListName(list, text, 1, &info.m_name)) {
        readShortInfo(info.m_name, &info);
        mmiTrace(&traceMmiSearch, s_firstResult, info.m_text);
        if (info.m_level == LEVEL_PLACE && !strcmp(info.m_text, text)) {
            target = info.m_name;
        } else {
            int length = 0;
            if (text[0]) {
                pattern[0] = text[0];
                length = 1;
            }
            pattern[length++] = '*';
            pattern[length++] = 0;
            if (!readFirstListName(list, pattern, 0, &info.m_name)) {
                do {
                    if (readShortInfo(info.m_name, &info))
                        break;
                    if (info.m_level == LEVEL_PLACE) {
                        if (!strcmp(info.m_text, text)) {
                            target = info.m_name;
                            break;
                        }
                        if (isBitSet(options, TAKE_PART)) {
                            const char *end = info.m_text;
                            while (areBoth(*end != 0, *end != ';'))
                                end++;
                            if (!strncmp(info.m_text, text, end - info.m_text))
                                target = info.m_name;
                        }
                        if (info.m_text[0] != text[0])
                            break;
                    }
                } while (!readNextListName(list, &info.m_name));
            }
        }
    }
    if (isBitSet(options, TAKE_FIRST_PLACE) && !isNameId(target)) {
        mmiTrace(&traceMmiSearch, s_firstPlace);
        if (!restartList(list, &info.m_name)) {
            readNameLevel(info.m_name, &info.m_level);
            if (info.m_level == LEVEL_PLACE) {
                target = info.m_name;
            } else {
                while (!readNextListName(list, &info.m_name)) {
                    if (readNameLevel(info.m_name, &info.m_level))
                        break;
                    if (info.m_level == LEVEL_PLACE) {
                        target = info.m_name;
                        break;
                    }
                }
            }
        }
    }
    if (isBitSet(options, TAKE_FIRST_DISTRICT) && !isNameId(target)) {
        mmiTrace(&traceMmiSearch, s_firstDistrict);
        if (!restartList(list, &info.m_name)) {
            readNameLevel(info.m_name, &info.m_level);
            if (info.m_level == LEVEL_DISTRICT) {
                target = info.m_name;
            } else {
                while (!readNextListName(list, &info.m_name)) {
                    if (readNameLevel(info.m_name, &info.m_level))
                        break;
                    if (info.m_level == LEVEL_DISTRICT) {
                        target = info.m_name;
                        break;
                    }
                }
            }
        }
    }
    return target;
}
