/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: strcmp=0x0804bcd4 strcpy=0x08048cd0 */
#include "kdvData.h"
#include "kdvTrace.h"

struct SRtlSection {
    unsigned m_twid;
    int m_start;
    int m_end;
    unsigned m_flags;
};

enum { SECTION_COUNT = 201 };

enum {
    SECTION_FIRST_BIT = 28,
    SECTION_LAST_BIT = 29,
    SECTION_GAP_BIT = 30,
    SECTION_LENGTH = 0x0fffffff,
    SECTION_KIND = 0x70000000,
    SECTION_FIRST = 0x10000000,
    SECTION_LAST = 0x20000000,
    SECTION_GAP = 0x40000000,
    SECTION_NEW = 0x80000000
};

struct SRtlLink {
    int m_0[3];
    int m_way[4];
    unsigned m_roadFlags;
    unsigned m_laneFlags;
    int m_36;
    unsigned m_state;
    short m_level;
    int m_48[2];
    int m_length;
    int m_60[2];
};

class CRtlRoute {
public:
    int isInvalid() __asm__("FUN_08ecce40");
    void open() __asm__("FUN_08ecdb84");
    void close() __asm__("FUN_08eccc1c");
    unsigned current() __asm__("FUN_08ecd214");
    unsigned next() __asm__("FUN_08ecd2a8");
    int position() __asm__("FUN_08eccd98");

private:
    int m_data[222];
};

class CRtlLanguages {
public:
    void init(int kind, int table) __asm__("FUN_08edcf18");
};

enum { SECTION_LIMIT = 200, NAME_SIZE = 224, SHORT_SEARCH = 8, MAX_SEARCH_TIME = 15 };
enum { ROUTE_WAITING = 1, ROUTE_OPEN = 2 };
enum { SEARCH_GOING = 0, SEARCH_FAILED = 1, SEARCH_NAMED = 2, SEARCH_FINISHED = 3 };

extern SRtlSection s_sections[] __asm__("d_09d297d8");
extern short s_nextSection __asm__("d_09d2a468");
extern short s_newestSection __asm__("d_09d2a46a");
extern short s_unreadCount __asm__("d_09d2a46c");
extern short s_removedCount __asm__("d_09d2a46e");
extern short s_addedCount __asm__("d_09d2a470");
extern short s_changes __asm__("d_09d2a472");
extern char s_isOpen __asm__("d_09d2a474");
extern unsigned s_openLength __asm__("d_09d2a478");
extern int s_openEnd __asm__("d_09d2a8ec");
extern int s_openStart __asm__("d_09d2a8f0");
extern char s_hasGap __asm__("d_09d2a8f4");
extern int s_totalLength __asm__("d_09d2a568");
extern short s_sectionCount __asm__("d_09d2a56e");
extern const char s_getName[] __asm__("s_098a0458");
extern CRtlLanguages s_languages __asm__("d_09d297d0");
extern unsigned s_twid __asm__("d_09d2a47c");
extern char s_name[] __asm__("d_09d2a480");
extern char s_isComplete __asm__("d_09d2a560");
extern char s_roadKinds __asm__("d_09d2a561");
extern int s_namedLength __asm__("d_09d2a564");
extern char s_isFinished __asm__("d_09d2a56c");
extern char s_isFirst __asm__("d_09d2a56d");
extern char s_routeState __asm__("d_09d2a570");
extern CRtlRoute s_route __asm__("d_09d2a574");
extern char s_isLevelComplete __asm__("d_09d2a8f5");
extern unsigned s_gapLength __asm__("d_09a5bf90");
extern short s_level __asm__("d_09a5bf94");
extern const char s_noHandle[] __asm__("s_098a0494");
extern const char s_startSearch[] __asm__("s_098a04bc");
extern const char s_separator[] __asm__("s_098a04cc");
extern const char s_endSearch[] __asm__("s_098a04d0");

extern "C" int strcmp(const char *first, const char *second);
extern "C" char *strcpy(char *to, const char *from);
int rgTime() __asm__("FUN_08e882c4");
int getTextTable() __asm__("FUN_08edb268");
int readLink(int twid, int isForward, SRtlLink *link) __asm__("FUN_082731d4");
int xacIsSameVector(unsigned first, unsigned second) __asm__("FUN_082744b4");
unsigned getLoadedLayers(int parts, int chunk, int layer) __asm__("FUN_08ebd3ec");
void extendSection(unsigned twid, int position) __asm__("FUN_08ed219c");
int updateSections(int mode) __asm__("FUN_08ed22d4");
int nextFreeSection(int index, int count) __asm__("FUN_08ed20bc");
void resetOpenSection() __asm__("FUN_08ed21e4");
int readWayName(const void *languages, char *name, int size, const void *way, const char *separator, void *selection)
    __asm__("FUN_08edd750");
int readTwidName(const void *languages, char *name, int size, unsigned twid, const char *separator, void *selection)
    __asm__("FUN_08edd7e0");
int getSectionRange(short *count, short *newest) __asm__("FUN_08ed2080");
int getSectionName(unsigned twid, const void *way, const void *languages, char *name, int size, const char *separator,
    int isTraced) __asm__("FUN_08ed210c");
void closeSection(int isKept) __asm__("FUN_08ed2218");
int takeChanges(short *added, short *removed, short *unread) __asm__("FUN_08ed2c64");
int readSection(int index, unsigned *length, unsigned short *flags) __asm__("FUN_08ed2cb0");

static inline int isEither(int first, int second)
{
    return first | second;
}

static inline int hasFlags(unsigned flags, unsigned mask)
{
    return flags & mask;
}

static inline int isNewName(int isChanged, const char *name)
{
    return isEither(s_isFirst != 0, isChanged != 0) && *name;
}

static inline int hasBit(unsigned flags, int bit)
{
    return flags >> bit & 1;
}

int nextFreeSection(int index, int count)
{
    short next = index + count;
    if (next < 0)
        next += SECTION_COUNT;
    else if (next >= SECTION_COUNT)
        next -= SECTION_COUNT;
    return next;
}

int getSectionRange(short *count, short *newest)
{
    if (count)
        *count = s_sectionCount;
    if (newest) {
        if (s_sectionCount == 0)
            *newest = -1;
        else
            *newest = s_newestSection;
    }
    return 0;
}

int getSectionName(unsigned twid, const void *way, const void *languages, char *name, int size, const char *separator,
    int isTraced)
{
    if (isEither(name == 0, size == 0))
        return -1;
    *name = 0;
    if (way) {
        if (!readWayName(languages, name, size, way, separator, 0))
            return 0;
    } else {
        if (!readTwidName(languages, name, size, twid & 0xffff7ffe, separator, 0))
            return 0;
    }
    if (isTraced)
        kdvTrace(&traceKdvWay, s_getName, twid);
    return -1;
}

void closeSection(int isKept)
{
    if (s_isOpen) {
        if (isKept && s_hasGap) {
            SRtlSection *section = &s_sections[s_nextSection];
            section->m_flags = s_openLength | SECTION_NEW | SECTION_LAST;
            section->m_twid = 0;
            section->m_start = s_openStart;
            section->m_end = s_openEnd;
            s_nextSection = nextFreeSection(s_nextSection, 1);
            s_sectionCount++;
            s_addedCount++;
            s_changes |= 8;
        }
        s_totalLength -= s_openLength;
        if (s_totalLength < 0)
            s_totalLength = 0;
    }
    resetOpenSection();
}

static inline void growOpenSection(int position, int length)
{
    s_isOpen = 1;
    s_openLength += length;
    if (s_openStart == -1)
        s_openStart = position;
    if (s_openEnd < position)
        s_openEnd = position;
}

static inline int openRoute(int mode)
{
    if (mode < 0 || s_route.isInvalid() < 0) {
        if (mode < 0 || s_routeState != ROUTE_WAITING) {
            s_sectionCount = 0;
            s_newestSection = 0;
            s_nextSection = 0;
            s_isFirst = 1;
            s_isFinished = 0;
            s_totalLength = 0;
            s_namedLength = 0;
            s_roadKinds = -1;
            s_isComplete = 0;
            resetOpenSection();
            s_languages.init(5, getTextTable());
            s_changes = 16;
            s_addedCount = 0;
            s_removedCount = 0;
            s_unreadCount = 0;
            s_routeState = ROUTE_WAITING;
        }
        s_route.open();
        if (s_route.isInvalid() < 0)
            return -1;
    }
    s_routeState = ROUTE_OPEN;
    return 0;
}

static inline short removePassedSections()
{
    CRtlRoute route;
    route.open();
    if (route.isInvalid() < 0) {
        kdvTrace(&traceKdv, s_noHandle);
        s_route.close();
        return -1;
    }
    unsigned twid = route.current();
    int position = route.position();
    if (twid) {
        int index = s_newestSection;
        while (s_nextSection != index) {
            if (s_sections[index].m_start >= position) {
                if (s_newestSection != index && s_sections[index].m_start > position)
                    index = nextFreeSection(index, -1);
                while (s_newestSection != index && s_sectionCount > 0) {
                    int removed = nextFreeSection(s_newestSection, 1);
                    s_sectionCount--;
                    s_newestSection = removed;
                    s_removedCount++;
                    s_changes |= 4;
                    if ((s_sections[removed].m_flags & SECTION_KIND) != SECTION_GAP) {
                        s_sections[removed].m_flags |= SECTION_NEW | SECTION_FIRST;
                        s_unreadCount++;
                    }
                }
                break;
            }
            index = nextFreeSection(index, 1);
        }
    }
    return 0;
}

static inline int isSameSection(unsigned twid, short level)
{
    if (twid >> 16 == s_twid >> 16 && xacIsSameVector(s_twid, twid) == 1) {
        if (s_level != level) {
            s_level = level;
            s_isLevelComplete = (getLoadedLayers(-1, level, 1) >> 7 ^ 1) & 1;
        }
    } else {
        return 0;
    }
    return s_isLevelComplete;
}

static inline void finishSections()
{
    int last = nextFreeSection(s_nextSection, -1);
    if (!s_isFinished) {
        if (s_sections[last].m_flags == 0) {
            s_totalLength -= s_openLength;
            if (s_totalLength < 0)
                s_totalLength = 0;
            s_sections[last].m_flags = s_totalLength | SECTION_NEW | SECTION_LAST;
            s_unreadCount++;
        }
        closeSection(s_isOpen);
        SRtlSection *section = &s_sections[s_nextSection];
        section->m_flags = 0;
        const SRtlSection *source = &s_sections[last];
        section->m_twid = source->m_twid;
        section->m_start = source->m_start;
        section->m_end = source->m_end;
        s_nextSection = nextFreeSection(s_nextSection, 1);
        s_sectionCount++;
        s_addedCount++;
        s_changes |= 8;
        s_isFinished = 1;
        s_totalLength = 0;
        s_roadKinds = -1;
    } else {
        if (s_sectionCount > 0) {
            s_sections[last].m_flags = s_sections[last].m_flags & ~SECTION_KIND | SECTION_NEW | SECTION_GAP;
            s_isComplete = 1;
            s_unreadCount++;
        }
        while (s_changes == 0)
            s_changes = 2;
        kdvTrace(&traceKdv, s_endSearch, rgTime());
    }
}

int updateSections(int mode)
{
    char name[NAME_SIZE];
    SRtlLink link;
    int last;
    char *current;
    int isChanged;
    unsigned short count;
    if (openRoute(mode) < 0)
        return -1;
    int result = removePassedSections();
    if (result < 0)
        return result;
    if (s_sectionCount >= SECTION_LIMIT)
        return 1;
    if (s_isComplete)
        return 1;
    s_isFirst = 0;
    if (s_sectionCount == 0) {
        kdvTrace(&traceKdv, s_startSearch, rgTime());
        s_isFirst = 1;
        s_totalLength = 0;
        s_namedLength = 0;
        s_roadKinds = -1;
        s_level = -1;
    }
    unsigned twid = s_route.current();
    if (!twid)
        twid = s_route.next();
    int position = s_route.position();
    if (s_isFirst) {
        getSectionName(twid, 0, &s_languages, s_name, NAME_SIZE, s_separator, 0);
        s_twid = twid;
    }
    name[0] = 0;
    int state = SEARCH_GOING;
    int startTime = rgTime();
    count = 1;
    for (;;) {
        if (!twid) {
            if (s_twid)
                extendSection(s_twid, position);
            s_name[0] = 0;
            s_twid = twid;
            state = SEARCH_FINISHED;
            break;
        }
        if (readLink(twid & 0xffff7ffe, twid & 1, &link)) {
            state = SEARCH_FAILED;
            break;
        }
        if ((link.m_state >> 9 & 3) != 1) {
            state = SEARCH_FAILED;
            break;
        }
do { if (twid != s_twid) { if (isSameSection(twid, link.m_level)) {current = s_name;
isChanged = 0;
break;} } else {current = s_name;
isChanged = 0;
break;} getSectionName(twid, link.m_way, &s_languages, name, NAME_SIZE, s_separator, 0);
current = name;
isChanged = strcmp(s_name, name);
} while (0);
        if (!isChanged) {
            s_twid = twid;
            extendSection(twid, position);
        }
        if (isNewName(isChanged, current) || (s_isFirst && !s_name[0])) {
            state = SEARCH_NAMED;
            break;
        }
        if (!isChanged && *current && s_openLength && (s_openLength < s_gapLength || s_openLength < 100)) {
            s_namedLength += s_openLength;
            if (s_namedLength > s_totalLength)
                s_namedLength = s_totalLength;
        }
        if (*current && s_openLength < s_gapLength)
            resetOpenSection();
        if (isEither(s_isFirst != 0, isChanged != 0) && !hasFlags(link.m_roadFlags, 0x300) && !hasFlags(link.m_laneFlags, 0x80)) {
            growOpenSection(position, link.m_length);
        }
        s_totalLength += link.m_length;
        if (!isChanged)
            s_namedLength += link.m_length;
        if (!(link.m_roadFlags & 0x300))
            s_roadKinds &= ~1;
        if (!(link.m_laneFlags & 0x1600000))
            s_roadKinds &= ~2;
        twid = s_route.next();
        position = s_route.position();
        if (rgTime() - startTime > MAX_SEARCH_TIME)
            break;
        if (++count == 0)
            break;
    }
    switch (state) {
    case SEARCH_FAILED:
        return -1;
    case SEARCH_NAMED:
            last = -1;
            if (s_sectionCount > 0)
                last = nextFreeSection(s_nextSection, -1);
            if (!s_isFirst && ((hasBit(s_roadKinds, 0) && s_totalLength < 50)
                || (hasBit(s_roadKinds, 1) && s_totalLength < 100))) {
                s_roadKinds = -1;
                if (count < SHORT_SEARCH) {
                    s_totalLength += link.m_length;
                    s_route.next();
                    s_twid = twid;
                    if (current != s_name)
                        strcpy(s_name, current);
                    int length = link.m_length;
                    if (s_sectionCount > 1) {
                        int before = nextFreeSection(s_nextSection, -2);
                        if (s_sections[last].m_start - s_sections[before].m_end == 1) {
                            char beforeName[NAME_SIZE];
                            getSectionName(s_sections[before].m_twid, 0, &s_languages, beforeName, NAME_SIZE, s_separator, 0);
                            if (!strcmp(beforeName, current)) {
                                s_sectionCount--;
                                s_nextSection = last;
                                s_sections[before].m_end = s_sections[last].m_end;
                                s_totalLength += s_sections[before].m_flags & SECTION_LENGTH;
                                s_namedLength = length + (s_sections[before].m_flags & SECTION_LENGTH);
                                s_totalLength += s_sections[last].m_flags & SECTION_LENGTH;
                                s_sections[before].m_flags = 0;
                            }
                        }
                    }
                }
            } else {
                s_twid = twid;
                if (current != s_name)
                    strcpy(s_name, current);
                closeSection(s_isOpen && s_openLength > s_gapLength);
                SRtlSection *section = &s_sections[s_nextSection];
                section->m_twid = twid;
                section->m_start = position;
                section->m_end = position;
                section->m_flags = 0;
                if (s_sectionCount == 0)
                    section->m_flags = SECTION_FIRST;
                s_nextSection = nextFreeSection(s_nextSection, 1);
                s_sectionCount++;
                s_addedCount++;
                s_changes |= 8;
                int length = s_totalLength;
                if (s_namedLength < length)
                    length = s_namedLength;
                if (last >= 0) {
                    if (s_sections[last].m_flags == 0) {
                        s_sections[last].m_flags = length | SECTION_NEW | SECTION_LAST;
                        s_unreadCount++;
                    } else if ((s_sections[last].m_flags & SECTION_LENGTH) == 0) {
                        s_sections[last].m_flags |= length | SECTION_NEW | SECTION_LAST;
                        s_unreadCount++;
                    }
                }
                s_totalLength = 0;
                s_namedLength = 0;
                s_roadKinds = -1;
            }
        break;
    case SEARCH_FINISHED:
        finishSections();
        break;
    }
    return s_isComplete;
}

int takeChanges(short *added, short *removed, short *unread)
{
    int changes = s_changes;
    s_changes = 0;
    if (added) {
        *added = s_addedCount;
        s_addedCount = 0;
    }
    if (removed) {
        *removed = s_removedCount;
        s_removedCount = 0;
    }
    if (unread) {
        *unread = s_unreadCount;
        s_unreadCount = 0;
    }
    return changes;
}

int readSection(int index, unsigned *length, unsigned short *flags)
{
    SRtlSection *section = &s_sections[index];
    if (!section)
        return -1;
    if (length)
        *length = section->m_flags & SECTION_LENGTH;
    if (flags) {
        *flags = 0;
        if (hasBit(section->m_flags, SECTION_FIRST_BIT))
            *flags = 1;
        if (hasBit(section->m_flags, SECTION_GAP_BIT))
            *flags |= 4;
        if (hasBit(section->m_flags, SECTION_LAST_BIT))
            *flags |= 2;
    }
    section->m_flags &= ~SECTION_NEW;
    if (s_unreadCount > 0)
        s_unreadCount--;
    return 0;
}
