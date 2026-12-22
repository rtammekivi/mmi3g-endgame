/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN14CSegmentReaderC1Ev=0x08ecdb84 __movstrSI12_i4=0x0804d180 */
#include "CGrmUtilities.h"
#include "CNavCoordinate.h"

class CSegmentReader {
public:
    CSegmentReader();

    int read() __asm__("FUN_08ecce40");
    int route() __asm__("FUN_08ecd4b8");
    int segment() __asm__("FUN_08ecd214");

private:
    int m_data[222];
};

struct SSegmentShape {
    CNavCoordinate m_coordinate;
    int m_12[14];
};

int findWay(int route, int start, int destination, int segment) __asm__("FUN_08ecc354");
int readShape(unsigned segment, unsigned direction, void *shape) __asm__("FUN_082731a4");

unsigned short followingNumber(int number)
{
    number++;
    unsigned short following = number;
    if ((short)number < 0)
        following = 0;
    return following;
}

bool hasFlag(const short *flags, int mask)
{
    return (*flags & (short)mask) != 0;
}

bool isWayReachable(int start, int destination)
{
    CSegmentReader reader;
    if (reader.read() != 0)
        return false;
    int route = reader.route();
    if (!route)
        return false;
    int segment = reader.segment();
    if (!segment)
        return false;
    return findWay(route, start, destination, segment) >= 0;
}

bool segmentCoordinate(unsigned segment, CNavCoordinate *coordinate)
{
    int shape[17];
    if (readShape(segment & 0xffff7ffe, segment & 1, shape) == 0) {
        *coordinate = *(CNavCoordinate *)shape;
        return true;
    }
    return false;
}
