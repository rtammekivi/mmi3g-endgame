/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CGdbContentPointIterator.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceNoTile __asm__("d_099f54e0");
extern const CGnTraceContext tracePointBits __asm__("d_099f54ec");
extern const CGnTraceContext traceAreaFormat __asm__("d_099f54f8");
extern const CGnTraceContext traceAreaFlag __asm__("d_099f5504");
extern const CGnTraceContext traceAreaTwoPoints __asm__("d_099f5510");
extern const CGnTraceContext traceAreaPacking __asm__("d_099f551c");
extern const CGnTraceContext traceWayFlag __asm__("d_099f5528");
extern const CGnTraceContext traceWayTwoPoints __asm__("d_099f5534");
extern const CGnTraceContext traceWayPacking __asm__("d_099f5540");
extern const CGnTraceContext tracePointAmount __asm__("d_099f554c");
extern const CGnTraceContext tracePointFormat __asm__("d_099f5558");
extern const CGnTraceContext traceType __asm__("d_099f5564");
extern const char s_false[] __asm__("s_099f5008");
extern const char s_defaultCase[] __asm__("s_099f50cc");
extern const char s_tileDataStart[] __asm__("s_099f5310");
extern const char s_noTile[] __asm__("s_099f5320");
extern const char s_illegalWidth[] __asm__("s_099f5358");
extern const char s_formatIsZero[] __asm__("s_099f5378");
extern const char s_areaHasHeights[] __asm__("s_099f5388");
extern const char s_polygonFlag[] __asm__("s_099f53a4");
extern const char s_flagNotSet[] __asm__("s_099f53b0");
extern const char s_twoPoints[] __asm__("s_099f53d0");
extern const char s_illegalTwoPoints[] __asm__("s_099f53e4");
extern const char s_illegalPacking[] __asm__("s_099f540c");
extern const char s_noPolygonFlag[] __asm__("s_099f5424");
extern const char s_flagSet[] __asm__("s_099f5434");
extern const char s_onePoint[] __asm__("s_099f5450");
extern const char s_illegalAmount[] __asm__("s_099f5464");
extern const char s_pointHasHeight[] __asm__("s_099f548c");

void CGdbContentPointIterator::setPoints(unsigned type, unsigned offset, unsigned count, char heightFormat, int hasHeights,
                                         int isFace)
{
    if (!m_8) {
        GN_LIGHT_ASSERT(m_8, &traceNoTile, GnError, 168, s_tileDataStart, (s_noTile));
        m_readMember = s_noMember;
        m_hasAngle = 0;
        return;
    }
    m_32 = type;
    m_pointAmount = count;
    m_36 = isFace;
    m_points = reinterpret_cast<const unsigned char *>(m_8 + offset);
    m_bits = 0;
    m_lowerLeft.clear();
    m_upperRight.clear();
    if (hasHeights)
        m_extraBits = heightFormat * 8 + 8;
    else if (heightFormat == 3)
        m_extraBits = 4;
    else
        m_extraBits = heightFormat;
    m_56 = (count * m_extraBits + 7) >> 3;
    switch (m_pointBits) {
    case 8:
        m_readMember = s_reader8;
        break;
    case 12:
        m_readMember = s_reader12;
        break;
    case 16:
        m_readMember = s_reader16;
        break;
    case 24:
        m_readMember = s_reader24;
        break;
    case 32:
        m_readMember = s_reader32;
        break;
    default:
        GN_LIGHT_ASSERT(false, &tracePointBits, GnError, 201, s_false, (s_illegalWidth));
        m_readMember = s_noMember;
        break;
    }
    switch (static_cast<int>(type)) {
    case 0:
        if (m_16) {
            GN_LIGHT_ASSERT(heightFormat == 0, &traceAreaFormat, GnError, 212, s_formatIsZero, (s_areaHasHeights));
            if (static_cast<unsigned>(m_12) > 34) {
                m_extraBits = 2;
                m_extraMask = 3;
                m_extraSign = 0;
                m_56 = (count * 2 + 7) >> 3;
            }
            m_pointSize = count * m_pointBits >> 2;
            m_extras = m_points + m_pointSize;
            m_pointSize += m_56;
            m_extraKind = m_36 ? PointExtra_EdgesOfFace : PointExtra_Edges;
            m_64 = 4;
            m_xBits = 0;
            m_yBits = 0;
        } else {
            set(m_points, 0);
            int alignment = reinterpret_cast<int>(m_points) & 3;
            m_bits = m_points - alignment;
            unsigned char flags = readUInt8();
            int polygonFlag = (flags & 128) != 0;
            GN_LIGHT_ASSERT(polygonFlag, &traceAreaFlag, GnError, 239, s_polygonFlag, (s_flagNotSet));
            m_yBits = flags & 31;
            m_xBits = flags & 31;
            m_64 = flags >> 5 & 3;
            int bits = m_xBits * 2 + 2;
            if (m_pointBits == 12)
                CBlockIterator::readPackedPoint(m_xBase, m_yBase);
            else
                READ_POINT(m_xBase, m_yBase);
            unsigned rest = count;
            m_firstBit = (m_data - m_bits) << 3;
            switch (m_64) {
            case 0:
                m_readMember = s_pointReaderWithEdges;
                break;
            case 1: {
                m_readMember = s_firstStepWithEdges;
                int xBits = get_lbits(m_bits, m_firstBit, 5);
                int yBits = get_lbits(m_bits, m_firstBit + 5, 5);
                m_firstBit += 10;
                m_xBase += get_lbits(m_bits, m_firstBit, m_xBits);
                m_firstBit += m_xBits;
                m_yBase += get_lbits(m_bits, m_firstBit, m_xBits);
                m_firstBit += m_xBits;
                m_68 = get_lbits(m_bits, m_firstBit, 2);
                m_firstBit += 2;
                m_xBits = xBits;
                m_yBits = yBits;
                bits = m_xBits + m_yBits + 4;
                rest--;
                break;
            }
            case 2:
                GN_LIGHT_ASSERT(count == 2, &traceAreaTwoPoints, GnError, 287, s_twoPoints, (s_illegalTwoPoints));
                m_readMember = s_twoPointReader;
                m_x = m_xBase + get_lbits(m_bits, m_firstBit, m_xBits);
                m_firstBit += m_xBits;
                m_y = m_yBase + get_lbits(m_bits, m_firstBit, m_xBits);
                m_firstBit += m_xBits;
                m_lowerLeft.m_x = (m_xBase << m_shift) + m_xOffset;
                m_lowerLeft.m_y = (m_yBase << m_shift) + m_yOffset;
                m_upperRight.m_x = (m_x << m_shift) + m_xOffset;
                m_upperRight.m_y = (m_y << m_shift) + m_yOffset;
                m_68 = get_lbits(m_bits, m_firstBit, 6);
                m_firstBit += 6;
                rest = 0;
                break;
            default:
                GN_LIGHT_ASSERT(false, &traceAreaPacking, GnError, 311, s_false, (s_illegalPacking));
                break;
            }
            m_pointSize = (static_cast<int>(m_firstBit + bits * rest + 7) >> 3) - alignment;
            m_56 = 0;
            m_extraBits = 0;
            m_extras = 0;
            m_extraKind = polygonFlag && m_36 ? PointExtra_Face : PointExtra_None;
        }
        break;
    case 1:
        if (m_16) {
            m_pointSize = count * m_pointBits >> 2;
        } else {
            set(m_points, 0);
            int alignment = reinterpret_cast<int>(m_points) & 3;
            m_bits = m_points - alignment;
            unsigned char flags = readUInt8();
            int polygonFlag = (flags & 128) != 0;
            GN_LIGHT_ASSERT(!polygonFlag, &traceWayFlag, GnError, 340, s_noPolygonFlag, (s_flagSet));
            m_yBits = flags & 31;
            m_xBits = flags & 31;
            int bits = m_xBits * 2;
            m_64 = flags >> 5 & 3;
            if (m_pointBits == 12)
                CBlockIterator::readPackedPoint(m_xBase, m_yBase);
            else
                READ_POINT(m_xBase, m_yBase);
            unsigned rest = count;
            m_firstBit = (m_data - m_bits) << 3;
            switch (m_64) {
            case 0:
                m_readMember = s_pointReader;
                break;
            case 1: {
                m_readMember = s_firstStep;
                int xBits = get_lbits(m_bits, m_firstBit, 5);
                int yBits = get_lbits(m_bits, m_firstBit + 5, 5);
                m_firstBit += 10;
                m_xBase += get_lbits(m_bits, m_firstBit, m_xBits);
                m_firstBit += m_xBits;
                m_yBase += get_lbits(m_bits, m_firstBit, m_xBits);
                m_firstBit += m_xBits;
                m_xBits = xBits;
                m_yBits = yBits;
                bits = m_xBits + m_yBits + 2;
                rest--;
                break;
            }
            case 2:
                GN_LIGHT_ASSERT(count == 2, &traceWayTwoPoints, GnError, 385, s_twoPoints, (s_illegalTwoPoints));
                m_readMember = s_twoPointReader;
                m_x = m_xBase + get_lbits(m_bits, m_firstBit, m_xBits);
                m_firstBit += m_xBits;
                m_y = m_yBase + get_lbits(m_bits, m_firstBit, m_xBits);
                m_firstBit += m_xBits;
                m_lowerLeft.m_x = (m_xBase << m_shift) + m_xOffset;
                m_lowerLeft.m_y = (m_yBase << m_shift) + m_yOffset;
                m_upperRight.m_x = (m_x << m_shift) + m_xOffset;
                m_upperRight.m_y = (m_y << m_shift) + m_yOffset;
                m_68 = get_lbits(m_bits, m_firstBit, 2);
                m_firstBit += 2;
                rest = 0;
                break;
            default:
                GN_LIGHT_ASSERT(false, &traceWayPacking, GnError, 409, s_false, (s_illegalPacking));
                break;
            }
            m_pointSize = (static_cast<int>(m_firstBit + bits * rest + 7) >> 3) - alignment;
        }
        m_extras = m_points + m_pointSize;
        m_pointSize += m_56;
        m_extraKind = m_extraBits != 0;
        m_extraSign = 1 << (m_extraBits - 1);
        break;
    case 2:
        GN_LIGHT_ASSERT(count == 1, &tracePointAmount, GnError, 428, s_onePoint, (s_illegalAmount));
        GN_LIGHT_ASSERT(heightFormat == 0, &tracePointFormat, GnError, 429, s_formatIsZero, (s_pointHasHeight));
        m_pointSize = count * m_pointBits >> 2;
        m_56 = 0;
        m_extras = 0;
        m_extraKind = PointExtra_None;
        break;
    default:
        GN_LIGHT_ASSERT(false, &traceType, GnError, 439, s_false, (s_defaultCase));
        m_readMember = s_noMember;
        break;
    }
    m_extraMask = (1 << m_extraBits) - 1;
    m_hasAngle = m_extraBits && m_extras;
    reset();
}
