/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN19CGPathStepperSpline12moveSidewaysEii=0x08d009b4 */
#include "CGPathStepperSpline.h"

static inline int isBoth(int a, int b)
{
    return a & b;
}

void CGPathStepperSpline::moveSideways(int distance, int isAngleKept)
{
    if (distance > 0) {
        if (m_position.m_index < 0) {
            m_position.m_offset += CGFixedValue(distance);
            if (m_position.m_offset > CGFixedValue(0)) {
                distance = m_position.m_offset.rounded();
                m_position.m_offset = CGFixedValue(0);
                m_position.m_index = 0;
            } else {
                distance = 0;
            }
        }
        if (distance > 0) {
            while ((m_position.m_index <= m_pointCount) & (distance != 0)) {
                const CGSplineSection &section = m_sections[m_position.m_index];
                int length = section.m_length * (SectionResolution - m_position.m_offset.rounded())
                             / SectionResolution;
                if (length <= distance) {
                    m_position.m_index++;
                    distance -= length;
                } else {
                    m_position.m_offset += CGFixedValue(distance) * m_sections[m_position.m_index].m_factor;
                    if (m_position.m_offset > CGFixedValue(SectionResolution)) {
                        m_position.m_offset = CGFixedValue(0);
                        m_position.m_index++;
                    }
                    distance = 0;
                }
            }
            if (distance > 0)
                m_position.m_offset = CGFixedValue(distance);
        }
    } else {
        if (m_position.m_index > m_pointCount) {
            m_position.m_offset += CGFixedValue(CGFixedValue(distance).rounded());
            if (m_position.m_offset < CGFixedValue(0)) {
                distance = m_position.m_offset.rounded();
                m_position.m_offset = CGFixedValue(SectionResolution);
                m_position.m_index = m_pointCount;
            } else {
                distance = 0;
            }
        }
        if (distance < 0) {
            while (isBoth(m_position.m_index >= 0, distance != 0)) {
                if (m_position.m_offset.raw() == 0 && ((m_position.m_index == 0) & (distance < 0))) {
                    m_position.m_index = -1;
                    int slopeX = __builtin_abs(m_startSlopeX.raw());
                    int slopeY = __builtin_abs(m_startSlopeY.raw());
                    CGFixedValue slope = slopeX > slopeY ? CGFixedValue::raw(slopeX) : CGFixedValue::raw(slopeY);
                    if (slope.raw() != 0)
                        m_position.m_offset = CGFixedValue(distance) / slope;
                    break;
                }
                const CGSplineSection &section = m_sections[m_position.m_index];
                int length = section.m_length * m_position.m_offset.rounded() / SectionResolution;
                if (length <= -distance) {
                    distance += m_sections[m_position.m_index].m_length;
                    m_position.m_index--;
                } else {
                    m_position.m_offset += CGFixedValue(distance) * m_sections[m_position.m_index].m_factor;
                    if (m_position.m_offset < CGFixedValue(0)) {
                        m_position.m_offset = CGFixedValue(0);
                        m_position.m_index--;
                    }
                    distance = 0;
                }
            }
            if (distance < 0)
                m_position.m_offset = CGFixedValue(distance);
        }
    }
    update();
    if (m_position.m_index < 0)
        m_position.m_angle = m_startAngle;
    else if (m_position.m_index > m_pointCount)
        m_position.m_angle = m_endAngle;
    else
        m_position.m_angle = m_sections[m_position.m_index].m_angle;
    while (m_position.m_angle >= 360)
        m_position.m_angle -= 360;
}
