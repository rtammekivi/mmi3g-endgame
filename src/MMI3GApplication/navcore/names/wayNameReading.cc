/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop */
#include "wayNames.h"

struct SNamedWay {
    unsigned m_way;
    int m_unknown4[3];
    unsigned m_unknown16 : 10;
    unsigned m_level : 3;
    unsigned m_unused : 19;
    int m_unknown20[2];
    unsigned char m_kind;
};

void clearNames(SWayNames *names) __asm__("FUN_08edb8fc");
int readNames(unsigned way, int kind, void *shields, SWayNames *const *names, int count, int isMajor)
    __asm__("FUN_08edc5e0");
int readShields(void *shields, int kind, SWayNames *names) __asm__("FUN_08edcb8c");
int readNameList(const SNamedWay *way, SWayNames *const *names, int count) __asm__("FUN_08edcd3c");
int readWayNames(const SNamedWay *way, SWayNames *names, SWayNames *otherNames) __asm__("FUN_08edcdc4");
int readTwidNames(unsigned twid, SWayNames *names, SWayNames *otherNames) __asm__("FUN_08edce28");
int formatWayName(const SNameLanguages *languages, char *text, int size, unsigned twid, const SWayNames *names,
    const SWayNames *otherNames, const char *separator, void *selection) __asm__("FUN_08edd398");
int readWayName(const SNameLanguages *languages, char *text, int size, const SNamedWay *way, const char *separator,
    void *selection) __asm__("FUN_08edd750");
int readTwidName(const SNameLanguages *languages, char *text, int size, unsigned twid, const char *separator,
    void *selection) __asm__("FUN_08edd7e0");

static inline int isEither(int first, int second)
{
    return first | second;
}

int readShields(void *shields, int kind, SWayNames *names)
{
    if (isEither(shields == 0, names == 0))
        return -1;
    clearNames(names);
    return readNames(0, kind, shields, &names, 1, 1);
}

int readNameList(const SNamedWay *way, SWayNames *const *names, int count)
{
    if (!way)
        return -1;
    return readNames(way->m_way, way->m_kind, 0, names, count, isEither(way->m_level == 0, way->m_level == 5));
}

int readWayNames(const SNamedWay *way, SWayNames *names, SWayNames *otherNames)
{
    SWayNames *list[2];
    if (!way)
        return -1;
    int count = 0;
    if (names) {
        clearNames(names);
        list[count++] = names;
    }
    if (otherNames) {
        clearNames(otherNames);
        list[count++] = otherNames;
    }
    return readNameList(way, list, count);
}

int readWayName(const SNameLanguages *languages, char *text, int size, const SNamedWay *way, const char *separator,
    void *selection)
{
    if (!way)
        return -1;
    SWayNames names;
    SWayNames otherNames;
    const SWayNames *first = 0;
    const SWayNames *second = 0;
    if (readWayNames(way, &names, &otherNames) > 0) {
        first = &names;
        if (otherNames.m_first)
            second = &otherNames;
    }
    return formatWayName(languages, text, size, way->m_way, first, second, separator, selection);
}

int readTwidName(const SNameLanguages *languages, char *text, int size, unsigned twid, const char *separator,
    void *selection)
{
    SWayNames names;
    SWayNames otherNames;
    const SWayNames *first = 0;
    const SWayNames *second = 0;
    if (readTwidNames(twid, &names, &otherNames) >= 0) {
        first = &names;
        if (otherNames.m_first)
            second = &otherNames;
    }
    return formatWayName(languages, text, size, twid, first, second, separator, selection);
}
