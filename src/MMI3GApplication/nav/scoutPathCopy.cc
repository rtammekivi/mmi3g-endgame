/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: longjmp=0x08049cac memset=0x0804b7cc _setjmp=0x0804cb0c __sigjmp_prolog=0x0804c578 */
#include "CNavTrace.h"

extern "C" void longjmp(int *jump, int value) __attribute__((noreturn));
extern "C" int _setjmp(int *jump);
void *clearMemory(void *to, int value, unsigned int size) __asm__("memset");
extern "C" void __sigjmp_prolog(int *jump, int isSaved);

extern const CNavTraceChannel scoutTrace __asm__("d_09bf0114");
extern const char s_copyPath[] __asm__("s_09426650");

struct CScoutLink {
    int m_values[3];
    CScoutLink *m_previous;
    char m_isClosed;
    unsigned char m_wayCount;
    CScoutLink *m_next;
    int m_values2[18];
    int m_ways[1];
};

struct CWayEnd {
    char m_value[4];
};

struct CSearchLink {
    int m_way;
    int m_values[3];
    unsigned int m_flags;
    CWayEnd m_from;
    CWayEnd m_to;
    int m_values2[6];
    short m_heading;
    char m_isReverse;

    int getClass() const { return m_flags & 7; }
    int getKind() const { return m_flags >> 8 & 3; }
};

struct CSearchWay {
    int m_values[3];
    int m_way;
    int m_values2[3];
    unsigned int m_flags;
    CWayEnd m_from;
    CWayEnd m_to;
    unsigned int m_unused : 8;
    unsigned int m_isEnd : 1;
    unsigned int m_unused2 : 23;
    int m_values3[5];
    short m_heading;
    short m_unused3;
    short m_linkCount;
    CSearchLink m_links[12];
};

struct CRouteFlags {
    unsigned int m_isValid : 1;
    unsigned int m_unused : 4;
    unsigned int m_usesTraffic : 1;
    unsigned int m_isScout : 1;
    unsigned int m_avoidsFerries : 1;
    unsigned int m_hasTolls : 1;
    unsigned int m_hasMotorways : 1;
    unsigned int m_avoidsMotorways : 1;
    unsigned int m_avoidsTolls : 1;
    unsigned int m_unused2 : 20;
};

class CWayListWriter {
public:
    void init(int handle) __asm__("FUN_0823d474");
    void reset() __asm__("FUN_0823cbf0");
    void setFlags(CRouteFlags flags) __asm__("FUN_0823cc64");
    void apply(int mode) __asm__("FUN_0823cc24");
    int append(int way) __asm__("FUN_0823cdbc");
    int appendNext(int way) __asm__("FUN_0823ce14");
    void finishPart() __asm__("FUN_0823d200");
    void skipPart() __asm__("FUN_0823d1b4");
    int isComplete() __asm__("FUN_0823cb40");
    int write() __asm__("FUN_0823ca58");
};

extern int scoutJump[] __asm__("d_09c42608");
extern int scoutCopyError __asm__("d_09c4528c");
extern bool isScoutForward __asm__("d_09c43f38");
extern int scoutFlags __asm__("d_09c41610");
extern unsigned short scoutWarningCount __asm__("d_09c4160c");
extern short scoutBlockCount __asm__("d_09c43fc4");
extern int searchBestDepth __asm__("d_09c41eac");
extern CWayListWriter wayListWriter __asm__("d_09c4251c");
extern short usesTraffic __asm__("d_09c43f3a");
extern char avoidsFerries __asm__("d_09c43e76");
extern char avoidsTolls __asm__("d_09c43e75");
extern char avoidsMotorways __asm__("d_09c43e74");

void readRouteFlags(CRouteFlags *flags) __asm__("FUN_0823bd84");
int readSearchWay(int way, int isReverse, CSearchWay *info) __asm__("FUN_082700f0");
int findWayPath(int from, int to, int *ways, int maxDepth) __asm__("FUN_0823c480");
void traceMissingWay(int from, int to) __asm__("FUN_0823850c");
int isScoutRunning() __asm__("FUN_0821e4ec");
int isScoutAllowed() __asm__("FUN_0823bdf8");
int copyScoutPath(CScoutLink *link, int mode) __asm__("FUN_08238634");

static inline void copyWays(int from, int to)
{
    int ways[96];
    CSearchWay info;
    if ((to & 0xffff7ffe) == (from & 0xffff7ffe) && readSearchWay(from & 0xffff7ffe, from & 1, &info) == -1) {
        if (!wayListWriter.append(to))
            longjmp(scoutJump, 48);
    } else {
        int count = findWayPath(from, to, ways, 96);
        if (count <= 0 && (from & 0xffff7ffe) == (to & 0xffff7ffe)) {
            if (wayListWriter.appendNext(to))
                return;
            traceMissingWay(from, to);
            longjmp(scoutJump, 48);
        }
        if (count < 0) {
            traceMissingWay(from, to);
            longjmp(scoutJump, 47);
        }
        searchBestDepth = 0;
        for (int i = 0; i < count; i++) {
            if (!wayListWriter.appendNext(ways[i])) {
                traceMissingWay(from, to);
                longjmp(scoutJump, 48);
            }
        }
        if (!wayListWriter.appendNext(to)) {
            traceMissingWay(from, to);
            longjmp(scoutJump, 48);
        }
    }
}

int copyScoutPath(CScoutLink *link, int mode)
{
    unsigned short index;
    int result;
    int isReversed;
    CScoutLink *root;
    short count;
    if ((scoutCopyError = (__sigjmp_prolog(scoutJump, 1), _setjmp(scoutJump))) == 0) {
        isScoutForward = false;
        CScoutLink *current = link;
        count = 0;
        result = 25;
        if (!current) {
        failed:
            __asm__ __volatile__("");
            return result;
        }
        navTrace(scoutTrace, s_copyPath);
        root = current->m_previous;
        wayListWriter.apply(mode);
        scoutFlags = mode;
        CRouteFlags flags;
        clearMemory(&flags, 0, sizeof(flags));
        readRouteFlags(&flags);
        flags.m_usesTraffic = usesTraffic != 0;
        flags.m_isValid = 1;
        if (avoidsFerries)
            flags.m_avoidsFerries = 1;
        if (avoidsTolls) {
            flags.m_avoidsTolls = 1;
            flags.m_hasTolls = 1;
        }
        if (avoidsMotorways) {
            flags.m_hasMotorways = 1;
            flags.m_avoidsMotorways = 1;
        }
        flags.m_isScout = 1;
        wayListWriter.setFlags(flags);
        scoutWarningCount = count;
        short depth = 0;
        for (;;) {
            if (depth++ > scoutBlockCount)
                longjmp(scoutJump, 57);
            if (!current->m_next)
                break;
            current->m_next->m_previous = current;
            current = current->m_next;
        }
        int way = 0;
        isReversed = 0;
    nextLink:
        if (current == root)
            isReversed = 1;
        if (current->m_wayCount) {
            index = 0;
        nextWay: {
            short position = isReversed ? current->m_wayCount - index - 1 : index;
            int next = current->m_ways[position];
            copyWays(way, next);
            scoutWarningCount++;
            count++;
            way = next;
            if (!(count & 15)) {
                if (!isScoutRunning()) {
                    __asm__ __volatile__("");
                    result = 2;
                    goto failed;
                }
                if (!isScoutAllowed()) {
                    __asm__ __volatile__("");
                    return 45;
                }
            }
        }
            if (++index < current->m_wayCount)
                goto nextWay;
        }
        if (isReversed) {
            current = current->m_next;
        } else {
            if (!current->m_previous)
                goto done;
            current = current->m_previous;
        }
        if (current)
            goto nextLink;
    done:
        return 0;
    }
    __asm__("" : "=m"(scoutCopyError));
    return scoutCopyError;
}
