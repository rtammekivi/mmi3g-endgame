/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZNK17CISGyroBiasKalman4saveER17CSensorDataWriter=0x0937a998 */
#include "CSensorPhalanx.h"
#include "CSensorDataWriter.h"

enum { TICKS_PER_MINUTE = 6000, END_OF_DATA = 32767 };

extern const char textForceGps[] __asm__("s_09a1b960");

void CGyroKalman::store(CSensorDataWriter &writer, int isSaved) const
{
    float variances[6];
    short standstill;
    short count;
    short end;
    float latitude;
    float longitude;
    float heading;
    int minutes;
    if (!hasHeading())
        return;
    if (isSaved) {
        writer.write(1000, 4, &m_savedGyroScale);
        writer.write(1001, 4, &m_savedGyroOffset);
        writer.write(1002, 4, &m_savedWheelScale);
    } else {
        writer.write(1000, 4, &m_gyroScale);
        writer.write(1001, 4, &m_gyroOffset);
        writer.write(1002, 4, &m_wheelScale);
    }
    heading = m_heading;
    latitude = m_latitude.value();
    longitude = m_longitude.value();
    if (sensorPhalanx()->speed() > 20.0f && m_1092 <= 10.0f && sensorPhalanx()->m_gps.hasFix()
        && sensorPhalanx()->m_gps.metresPerSecond() > 20) {
        sensorPhalanx()->trace(TRACE_WARNING, textForceGps);
        heading = 0;
        latitude = 0;
        longitude = 0;
    }
    writer.write(1031, 4, &latitude);
    writer.write(1032, 4, &longitude);
    writer.write(1030, 4, &heading);
    for (int i = 0; i < 6; i++)
        variances[i] = m_covariance[i][i];
    writer.write(1010, sizeof(variances), variances);
    minutes = sensorPhalanx()->clock() / TICKS_PER_MINUTE;
    writer.write(1012, 4, &minutes);
    standstill = isStandstill();
    writer.write(1013, 2, &standstill);
    count = m_initial.count();
    writer.write(1003, 2, &count);
    float value = m_initial.gyroScale();
    writer.write(1004, 4, &value);
    value = m_initial.gyroOffset();
    writer.write(1005, 4, &value);
    value = m_initial.wheelScale();
    writer.write(1006, 4, &value);
    m_bias.save(writer);
    end = 0;
    writer.write(END_OF_DATA, 2, &end);
}
