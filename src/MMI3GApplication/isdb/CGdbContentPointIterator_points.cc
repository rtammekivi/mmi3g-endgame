/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
/* asmtree-syms: __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c */
#include "CGdbContentPointIterator.h"
#include "CGnTrace.h"

extern const CGnTraceContext traceNextTriangleState __asm__("d_099f54b0");
extern const CGnTraceContext traceNextPointAbs __asm__("d_099f54bc");
extern const CGnTraceContext traceNextPoint __asm__("d_099f54c8");
extern const char s_false[] __asm__("s_099f5008");
extern const char s_illegalState[] __asm__("s_099f507c");
extern const char s_defaultCase[] __asm__("s_099f50cc");

#define READ_POINT(x, y) \
    do { \
        ReadFunction function; \
        if (m_reader.m_function & 1) \
            function = *reinterpret_cast<ReadFunction *>(*reinterpret_cast<char **>(reinterpret_cast<char *>(this) + m_reader.m_offset) + m_reader.m_function - 1); \
        else \
            function = reinterpret_cast<ReadFunction>(m_reader.m_function); \
        function(reinterpret_cast<char *>(this) + m_reader.m_offset, x, y); \
    } while (0)

void CGdbContentPointIterator::nextTriangleState(int edge)
{
    switch (m_triangleState * 2 | edge) {
    case 0:
    case 2:
    case 4:
    case 8:
        m_triangleState = 7;
        break;
    case 1:
    case 3:
    case 5:
    case 9:
        m_triangleState = 5;
        break;
    case 10:
        m_triangleState = 6;
        break;
    case 11:
        m_triangleState = 11;
        break;
    case 12:
        m_triangleState = 1;
        break;
    case 13:
        m_triangleState = 6;
        break;
    case 14:
        m_triangleState = 10;
        break;
    case 15:
        m_triangleState = 8;
        break;
    case 16:
        m_triangleState = 2;
        break;
    case 17:
        m_triangleState = 8;
        break;
    case 18:
        m_triangleState = 11;
        break;
    case 19:
        m_triangleState = 10;
        break;
    case 20:
        m_triangleState = 4;
        break;
    case 21:
        m_triangleState = 3;
        break;
    case 6:
        m_triangleState = 11;
        break;
    case 7:
        m_triangleState = 9;
        break;
    default:
        GN_LIGHT_ASSERT(false, &traceNextTriangleState, GnError, 699, s_false, (s_illegalState));
        m_triangleState = 11;
        break;
    }
}

int CGdbContentPointIterator::nextPointAbs(int &x, int &y)
{
    if (++m_pointIndex < m_pointAmount) {
        READ_POINT(x, y);
        x = (x << m_shift) + m_xOffset;
        y = (y << m_shift) + m_yOffset;
        switch (m_extraKind) {
        case PointExtra_None:
            break;
        case PointExtra_Angle:
            if (m_hasAngle)
                m_angle = readExtra();
            break;
        case PointExtra_Edges: {
            short edges = readExtra();
            m_firstEdge = edges & 1;
            m_secondEdge = (edges & 2) != 0;
            break;
        }
        case PointExtra_EdgesOfFace: {
            short edges = readExtra();
            m_firstEdge = edges & 1;
            m_secondEdge = (edges & 2) != 0;
            nextTriangleState(m_firstEdge);
            break;
        }
        case PointExtra_Face:
            nextTriangleState(m_firstEdge);
            break;
        default:
            GN_LIGHT_ASSERT(false, &traceNextPointAbs, GnError, 529, s_false, (s_defaultCase));
            break;
        }
        return 1;
    }
    x = 0;
    y = 0;
    return 0;
}

int CGdbContentPointIterator::nextPoint(int &x, int &y)
{
    if (++m_pointIndex < m_pointAmount) {
        READ_POINT(x, y);
        switch (m_extraKind) {
        case PointExtra_None:
            break;
        case PointExtra_Angle:
            if (m_hasAngle)
                m_angle = readExtra();
            break;
        case PointExtra_Edges: {
            short edges = readExtra();
            m_firstEdge = edges & 1;
            m_secondEdge = (edges & 2) != 0;
            break;
        }
        case PointExtra_EdgesOfFace: {
            short edges = readExtra();
            m_firstEdge = edges & 1;
            m_secondEdge = (edges & 2) != 0;
            nextTriangleState(m_firstEdge);
            break;
        }
        case PointExtra_Face:
            nextTriangleState(m_firstEdge);
            break;
        default:
            GN_LIGHT_ASSERT(false, &traceNextPoint, GnError, 589, s_false, (s_defaultCase));
            break;
        }
        return 1;
    }
    x = 0;
    y = 0;
    return 0;
}

void CGdbContentPointIterator::skipExtras(int count)
{
    if (m_extraRest > m_extraBits * count) {
        m_extraRest -= m_extraBits * count;
        m_extraByte >>= m_extraBits * count;
    } else {
        if (m_extraRest > 0) {
            count -= m_extraRest / m_extraBits;
            m_extraRest = 0;
        }
        unsigned bytes = static_cast<unsigned>(count * m_extraBits) >> 3;
        m_nextExtra += bytes;
        count -= bytes * 8 / m_extraBits;
        m_extraByte = *m_nextExtra++;
        m_extraRest = 8;
        m_extraRest -= m_extraBits * count;
        m_extraByte >>= m_extraBits * count;
    }
}

void CGdbContentPointIterator::readPackedPoint(int &x, int &y)
{
    int position = m_position;
    x = m_xBase + get_lbits(m_bits, position, m_xBits);
    position += m_xBits;
    y = m_yBase + get_lbits(m_bits, position, m_xBits);
    position += m_xBits;
    m_position = position;
}

void CGdbContentPointIterator::readPackedPointWithEdges(int &x, int &y)
{
    int position = m_position;
    x = m_xBase + get_lbits(m_bits, position, m_xBits);
    position += m_xBits;
    y = m_yBase + get_lbits(m_bits, position, m_xBits);
    position += m_xBits;
    m_secondEdge = isSet(m_bits, position);
    m_firstEdge = isSet(m_bits, position + 1);
    m_position = position + 2;
}

void CGdbContentPointIterator::readPackedStep(int &x, int &y)
{
    int position = m_position;
    int isNegative = isSet(m_bits, position);
    position++;
    int step = get_lbits(m_bits, position, m_xBits);
    position += m_xBits;
    if (isNegative)
        m_x -= step;
    else
        m_x += step;
    isNegative = isSet(m_bits, position);
    position++;
    step = get_lbits(m_bits, position, m_yBits);
    position += m_yBits;
    if (isNegative)
        m_y -= step;
    else
        m_y += step;
    m_position = position;
    x = m_x;
    y = m_y;
}

void CGdbContentPointIterator::readPackedStepWithEdges(int &x, int &y)
{
    int position = m_position;
    int isNegative = isSet(m_bits, position);
    position++;
    int step = get_lbits(m_bits, position, m_xBits);
    position += m_xBits;
    if (isNegative)
        m_x -= step;
    else
        m_x += step;
    int isDown = isSet(m_bits, position);
    position++;
    int rise = get_lbits(m_bits, position, m_yBits);
    position += m_yBits;
    if (isDown)
        m_y -= rise;
    else
        m_y += rise;
    m_secondEdge = isSet(m_bits, position);
    m_firstEdge = isSet(m_bits, position + 1);
    m_position = position + 2;
    x = m_x;
    y = m_y;
}

void CGdbContentPointIterator::calculateBounds()
{
    int count = m_pointAmount;
    if (count > 0) {
        if (m_pointIndex >= 0)
            reset();
        int x;
        int y;
        READ_POINT(x, y);
        count--;
        int left = x;
        int bottom = y;
        int right = x;
        int top = y;
        while (count > 0) {
            READ_POINT(x, y);
            count--;
            if (left > x)
                left = x;
            if (bottom > y)
                bottom = y;
            if (right < x)
                right = x;
            if (top < y)
                top = y;
        }
        m_left = (left << m_shift) + m_xOffset;
        m_bottom = (bottom << m_shift) + m_yOffset;
        m_right = (right << m_shift) + m_xOffset;
        m_top = (top << m_shift) + m_yOffset;
        m_pointIndex = m_pointAmount;
    }
}
