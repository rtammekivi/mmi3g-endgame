/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN7CHBListI12CScreenPointEC1Ev=0x08d12aa8 _ZN7CHBListI12CScreenPointED1Ev=0x08d12e04 _ZN7CHBListI12CScreenPointE6insertEiiPKS0_=0x08d16108 _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 _ZN7CHBListI12CScreenPointE6removeEii=0x09256d38 _ZN11CGLevelAreaC1ERKjRK7CHBListI12CScreenPointE=0x08d149a0 _ZN11CGLevelAreaC1Ev=0x08d1512c _ZN11CGLevelAreaD1Ev=0x08d131f8 _ZN13CGScaledPointC1ERKS_=0x09255f98 _ZN13CGScaledPointD1Ev=0x08d35c90 _ZN7CHBListI11CGLevelAreaE6resizeEiRKS0_=0x09257338 _ZN7CHBListI11CGLevelAreaE7reserveEi=0x09257268 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

int roundToInteger(double value) __asm__("FUN_09259a98");

struct CScreenPoint {
    CScreenPoint() : m_x(0), m_y(0) {}
    CScreenPoint(int x, int y) : m_x(x), m_y(y) {}
    CScreenPoint(const CScreenPoint &other) : m_x(other.m_x), m_y(other.m_y) {}
    ~CScreenPoint() {}
    CScreenPoint &operator+=(const CScreenPoint &other)
    {
        m_x += other.m_x;
        m_y += other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct CGScaledPoint {
    CGScaledPoint(const CGScaledPoint &other);
    ~CGScaledPoint();
    CGScaledPoint &operator=(const CGScaledPoint &other) __asm__("FUN_09255fb6");

    CScreenPoint m_point;
    float m_scale;
};

class CGScaledPointList {
public:
    int count() const { return m_count; }
    const CGScaledPoint &operator[](int index) const __asm__("FUN_09256d00");

private:
    int m_count;
};

struct CGLevelArea {
    CGLevelArea();
    CGLevelArea(const unsigned &level, const CHBList<CScreenPoint> &points);
    ~CGLevelArea();

    unsigned m_level;
    CHBList<CScreenPoint> m_points;
};

class CGLevelAreaTable : public CHBList<CGLevelArea> {
public:
    int find(const CGLevelArea &area) const __asm__("FUN_08d18774");
    int add(const CGLevelArea &area) __asm__("FUN_08d18a68");
    CGLevelArea &at(int index) __asm__("FUN_08d14610");
    int find(const unsigned &level) const { return find(CGLevelArea(level, CHBList<CScreenPoint>())); }
    void insert(const unsigned &level, const CHBList<CScreenPoint> &points) { add(CGLevelArea(level, points)); }
    int findOrAdd(const unsigned &level)
    {
        int index = find(level);
        if (index >= 0)
            return index;
        insert(level, CHBList<CScreenPoint>());
        return find(level);
    }
};

struct CGMapScaleLevel {
    float m_scale;
    int m_level;
};

class CGMapScaleLevelTable {
public:
    int count() const { return m_count; }
    const CGMapScaleLevel &at(int index) const __asm__("FUN_08d37a70");

private:
    int m_count;
};

void appendPoint(CHBList<CScreenPoint> &points, const CScreenPoint &point) __asm__("FUN_09256da4");

CGScaledPoint::CGScaledPoint(const CGScaledPoint &other) : m_point(other.m_point), m_scale(other.m_scale)
{
}

CGScaledPoint &CGScaledPoint::operator=(const CGScaledPoint &other)
{
    if (this != &other) {
        m_point.m_x = other.m_point.m_x;
        m_point.m_y = other.m_point.m_y;
        m_scale = other.m_scale;
    }
    return *this;
}

CScreenPoint interpolate(const CGScaledPoint &from, const CGScaledPoint &to, float scale) __asm__("FUN_09255ef0");
CScreenPoint interpolate(const CGScaledPoint &from, const CGScaledPoint &to, float scale)
{
    CScreenPoint point(from.m_point);
    CScreenPoint distance(to.m_point.m_x - from.m_point.m_x, to.m_point.m_y - from.m_point.m_y);
    float factor = (1.0f / scale - 1.0f / from.m_scale) / (1.0f / to.m_scale - 1.0f / from.m_scale);
    point += CScreenPoint(roundToInteger(distance.m_x * factor), roundToInteger(distance.m_y * factor));
    return point;
}

CHBList<CScreenPoint> &pointsOf(CGLevelAreaTable &areas, unsigned level) __asm__("FUN_092573b8");
CHBList<CScreenPoint> &pointsOf(CGLevelAreaTable &areas, unsigned level)
{
    return areas.at(areas.findOrAdd(level)).m_points;
}
