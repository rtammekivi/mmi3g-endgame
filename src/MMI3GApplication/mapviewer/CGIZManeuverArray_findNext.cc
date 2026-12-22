/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 __movstrSI12_i4=0x0804d180 */
#include "CGIZManeuverArray.h"
#include "CGManeuverTile.h"
#include "CHBTrace.h"

double squareRoot(double value) __asm__("FUN_08048dcc");

enum CGCoordinateSystem { COORDINATES_MERCATOR = 3, COORDINATES_WGS84 = 5 };

int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

extern const CHBTraceInfo traceFindNextIntersection __asm__("d_09d0f34c");
extern const char s_maneuverAmount[] __asm__("s_0983a0bc");
extern const char s_maneuverId[] __asm__("s_0983a0d4");
extern const char s_alreadyLoaded[] __asm__("s_0983a0f4");
extern const char s_radius[] __asm__("s_0983a110");
extern const char s_result[] __asm__("s_0983a128");

struct CGMercatorPosition {
    int m_x;
    int m_y;
    int m_scale;
};

int calculateScale(CGMercatorPosition *position) __asm__("FUN_08ca82f0");
void movePosition(CGMercatorPosition *position, int x, int y) __asm__("FUN_08ca7fdc");

struct CGMapPoint {
    int m_x;
    int m_y;
};

struct CGMapArea {
    CGMapPoint m_position;
    CGMapPoint m_size;
};

struct CGManeuverPath {
    const CGMapPoint &center() const { return m_center; }

    CGMapArea m_scale;
    CGMapArea m_actualScale;
    CGMapArea m_window;
    CGMapArea m_windowScale;
    CGMapArea m_actualWindow;
    CGMapPoint m_center;
    CGMapArea m_bounds;
    CGMapArea m_streetBounds;
    float m_lineWidth;
};

inline int minimum(int a, int b) { return a < b ? a : b; }
inline int maximum(int a, int b) { return a > b ? a : b; }

int CGIZManeuverArray::findNextIntersection(const CGManeuverTile *tiles, int amount, int &bottom, int &top, int &left,
                                            int &right, unsigned short *ids, unsigned char &combination,
                                            const CGManeuverPath &path, unsigned minimumRadius) const
{
    CHBTrace trace(&traceFindNextIntersection);
    trace.info(s_maneuverAmount, m_count);
    int isFound = 0;
    unsigned short i = 0;
    while (ids && i < m_count) {
        if (m_maneuvers[i].m_state) {
            trace.info(s_maneuverId, m_maneuvers[i].m_id);
            int isLoaded = 0;
            if (tiles) {
                for (int j = amount - 1; j >= 0; j--) {
                    if (tiles[j].isLoaded() && tiles[j].hasManeuver(m_maneuvers[i].m_id)) {
                        trace.info(s_alreadyLoaded);
                        isLoaded = 1;
                        break;
                    }
                }
            }
            if (isLoaded) {
                i += m_maneuvers[i].m_state;
                continue;
            }
            const CGManeuver *maneuver = &m_maneuvers[i];
            left = 0x7fffffff;
            bottom = 0x7fffffff;
            right = 0x80000000;
            top = 0x80000000;
            short remaining = combination = maneuver->m_state;
            unsigned radius = maneuver->m_2c;
            if (path.m_lineWidth != 0) {
                double width = path.center().m_x - path.m_scale.m_position.m_x;
                const double height = path.m_scale.m_position.m_x + path.m_scale.m_size.m_x - path.center().m_x;
                if (height > width)
                    width = height;
                width = width / path.m_lineWidth;
                const unsigned distance = (unsigned)squareRoot(width * width + height * height);
                if (distance > radius)
                    radius = distance;
            }
            trace.info(s_radius, radius, minimumRadius);
            if (radius < minimumRadius)
                radius = minimumRadius;
            while (--remaining >= 0) {
                if (maneuver) {
                    CGMercatorPosition position;
                    CGMercatorPosition first;
                    CGMercatorPosition last;
                    const unsigned short sizes[2] = { radius, radius };
                    const int longitudes[2] = { maneuver->m_positions[3].m_x, maneuver->m_positions[0].m_x };
                    const int latitudes[2] = { maneuver->m_positions[3].m_y, maneuver->m_positions[0].m_y };
                    for (signed char k = 1; k >= 0; k--) {
                        convertPosition(COORDINATES_WGS84, longitudes[k], latitudes[k], COORDINATES_MERCATOR, &position.m_x,
                                        &position.m_y);
                        calculateScale(&position);
                        first = position;
                        last = first;
                        movePosition(&first, -sizes[k], sizes[k]);
                        movePosition(&last, sizes[k], -sizes[k]);
                        convertPosition(COORDINATES_MERCATOR, first.m_x, first.m_y, COORDINATES_WGS84, &position.m_x,
                                        &position.m_y);
                        left = minimum(position.m_x, left);
                        top = maximum(position.m_y, top);
                        convertPosition(COORDINATES_MERCATOR, last.m_x, last.m_y, COORDINATES_WGS84, &position.m_x,
                                        &position.m_y);
                        right = maximum(position.m_x, right);
                        bottom = minimum(position.m_y, bottom);
                    }
                    maneuver++;
                }
            }
            ids[0] = m_maneuvers[i].m_id;
            if (combination > 1)
                ids[1] = m_maneuvers[i + 1].m_id;
            trace.info(s_result, ids[0], ids[1], combination);
            isFound = 1;
            break;
        } else {
            i++;
        }
    }
    return isFound;
}
