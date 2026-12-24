/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 fabsf=0x08049f68 sqrtf=0x08049788 */
#include "CSensorPhalanx.h"

float absolute(float value) __asm__("fabsf");
float squareRoot(float value) __asm__("sqrtf");

extern float reportDistance __asm__("d_09a5f9e8");

inline short absolute(short value)
{
    if (value < 0)
        return -value;
    return value;
}

void CSensorPhalanx::report(int isForced)
{
    m_data.m_clock++;
    if (absolute(m_gpsDistance) > reportDistance || !(absolute(m_rotation) < 10.0f) || m_quality.hasTurned()
        || reportAge() > 200 || isForced) {
        m_data.m_direction = (int)m_gpsDistance;
        m_gpsDistance -= m_data.m_direction;
        m_updateAge += absolute(m_data.m_direction);
        m_mileage += absolute(m_data.m_direction);
        m_data.m_way = m_mileage;
        m_data.m_time = m_lastTime;
        m_data.m_20 = -m_rotation;
        m_data.m_heading = 90 - m_headings.degrees();
        if (m_data.m_heading < 0)
            m_data.m_heading += 360;
        m_data.m_24 = m_calibration.headingVariance() > 39.47842f ? 360.0f : squareRoot(m_calibration.headingVariance()) * 57.295776f;
        m_data.m_28 = squareRoot(m_calibration.variance(5));
        m_data.m_32 = squareRoot(m_calibration.variance(4));
        m_data.m_72 = m_calibration.compensatedOffset();
        m_data.m_76 = m_calibration.degreesPerSecond();
        m_data.m_52 = m_motion.speed();
        m_data.m_48 = m_motion.acceleration();
        m_data.m_40 = m_turnRatio;
        m_data.m_44 = m_turnCorrelation;
        m_data.m_speed = slope();
        m_data.m_number++;
        m_calibration.position(m_data.m_x, m_data.m_y);
        m_gps.checkTimeout();
        onData(m_data);
        m_rotation = 0;
        checkCalibrationRequest();
        if (m_gps.fix() > 1)
            m_distance = 0;
        else
            m_distance += absolute(m_data.m_direction);
    }
}
