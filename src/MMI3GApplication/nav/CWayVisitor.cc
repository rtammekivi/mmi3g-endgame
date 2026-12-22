/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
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
