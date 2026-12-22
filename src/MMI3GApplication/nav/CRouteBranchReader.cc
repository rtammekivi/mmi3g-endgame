/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CNavPlatformC1Ev=0x08229752 */
#include "CNavTrace.h"

extern const char s_branchError[] __asm__("s_094232bc");

class CNavPlatform {
public:
    CNavPlatform();

    int usesFilter() __asm__("FUN_082297b0");
    int usesTree() __asm__("FUN_08229794");
    int isUnknown() __asm__("FUN_0822977c");

private:
    int m_value;
};

struct CBranchWay {
    int m_way;
    int m_values[12];
    short m_value;
    char m_isReverse;
};

struct CWayVectors {
    short m_count;
    int m_ways[3];
};

int readFilteredBranches(int way, char isReverse, CWayVectors *vectors, short filter, int size) __asm__("FUN_082705ec");
int readBranches(int way, char isReverse, CWayVectors *vectors, int size) __asm__("FUN_082705c4");

class CRouteBranchReader {
public:
    bool read(const CBranchWay &way, CWayVectors *vectors, int *isFiltered) __asm__("FUN_08226b54");

private:
    int m_value;
    const CNavTraceChannel &m_trace;
    int m_values[5];
    short m_filter;
};

bool CRouteBranchReader::read(const CBranchWay &way, CWayVectors *vectors, int *isFiltered)
{
    bool isRead = true;
    CNavPlatform platform;
    if (platform.usesFilter()) {
        *isFiltered = 1;
        if (readFilteredBranches(way.m_way, way.m_isReverse, vectors, m_filter, 7)) {
            isRead = false;
            navTrace(m_trace, s_branchError, way.m_way, way.m_isReverse);
        }
    } else if (platform.usesTree()) {
        if (readBranches(way.m_way, way.m_isReverse, vectors, 7)) {
            isRead = false;
            navTrace(m_trace, s_branchError, way.m_way, way.m_isReverse);
        }
    } else if (platform.isUnknown()) {
        isRead = false;
    } else {
        vectors->m_count = 1;
        vectors->m_ways[0] = way.m_way;
    }
    return isRead;
}
