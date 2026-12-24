/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc */
#include "CSensorPhalanx.h"

extern unsigned short standstillState __asm__("d_09a5f9ec");
extern unsigned short isReverseMoving __asm__("d_09a5f9f6");

void CSensorStandstill::update(const CSensorWheelMotion &motion)
{
    if (motion.m_isValid && motion.m_distance == 0 && motion.m_angle == 0
        && (!sensorPhalanx()->m_quality.isInverted() || !isReverseMoving))
        m_state = standstillState;
    else
        m_state = 0;
}

void CSensorWheelMotion::initialize()
{
    m_isValid = 0;
    m_distance = 0;
    m_angle = 0;
    m_ignoredCount = 0;
    m_speed = 0;
    m_lastSpeed = 0;
    m_acceleration = 0;
    m_28 = 0;
    m_32 = 0;
    m_36 = 0;
    m_turnRate = 0;
    memset(m_distances, 0, sizeof(m_distances));
    memset(m_differences, 0, sizeof(m_differences));
    memset(m_times, 0, sizeof(m_times));
    m_sampleCount = 0;
    m_nextSample = 0;
    m_lastWheelSpeed = 0;
}

void CSensorWheelMotion::evaluate(float time)
{
    float distance = 0;
    int difference = 0;
    float duration = 0;
    for (int i = 0; i < m_sampleCount; i++) {
        distance += m_distances[i];
        difference += m_differences[i];
        duration += m_times[i];
    }
    float scale = sensorPhalanx()->m_calibration.wheelScale();
    float path = scale * distance;
    float speed = duration != 0 ? 360.0f * path / duration : 0;
    m_speed = (m_speed * 3 + speed) * 0.25f;
    float change = m_speed - m_lastSpeed;
    if (time != 0) {
        float acceleration = change / time * 100 / 3.6f;
        m_acceleration = (m_acceleration * 3 + acceleration) * 0.25f;
        m_turnRate = scale * difference * 360 / (duration * 11.309724f * 0.01f);
    }
    m_lastSpeed = m_speed;
}
