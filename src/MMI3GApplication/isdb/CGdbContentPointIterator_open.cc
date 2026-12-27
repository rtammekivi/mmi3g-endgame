/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CGdbContentPointIterator.h"
#include "CGdbTileAccessor.h"

void CGdbContentPointIterator::start()
{
    if (m_32 || !m_16)
        m_hasAngle = 0;
}

void CGdbContentPointIterator::setElement(const SGdbTileElement *element)
{
    unsigned type = element->m_type;
    unsigned offset = static_cast<unsigned short>(element->m_8);
    unsigned count = element->m_numberOfPoints;
    int geometry = 0;
    int hasEdges = 0;
    int isFace = 0;
    if (type == GdbWay) {
        geometry = element->getWayAttributes() >> 15 & 3;
        hasEdges = element->getWayAttributes() >> 30 & 1;
    } else if (type == GdbArea) {
        if (element->getAreaAttributes() >> 6 & 1)
            isFace = 1;
    }
    setPoints(type, offset, count, geometry, hasEdges, isFace);
}

inline unsigned char pointBitsOf(const SGdbTileHeader *header)
{
    return header->m_16;
}

void CGdbContentPointIterator::open(const SGdbTileHeader *header)
{
    m_12 = header->m_8[6];
    m_16 = header->m_18[0] != 0;
    m_8 = reinterpret_cast<int>(header) + header->m_size + header->m_dataSize;
    m_32 = 2;
    m_pointAmount = 0;
    m_extraBits = 0;
    m_points = 0;
    m_bits = 0;
    m_extras = 0;
    m_pointSize = 0;
    m_56 = 0;
    m_lowerLeft.clear();
    m_upperRight.clear();
    m_pointBits = pointBitsOf(header);
    if (m_16 && m_pointBits == 32) {
        m_shift = 0;
        m_xOffset = 0;
        m_yOffset = 0;
    } else {
        m_shift = header->m_shift;
        m_xOffset = header->m_left;
        m_yOffset = header->m_bottom;
    }
    m_pointIndex = 0xffff;
    m_angle = -1;
    m_reader = s_noReader;
}

void CGdbContentPointIterator::close()
{
    m_12 = 0;
    m_16 = 0;
    m_pointBits = 0;
    m_shift = 0;
    m_32 = 2;
    m_pointAmount = 0;
    m_extraBits = 0;
    m_extraKind = -1;
    m_pointSize = 0;
    m_56 = 0;
    m_64 = 0;
    m_firstBit = 0;
    m_xBits = 0;
    m_yBits = 0;
    m_xBase = 0;
    m_yBase = 0;
    m_pointIndex = 0xffff;
    m_position = -1;
    m_angle = -1;
    m_secondEdge = 0;
    m_firstEdge = 0;
    m_8 = 0;
    m_xOffset = 0;
    m_yOffset = 0;
    m_36 = 0;
    m_points = 0;
    m_bits = 0;
    m_extras = 0;
    m_triangleState = 0;
    m_readMember = s_noMember;
    m_lowerLeft.clear();
    m_upperRight.clear();
}
