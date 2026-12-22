/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: fprintf=0x0804a7f0 */
#include "CGIZManeuverArray.h"

struct FILE;
extern "C" int fprintf(FILE *file, const char *format, ...);

extern const char s_maneuver[] __asm__("s_0983a154");
extern const char s_id[] __asm__("s_0983a164");
extern const char s_pointX[] __asm__("s_0983a178");
extern const char s_pointY[] __asm__("s_0983a194");
extern const char s_entryX[] __asm__("s_0983a1b0");
extern const char s_entryY[] __asm__("s_0983a1cc");
extern const char s_exitX[] __asm__("s_0983a1e8");
extern const char s_exitY[] __asm__("s_0983a200");
extern const char s_centreX[] __asm__("s_0983a218");
extern const char s_centreY[] __asm__("s_0983a234");
extern const char s_length[] __asm__("s_0983a250");
extern const char s_distance[] __asm__("s_0983a268");
extern const char s_radius[] __asm__("s_0983a280");
extern const char s_additionalInfo[] __asm__("s_0983a290");
extern const char s_kind[] __asm__("s_0983a2a8");
extern const char s_lineEnd[] __asm__("s_0983a2bc");

int convertPosition(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08ca85c4");

enum { COORDINATES_MERCATOR = 3, COORDINATES_WGS84 = 5 };

struct CGPlotPosition {
    int m_longitude;
    int m_latitude;
    int m_height;
};

void CGIZManeuverArray::write(unsigned id, FILE *file, unsigned char amount) const
{
    if (!file)
        return;
    unsigned char i = 0;
    while (i < m_count && m_maneuvers[i].m_id != id)
        i++;
    if (i >= m_count)
        return;
    if (!amount)
        amount = m_count;
    if (amount > m_count - i)
        amount = m_count - i;
    fprintf(file, s_maneuver, amount);
    while (amount-- && i < m_count) {
        CGPlotPosition position;
        convertPosition(COORDINATES_WGS84, m_maneuvers[i].m_pointX, m_maneuvers[i].m_pointY, COORDINATES_MERCATOR, &position.m_longitude, &position.m_latitude);
        fprintf(file, s_id, m_maneuvers[i].m_id);
        fprintf(file, s_pointX, m_maneuvers[i].m_pointX, position.m_longitude);
        fprintf(file, s_pointY, m_maneuvers[i].m_pointY, position.m_latitude);
        convertPosition(COORDINATES_WGS84, m_maneuvers[i].m_entryX, m_maneuvers[i].m_entryY, COORDINATES_MERCATOR, &position.m_longitude, &position.m_latitude);
        fprintf(file, s_entryX, m_maneuvers[i].m_entryX, position.m_longitude);
        fprintf(file, s_entryY, m_maneuvers[i].m_entryY, position.m_latitude);
        convertPosition(COORDINATES_WGS84, m_maneuvers[i].m_exitX, m_maneuvers[i].m_exitY, COORDINATES_MERCATOR, &position.m_longitude, &position.m_latitude);
        fprintf(file, s_exitX, m_maneuvers[i].m_exitX, position.m_longitude);
        fprintf(file, s_exitY, m_maneuvers[i].m_exitY, position.m_latitude);
        convertPosition(COORDINATES_WGS84, m_maneuvers[i].m_centreX, m_maneuvers[i].m_centreY, COORDINATES_MERCATOR, &position.m_longitude, &position.m_latitude);
        fprintf(file, s_centreX, m_maneuvers[i].m_centreX, position.m_longitude);
        fprintf(file, s_centreY, m_maneuvers[i].m_centreY, position.m_latitude);
        fprintf(file, s_length, m_maneuvers[i].m_length);
        fprintf(file, s_distance, m_maneuvers[i].m_distanceToNext);
        fprintf(file, s_radius, m_maneuvers[i].m_radius);
        fprintf(file, s_additionalInfo, m_maneuvers[i].m_flags);
        fprintf(file, s_kind, m_maneuvers[i].m_flags & 7);
        i++;
    }
    fprintf(file, s_lineEnd);
}
