/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/isdb -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager */
#include "CGdbContentPointIterator.h"

extern "C" void readPackedStepFunction() __asm__("FUN_092519a0");
extern "C" void readPackedStepWithEdgesFunction() __asm__("FUN_09251a74");


void CGdbContentPointIterator::reset()
{
    m_pointIndex = -1;
    set(m_points, m_pointSize);
    m_nextExtra = m_extras;
    m_angle = 0;
    m_extraByte = 0;
    m_extraRest = 0;
    m_position = m_firstBit;
    m_triangleState = 0;
    if (m_reader.m_function == reinterpret_cast<int>(readPackedStepFunction) && m_reader.m_offset == s_stepReader.m_offset)
        m_reader = s_firstStepReader;
    else if (m_reader.m_function == reinterpret_cast<int>(readPackedStepWithEdgesFunction) && m_reader.m_offset == s_stepReaderWithEdges.m_offset)
        m_reader = s_firstStepReaderWithEdges;
}

void CGdbContentPointIterator::skipPoints(int count)
{
    if (m_pointIndex < m_pointAmount) {
        if (m_16) {
            advance(static_cast<unsigned>(count * m_pointBits) >> 2);
            m_pointIndex += count;
            if (m_hasAngle) {
                if (m_36) {
                    for (unsigned i = 0; i < static_cast<unsigned>(count); i++)
                        nextTriangleState(readExtra() & 1);
                } else {
                    skipExtras(count);
                }
            }
        } else if (!m_64 && !m_36) {
            int bits = m_xBits * 2;
            if (!m_32)
                bits += 2;
            m_pointIndex += count;
            m_position += count * bits;
        } else {
            int rest = m_pointAmount - (m_pointIndex + count) - 1;
            if (rest < 0)
                count += rest;
            if (m_36) {
                int x = 0;
                int y = 0;
                for (unsigned i = 0; i < static_cast<unsigned>(count); i++) {
                    READ_POINT(x, y);
                    nextTriangleState(m_firstEdge);
                }
                m_pointIndex += count;
            } else {
                int x = 0;
                int y = 0;
                for (unsigned i = 0; i < static_cast<unsigned>(count); i++)
                    READ_POINT(x, y);
                m_pointIndex += count;
            }
        }
    }
}
