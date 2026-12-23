/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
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
    SECTION_LAST = 0x20000000,
    SECTION_NEW = 0x80000000
};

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
