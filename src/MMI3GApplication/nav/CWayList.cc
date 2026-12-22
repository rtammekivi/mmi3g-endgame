/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
class CWayList {
public:
    bool append(const int &way) __asm__("FUN_08226a82");

private:
    int m_value;
    int *m_ways;
    int m_count;
    int m_capacity;
};

bool CWayList::append(const int &way)
{
    bool isAppended = false;
    if (m_count != m_capacity) {
        m_ways[m_count++] = way;
        isAppended = true;
    }
    return isAppended;
}

class CManeuverWayPart {
public:
    int m_values[12];
};

class CManeuverParts {
public:
    CManeuverWayPart getNextWay() const __asm__("FUN_082207b8");

private:
    int m_values[24];
    CManeuverWayPart m_nextWay;
};

CManeuverWayPart CManeuverParts::getNextWay() const
{
    return m_nextWay;
}

extern short searchCounts[][8] __asm__("d_09c425e8");

void countSearch(int isSecond, int type) __asm__("FUN_0823f488");

void countSearch(int isSecond, int type)
{
    searchCounts[isSecond ? 1 : 0][type]++;
}

class CWayVisitor {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int visit(int way, int segment, int offset, int from, int to, int flags);

    int visitShort(int way, int segment, int offset, short from, short to, int mode, int flags) __asm__("FUN_0822c45c");
};

int CWayVisitor::visitShort(int way, int segment, int offset, short from, short to, int mode, int flags)
{
    return visit(way, segment, offset, from, to, flags);
}
