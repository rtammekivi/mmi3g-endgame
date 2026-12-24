/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: _ZN13CDatabaseKindC1Ev=0x0938bcd4 */
extern const char g_databaseError[] __asm__("d_09d2aa68");
extern const char g_lineFormat[] __asm__("s_09a1e548");

void warnDatabase(const void *config, const char *format, ...) __asm__("FUN_08e832b0");

struct SMapPoint {
    int m_x;
    int m_y;
    int m_8;
};

class CDatabaseKind {
public:
    CDatabaseKind();

private:
    int m_kind;
};

int getDatabaseVersion(const CDatabaseKind *kind, const unsigned *database) __asm__("FUN_0938bce8");
int getSegmentPoints(unsigned segment, SMapPoint *first, SMapPoint *last) __asm__("FUN_08ed9abc");
static inline int isEven(unsigned value)
{
    return !(value & 1);
}

class CPointMatch {
public:
    int getDistance(const SMapPoint *point) const __asm__("FUN_0827c6ac");

    int m_x;
    int m_y;
    int m_8;
};

class CDatabaseMatch {
public:
    unsigned getDistance(const unsigned *database) __asm__("FUN_0938be30");

private:
    enum { Unknown = 0x7fffffff, Farthest = 0x7ffffffe, HighestLevel = 4, LevelShift = 24 };

    enum { KindMask = 0xf0000000, SegmentKind = 0x80000000, LevelMask = 0x7f000000, NoPoint = 0xffffff };

    void getLimits(int kind, int *first, int *second) __asm__("FUN_0820e344");
    int getLevel(const unsigned *database) __asm__("FUN_08ede2e0");

    int m_0[2];
    int m_firstLimit;
    int m_secondLimit;
    int m_16[3];
    CPointMatch m_first;
    CPointMatch m_last;
    int m_isVersionUsed;
};

unsigned CDatabaseMatch::getDistance(const unsigned *database)
{
    unsigned result = Unknown;
    getLimits(0, &m_firstLimit, &m_secondLimit);
    unsigned distance = getLevel(database);
    if ((int)distance <= HighestLevel) {
        distance <<= LevelShift;
        if (m_isVersionUsed) {
            CDatabaseKind kind;
            if (getDatabaseVersion(&kind, database) > 0 ? isEven(distance >> LevelShift) : distance >> LevelShift & 1)
                distance++;
        }
        if ((*database & KindMask) == SegmentKind && (m_first.m_x || m_first.m_y || m_last.m_x || m_last.m_y)) {
            SMapPoint first;
            SMapPoint last;
            if (getSegmentPoints(*database, &first, &last) == 0) {
                result = distance + m_first.getDistance(&first) + m_last.getDistance(&last);
                int isTooFar = result >> 31;
                isTooFar |= result == Unknown;
                if (isTooFar)
                    result = Farthest;
            } else {
                warnDatabase(g_databaseError, g_lineFormat, 113, -1);
            }
        } else {
            result = distance;
            if ((*database & KindMask) != SegmentKind && (m_first.m_x || m_first.m_y || m_last.m_x || m_last.m_y)) {
                result = distance & LevelMask;
                result += NoPoint;
            }
        }
    }
    return result;
}
