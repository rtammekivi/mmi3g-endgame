/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CISPosTwidC1Eii=0x08ee22d8 _ZN10CISPosTwidC1ERKS_=0x08ee60da _ZN21CISPosJunctionPointerC1Eii=0x08ee24dc _ZN21CISPosJunctionPointerC1E10CISPosTwid=0x08ee616c _ZN21CISPosJunctionPointerD1Ev=0x08ee2520 __movstrSI12_i4=0x0804d180 __fpscr_values=0x09a61230 _ZN16CISPosPHGeometryC1Ev=0x08eec2e4 */
#include "CISPos.h"

extern const CISPosGeo noPosition __asm__("d_0943586c");
extern const char s_saveCenter[] __asm__("s_09918270");
extern const char s_saveRange[] __asm__("s_0991829c");
extern const char s_saveDirection[] __asm__("s_099182e0");
extern const char s_loadVersion[] __asm__("s_09918304");
extern const char s_wrongVersion[] __asm__("s_09918328");
extern const char s_loadCenter[] __asm__("s_0991834c");
extern const char s_loadRange[] __asm__("s_09918378");
extern const char s_loadDirection[] __asm__("s_099183bc");

int cosine(short angle) __asm__("FUN_08e80c3c");
int getDistance(const CISPosGeo &first, const CISPosGeo &second) __asm__("FUN_0827c6ac");

struct SParkingPoints {
    enum { MaximumAmount = 200 };

    CISPosPoint m_points[MaximumAmount];
    UInt16 m_amount;
    int m_length;
    short m_heading;
};

void addTwid(CISPosPHGeometry *geometry, CISPosTwid *twids, UInt32 maximum, UInt32 *amount, const CISPosTwid &twid) __asm__("FUN_08eec410");
void collectPoints(CISPosPHGeometry *geometry, CISPosTwid *twids, UInt32 maximum, UInt32 *amount, SParkingPoints *points) __asm__("FUN_08eec494");
CISPosTwid &assignTwid(CISPosTwid *twid, const CISPosTwid &other) __asm__("FUN_08ee60f0");

CISPosPHGeometry::CISPosPHGeometry() : m_center(noPosition), m_minimumX(0), m_minimumY(0), m_maximumX(0), m_maximumY(0), m_direction(0)
{
}

int CISPosPHGeometry::getDistance(const CISPosGeo *position) const
{
    if (!position)
        return 0;
    CISPosGeo delta;
    CISPosGeo border;
    delta.m_x = position->m_x - m_center.m_x;
    delta.m_y = position->m_y - m_center.m_y;
    delta.m_heading = position->m_heading;
    int sine = cosine(270 - m_direction);
    int cosinus = cosine(360 - m_direction);
    int x = (delta.m_x * cosinus - delta.m_y * sine) >> 8;
    int y = (delta.m_x * sine + delta.m_y * cosinus) >> 8;
    int isInside = 1;
    border.m_heading = delta.m_heading;
    if (x > m_maximumX) {
        border.m_x = m_maximumX;
        isInside = 0;
    } else if (x < m_minimumX) {
        border.m_x = m_minimumX;
        isInside = 0;
    } else {
        border.m_x = x;
    }
    if (y > m_maximumY) {
        border.m_y = m_maximumY;
    } else if (y < m_minimumY) {
        border.m_y = m_minimumY;
    } else {
        border.m_y = y;
        if (isInside)
            return 0;
    }
    x = border.m_x;
    y = border.m_y;
    border.m_x = (x * cosinus + y * sine) >> 8;
    border.m_y = (-x * sine + y * cosinus) >> 8;
    return ::getDistance(border, delta);
}

void addTwid(CISPosPHGeometry *, CISPosTwid *twids, UInt32 maximum, UInt32 *amount, const CISPosTwid &twid)
{
    for (UInt32 i = 0; i < *amount; i++) {
        if (twids[i] == twid)
            return;
    }
    if (*amount < maximum)
        assignTwid(&twids[(*amount)++], twid);
}

void collectPoints(CISPosPHGeometry *geometry, CISPosTwid *twids, UInt32 maximum, UInt32 *amount, SParkingPoints *points)
{
    UInt32 i = 0;
    while (i < *amount) {
        CISPosTwid twid(twids[i++]);
        CISPosJunctionPointer junction(twid);
        if (!junction.isValid())
            return;
        IPathJunction *paths = junction.get();
        for (int j = 0; j < paths->getAmount(); j++) {
            IPath *path = paths->getPath(j);
            if (j && path->getTwid().getVid() == twid.getVid())
                continue;
            if (!path->getAttributes()->get40())
                continue;
            if (points->m_amount <= 197) {
                CISPosGeo start = fromMap(path->getStart());
                CISPosGeo end = fromMap(path->getEnd());
                points->m_points[points->m_amount].m_x = start.m_x;
                points->m_points[points->m_amount].m_y = start.m_y;
                points->m_amount++;
                points->m_points[points->m_amount].m_x = end.m_x;
                points->m_points[points->m_amount].m_y = end.m_y;
                points->m_amount++;
            }
            if (static_cast<int>(path->getLength() + 0.5f) > points->m_length) {
                points->m_length = static_cast<int>(path->getLength() + 0.5f);
                points->m_heading = static_cast<short>(toHeading(path->getStartAngle()) + 0.5f);
            }
            addTwid(geometry, twids, maximum, amount, path->getTwid());
        }
    }
}

void CISPosPHGeometry::save(CISPosWriter &stream) const
{
    stream.write(100);
    navTrace(&posInfoTrace, s_saveCenter, m_center.m_x, m_center.m_y);
    stream.writePosition(m_center);
    navTrace(&posInfoTrace, s_saveRange, m_minimumX, m_minimumY, m_maximumX, m_maximumY);
    stream.writeLong(m_minimumX);
    stream.writeLong(m_minimumY);
    stream.writeLong(m_maximumX);
    stream.writeLong(m_maximumY);
    navTrace(&posInfoTrace, s_saveDirection, m_direction);
    stream.writeShort(m_direction);
}

void CISPosPHGeometry::load(CISPosReader &stream)
{
    int version;
    stream.read(version);
    navTrace(&posInfoTrace, s_loadVersion, version);
    if (version != 100) {
        navTrace(&posErrorTrace, s_wrongVersion, version);
        return;
    }
    stream.readPosition(&m_center);
    navTrace(&posInfoTrace, s_loadCenter, m_center.m_x, m_center.m_y);
    stream.readLong(m_minimumX);
    stream.readLong(m_minimumY);
    stream.readLong(m_maximumX);
    stream.readLong(m_maximumY);
    navTrace(&posInfoTrace, s_loadRange, m_minimumX, m_minimumY, m_maximumX, m_maximumY);
    stream.readShort(m_direction);
    navTrace(&posInfoTrace, s_loadDirection, m_direction);
}
