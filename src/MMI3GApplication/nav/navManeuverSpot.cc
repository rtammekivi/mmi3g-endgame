/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 _ZN6SPointC1ERKS_=0x082c30bc __movstrSI12_i4=0x0804d180 */
struct SPoint {
    SPoint();
    SPoint(const SPoint &point);
    int m_x;
    int m_y;
    int m_8;
};

struct SManeuverSpot {
    SPoint m_point;
    int m_radius;
    int m_10;
    int m_14;
};

struct SVectorPoint {
    int m_0[2];
    SPoint m_point;
};

struct SManeuver {
    char m_0[28];
    SPoint m_center;
    char m_28[56];
    char m_62[12];
    char m_6c[58];
    short m_width;
    char m_a8[380];
    SManeuverSpot m_spot;
};


int isPointEmpty(const SPoint *point) __asm__("FUN_082990e0");
const SPoint *spotPoint(const SManeuverSpot *spot) __asm__("FUN_082a41a0");
SPoint middlePoint(SPoint *point, const char *points) __asm__("FUN_082c3184");
int distanceTo(const SPoint *point, const void *other) __asm__("FUN_082c31b4");
const int *longerOf(const int *length, const int *other) __asm__("FUN_082c44f8");
unsigned int pointCount(const void *points) __asm__("FUN_082c4512");
const SVectorPoint *pointAt(const void *points, unsigned int index) __asm__("FUN_082c4522");

void fillSpot(SManeuverSpot *spot, const SManeuver *maneuver, const void *points) __asm__("FUN_082c453c");

void fillSpot(SManeuverSpot *spot, const SManeuver *maneuver, const void *points)
{
    if (isPointEmpty(&spot->m_point)) {
        if (!isPointEmpty(spotPoint(&maneuver->m_spot)))
            *spot = maneuver->m_spot;
        else {
            spot->m_point = SPoint(maneuver->m_center);
            spot->m_point = middlePoint(&spot->m_point, maneuver->m_62);
        }
    }
    int length = distanceTo(&spot->m_point, &maneuver->m_center);
    spot->m_radius = *longerOf(&length, &spot->m_radius);
    length = distanceTo(&spot->m_point, maneuver->m_62);
    spot->m_radius = *longerOf(&length, &spot->m_radius);
    if (spot->m_radius <= 0)
        spot->m_radius = 1;
    spot->m_10 = *longerOf(&spot->m_10, &spot->m_radius);
    for (unsigned int i = 0; i < pointCount(points); i++) {
        length = distanceTo(&spot->m_point, &pointAt(points, i)->m_point);
        spot->m_10 = *longerOf(&spot->m_10, &length);
    }
    if (maneuver->m_width > 0)
        spot->m_14 = maneuver->m_width;
}
