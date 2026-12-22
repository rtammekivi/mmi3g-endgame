/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
enum { NO_WAY = 0x3ffff };

int isSameWay(int first, int second) __asm__("FUN_082235cc");

class CManeuverRoad {
public:
    int isValid() const __asm__("FUN_082274a0");

    int m_from;
    int m_values[2];
    int m_to;
};

int isSameRoad(const CManeuverRoad &road, const CManeuverRoad &other) __asm__("FUN_082274c4");

int isSameRoad(const CManeuverRoad &road, const CManeuverRoad &other)
{
    int isSame = 0;
    if (!road.isValid() && !other.isValid()) {
        isSame = 1;
    } else if (!road.isValid() || !other.isValid()) {
        isSame = 0;
    } else if (road.m_to == NO_WAY && other.m_to == road.m_to &&
               (road.m_from == other.m_from || isSameWay(road.m_from, other.m_from))) {
        isSame = 1;
    } else if (road.m_from == NO_WAY && other.m_from == road.m_from &&
               (road.m_to == other.m_to || isSameWay(road.m_to, other.m_to))) {
        isSame = 1;
    } else if (road.m_to == other.m_to && road.m_from == other.m_from) {
        isSame = 1;
    } else if (road.m_to == other.m_to) {
        isSame = isSameWay(road.m_from, other.m_from);
    } else if (road.m_from == other.m_from) {
        isSame = isSameWay(road.m_to, other.m_to);
    } else if (road.m_from == NO_WAY && road.m_to != NO_WAY && other.m_to == NO_WAY) {
        isSame = isSameWay(road.m_to, other.m_from);
    } else if (road.m_from != NO_WAY && road.m_to == NO_WAY && other.m_from == NO_WAY && other.m_to != NO_WAY) {
        isSame = isSameWay(road.m_from, other.m_to);
    } else if (road.m_to != other.m_to && road.m_from != other.m_from) {
        isSame = 0;
        if (isSameWay(road.m_to, other.m_to) && isSameWay(road.m_from, other.m_from))
            isSame = 1;
    }
    return isSame;
}
