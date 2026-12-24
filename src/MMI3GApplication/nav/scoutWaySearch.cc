/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */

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

struct CSearchLinks {
    int m_values[7];
    unsigned int m_flags;
    CWayEnd m_from;
    CWayEnd m_to;
    int m_values3[7];
};

struct CSearchStep {
    int m_way;
    short m_startHeading;
    short m_endHeading;
    unsigned char m_class : 3;
    unsigned char m_isForward : 1;
    unsigned char m_isBackward : 1;
    unsigned char m_isAllowed : 1;
    char m_isReverse;
};

struct CConnectedWays {
    short m_count;
    int m_ways[36];
};

extern unsigned short scoutReadCount __asm__("d_09c43e36");
extern unsigned int searchCount __asm__("d_09c41ea4");
extern int searchBest __asm__("d_09c41ea8");
extern int searchBestDepth __asm__("d_09c41eac");
extern int searchedWays[] __asm__("d_09c42130");
extern unsigned char searchedDirections[] __asm__("d_09c42034");
extern int searchedCount __asm__("d_09c42518");
extern int searchState __asm__("d_09a32ac0");
extern int searchErrorCount __asm__("d_09c42030");

int readSearchWay(int way, int isReverse, CSearchWay *info) __asm__("FUN_08270134");
void setSearchStep(CSearchStep *step, const CSearchLink *link) __asm__("FUN_0823be18");
int searchWay(const CSearchStep *step, int depth, int target, int *ways, int maxDepth, int length)
    __asm__("FUN_0823bee0");

int readWayAt(int way, int isReverse, CSearchLinks *info) __asm__("FUN_082731a4");
int readWayLinks(int way, int isReverse, CSearchWay *info) __asm__("FUN_082700f0");
int hasConnection(int kind, CWayEnd from, CWayEnd to) __asm__("FUN_08273c08");
int readJunction(int way, char isReverse, CSearchWay *info) __asm__("FUN_08270110");
int turnAngle(short from, short to) __asm__("FUN_08e80cf8");
int collectConnectedWays(int way, int isReverse, CConnectedWays *ways, int roadClass) __asm__("FUN_0823c1bc");
int findWayPath(int from, int to, int *ways, int maxDepth) __asm__("FUN_0823c480");

inline int readWay(int way, int isReverse, CSearchLinks &info)
{
    if (readWayAt(way, isReverse, &info))
        return 1;
    return 0;
}

inline int hasWay(const CConnectedWays *ways, const CSearchLink &link)
{
    int result = 0;
    for (int i = 0; i < ways->m_count; i++) {
        if (ways->m_ways[i] == link.m_way) {
            result = 1;
            break;
        }
    }
    return result;
}

int collectConnectedWays(int way, int isReverse, CConnectedWays *ways, int roadClass)
{
    if (!ways)
        return -1;
    ways->m_count = 0;
    CSearchWay info;
    CSearchLinks start;
    int i;
    int j;
    if (!readWay(way, isReverse, start)) {
        if (!hasConnection(start.m_flags >> 8 & 3, start.m_from, start.m_to))
            ways->m_ways[ways->m_count++] = way;
    }
    searchedWays[0] = way;
    int index = 0;
    searchedDirections[0] = isReverse;
    searchedCount = 1;
    int isFirst = 1;
    do {
        way = searchedWays[index];
        isReverse = (signed char)searchedDirections[index];
        scoutReadCount++;
        if (!readWayLinks(way, isReverse, &info)) {
            if (isFirst) {
                for (i = 0; i < info.m_linkCount; i++) {
                    if (hasConnection((info.m_links + i)->m_flags >> 8 & 3, info.m_links[i].m_from, info.m_links[i].m_to)) {
                        isFirst = 0;
                        break;
                    }
                }
                if (isFirst)
                    return -1;
            }
            for (i = 0; i < info.m_linkCount; i++) {
                const CSearchLink &link = info.m_links[i];
                if (roadClass < 0 || link.getClass() == roadClass) {
                    if (!hasConnection(link.getKind(), link.m_from, link.m_to)) {
                        if (hasWay(ways, link))
                            goto known;
                        if (ways->m_count > 35)
                            goto full;
                        ways->m_ways[ways->m_count++] = link.m_way;
                    } else {
                        for (j = 0; j != searchedCount; j++) {
                            if (link.m_way == searchedWays[j] && link.m_isReverse == searchedDirections[j])
                                goto known;
                        }
                        if (searchedCount <= 249) {
                            searchedWays[searchedCount] = link.m_way;
                            searchedDirections[searchedCount] = link.m_isReverse;
                            searchedCount++;
                        }
                    }
                }
            known:;
            }
        }
        index++;
    } while (index != searchedCount);
full:
    return 0;
}

inline int readTarget(int way, int isReverse, CSearchLinks &info)
{
    if (readWayAt(way, isReverse, &info) == -1)
        return -1;
    return 0;
}

int findWayPath(int from, int to, int *ways, int maxDepth)
{
    int wayMask = 0xffff7ffe;
    int target = to & wayMask;
    searchBest = 0x7fffffff;
    searchErrorCount = 0;
    searchCount = 0;
    if (!from)
        return 0;
    CSearchWay info;
    CSearchLinks start;
    if (readTarget(target, to & 1, start) == -1)
        return -2;
    CConnectedWays connected;
    int isReverse = from & 1;
    if (collectConnectedWays(from & wayMask, isReverse, &connected, -1) == -1)
        return 0;
    int i;
    if (!hasConnection(start.m_flags >> 8 & 3, start.m_from, start.m_to)) {
        for (i = 0; i < connected.m_count; i++) {
            if (connected.m_ways[i] == target)
                break;
        }
        if (i == connected.m_count)
            return 0;
    } else {
        for (i = 0; i < searchedCount; i++) {
            if (searchedWays[i] == target)
                break;
        }
        if (i == searchedCount)
            return 0;
    }
    searchBestDepth = -1;
    scoutReadCount++;
    if (readSearchWay(from & 0xffff7ffe, isReverse, &info))
        return -2;
    for (i = 0; i < info.m_linkCount; i++) {
        if (info.m_links[i].m_isReverse == 1 ? (info.m_links[i].m_way | 1) == to : info.m_links[i].m_way == to) {
            if (info.m_links[i].m_way == (from & 0xffff7ffe)) {
                int bestAngle = -50;
                int best = -1;
                if (!readJunction(info.m_links[i].m_way, isReverse, &info)) {
                    for (int j = 0; j < info.m_linkCount; j++) {
                        if (info.m_links[j].m_way != info.m_way) {
                            int angle;
                            if (info.m_isEnd)
                                angle = turnAngle(info.m_links[j].m_heading, info.m_heading);
                            else
                                angle = (short)-turnAngle(info.m_links[j].m_heading, info.m_heading);
                            if (angle < bestAngle) {
                                best = j;
                                bestAngle = angle;
                            }
                        }
                    }
                    if (best != -1 && (unsigned short)(info.m_links[best].m_flags >> 31) && ((info.m_links + best)->m_flags & 24) != 24
                        && ((info.m_links + best)->m_flags >> 3 & 3) - info.m_links[best].m_isReverse != 1)
                        return 0;
                } else {
                    return 0;
                }
            } else if ((unsigned short)(info.m_links[i].m_flags >> 31)) {
                return 0;
            }
        }
    }
    for (i = 0; i < info.m_linkCount; i++) {
        CSearchStep step;
        searchState = 2;
        setSearchStep(&step, &info.m_links[i]);
        int error = searchWay(&step, 0, to, ways, maxDepth, 0);
        searchState = 0;
        if (error < 0)
            return error;
    }
    return searchBestDepth == -1 ? 0 : searchBestDepth + 1;
}
