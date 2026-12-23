/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */
#include "kdvSort.h"

enum { MAX_WAY_NAMES = 32, NAME_KINDS = 7, FIRST_RADIUS = 32, FALLBACK_RADIUS = 1024, NO_RADIUS = 0x7fffffff };
enum { REASON_POSITION = 6, REASON_NEAREST = 5, REASON_SIDE = 13, ENOUGH_TWIDS = 2 };
enum { SKIP_FREE_ACCESS = 1, SKIP_NO_ACCESS = 2, SKIP_LONG_DISTANCE = 4, SKIP_TUNNELS = 8, SKIP_CLOSED = 16, SKIP_ONE_WAY = 32,
    SKIP_MOTORWAYS = 64, SKIP_DEFAULT = 63 };

struct SVectorSearch {
    int m_values[17];
};

struct SVectorLookup {
    int m_values[5];
};

struct STwidFlags {
    unsigned m_value;
};

struct STwidFilter {
    int (*m_isAccepted)(const SKdvTwidInfo *info);
    const SNameList *m_names;
    STwidFlags m_flags;
};

extern const char s_kdvCalc[] __asm__("s_098a08b0");
extern const char s_addVectors[] __asm__("s_098a1254");

void openLookup(SVectorLookup *lookup, const char *file, int line, const char *name, SVectorSearch *search)
    __asm__("FUN_082720ac");
void closeLookup(SVectorLookup *lookup) __asm__("FUN_08272068");
int firstVectorInBox(SVectorSearch *search, SKdvTwidInfo *info, const SKdvPoint *from, const SKdvPoint *to)
    __asm__("FUN_08272044");
int nextVector(SVectorSearch *search, SKdvTwidInfo *info) __asm__("FUN_08271dbc");
int readWayNames(unsigned way, int kinds, int size, short *count, unsigned *names, int *types)
    __asm__("FUN_08274558");
int containsName(const SNameList *names, unsigned name) __asm__("FUN_08ea9584");
int wayDirections(const SKdvTwidInfo *info) __asm__("FUN_082754a4");
void clearFlags(STwidFlags *flags) __asm__("FUN_08ed3792");
void setFlags(STwidFlags *flags, const unsigned *value) __asm__("FUN_08ed3de4");
int hasFlag(const STwidFlags *flags, unsigned flag) __asm__("FUN_08ed375e");
int hasFlags(const STwidFlags *flags) __asm__("FUN_08ed3dd4");
int addTwid(STwidSort *sort, const SKdvTwidInfo *info, int distance, int rank) __asm__("FUN_08ed3fc0");
int addTwidsNear(STwidSort *sort, const SKdvPoint *point, int distance, const STwidFilter *filter) __asm__("FUN_08ed420c");

static inline int areBoth(int first, int second)
{
    return first & second;
}

static inline int isWayAllowed(const SKdvTwidInfo *info, const SKdvAttributes *way, const STwidFlags *flags)
{
    if ((way->m_traffic >> 9 & 3) != 1)
        return 0;
    if (hasFlag(flags, SKIP_FREE_ACCESS) && !(way->m_class & 0x1c00))
        return 0;
    if (hasFlag(flags, SKIP_NO_ACCESS) && (way->m_class & 0x1c00) == 0x1400)
        return 0;
    if (hasFlag(flags, SKIP_CLOSED) && (way->m_class & 0x18) == 0x18)
        return 0;
    if (hasFlag(flags, SKIP_LONG_DISTANCE) && areBoth(way->m_kind, 0x400))
        return 0;
    if (hasFlag(flags, SKIP_TUNNELS) && areBoth(way->m_kind, 0x200))
        return 0;
    if (hasFlag(flags, SKIP_MOTORWAYS) && (way->m_class & 7) > 1)
        return 0;
    if (hasFlag(flags, SKIP_ONE_WAY) && wayDirections(info) == 1)
        return 0;
    return 1;
}

static inline int hasListedName(const SKdvTwidInfo *info, const SNameList *list)
{
    unsigned names[MAX_WAY_NAMES];
    short count;
    short i;
    if (list && !readWayNames(info->m_attributes.m_twid, NAME_KINDS, MAX_WAY_NAMES, &count, names, 0)) {
        for (i = 0; i < count; i++) {
            if (containsName(list, names[i]))
                return 1;
        }
    }
    return 0;
}

static inline int isTwidAccepted(const SKdvTwidInfo *info, const STwidFilter *filter)
{
    STwidFlags flags;
    clearFlags(&flags);
    if (filter) {
        if (filter->m_isAccepted && !filter->m_isAccepted(info))
            return 0;
        if (hasListedName(info, filter->m_names))
            return 1;
        flags = filter->m_flags;
        if (!hasFlags(&flags))
            return 1;
    } else {
        unsigned value = SKIP_DEFAULT;
        setFlags(&flags, &value);
    }
    return isWayAllowed(info, &info->m_attributes, &flags);
}

int addTwidsNear(STwidSort *sort, const SKdvPoint *point, int distance, const STwidFilter *filter)
{
    SVectorSearch search;
    SKdvTwidInfo info;
    SKdvPoint from;
    SKdvPoint to;
    SVectorLookup lookup;
    if (!sort || !sort->m_isInitialized)
        return 0;
    if (!point)
        return 0;
    openLookup(&lookup, s_kdvCalc, 2529, s_addVectors, &search);
    int count = 0;
    from.m_x = point->m_x - distance;
    from.m_y = point->m_y - distance;
    to.m_x = point->m_x + distance;
    to.m_y = point->m_y + distance;
    for (int error = firstVectorInBox(&search, &info, &from, &to); !error; error = nextVector(&search, &info)) {
        if (!isTwidAccepted(&info, filter))
            continue;
        count += addTwid(sort, &info, distance + distance / 8, 3);
    }
    closeLookup(&lookup);
    return count;
}
