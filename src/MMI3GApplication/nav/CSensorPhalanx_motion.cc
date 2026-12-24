/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 absolute=0x08049f68 __sdivsi3_i4=0x08048e3c */
#include "CSensorPhalanx.h"

extern "C" float absolute(float value);

extern const char formatCorrelation[] __asm__("s_09a1add0");
extern const char textVirtualWheel[] __asm__("s_09a1ae0c");

void CSensorPhalanx::checkTurnCorrelation()
{
    float speed = m_motion.speed();
    float noise = m_calibration.angleNoise();
    if (absolute(noise) < 0.1f || absolute(speed) < 0.01f)
        m_turnCorrelation *= 0.9f;
    else
        m_turnCorrelation = (m_turnCorrelation * 9.0f + speed * noise * 0.00485f) * 0.1f;
    if (absolute(m_turnCorrelation) > 20.0f) {
        trace(TRACE_IMPORTANT, formatCorrelation, m_turnCorrelation);
        m_calibration.reset(0);
    }
}

void CSensorPhalanx::updateTurnRatio()
{
    float noise = m_calibration.angleNoise();
    float speed = m_motion.speed();
    if (absolute(noise) < 0.1f || absolute(speed) < 0.01f)
        m_turnRatio *= 0.9f;
    else
        m_turnRatio = (m_turnRatio * 9.0f + noise / (speed * 15.916f)) * 0.1f;
}

void CSensorPhalanx::onSample(const CSensorSampleTelegram &telegram)
{
    if (isExternalGyro)
        return;
    m_elapsedTime += (unsigned short)(telegram.m_angle - m_lastTime);
    m_lastTime = telegram.m_angle;
    int isWheel = 0;
    if (sensorMode) {
        m_updateCount++;
        isWheel = 1;
        m_virtualWheel.m_time = telegram.m_angle;
        if (m_gps.age() <= 19999) {
            unsigned short time = m_gps.clock();
            int speed = m_gps.speed();
            unsigned elapsed = time - m_lastSpeedTime;
            if (elapsed) {
                if (elapsed <= 149) {
                    m_acceleration = (m_gps.speed() - m_lastSpeed) * 100 / (int)elapsed;
                    if (m_acceleration > 1800)
                        m_acceleration = 1800;
                    if (m_acceleration < -3600)
                        m_acceleration = -3600;
                } else {
                    m_acceleration = 0;
                }
                m_lastSpeed = m_gps.speed();
                m_lastSpeedTime = time;
            }
            elapsed = telegram.m_angle - time;
            if (elapsed <= 149) {
                speed += m_acceleration * (int)elapsed / 100;
                if (speed < 0)
                    speed = 0;
            }
            if (speed > 199)
                m_virtualWheel.m_count1 += speed / 36;
        } else if (!m_isVirtualWheelStopped) {
            m_isVirtualWheelStopped = 1;
            trace(TRACE_INFO, textVirtualWheel);
            onVirtualWheelStop();
        }
        if (!m_isVirtualWheelStopped) {
            if (m_gps.age() > 2000) {
                m_gpsAge = m_gps.age() / 10;
                onGpsAge(m_gpsAge);
            } else if (m_gpsAge) {
                m_gpsAge = 0;
                onGpsAge(0);
            }
        }
        m_wheel.update(m_virtualWheel, m_motion);
        m_quality.report(m_motion);
        m_standstill.update(m_motion);
        if (m_gps.age() > 10000)
            m_calibration.requestReset();
        m_calibration.addMotion(m_motion.distance(), m_motion.angle());
        if (m_isVirtualWheelStopped)
            isWheel = 0;
    }
    m_calibration.addSensors(telegram);
    update(1, isWheel);
}

void CSensorPhalanx::onWheel(const CSensorWheelData &data)
{
    m_isWheelSeen = 1;
    m_elapsedTime += (unsigned short)(data.m_time - m_lastTime);
    m_lastTime = data.m_time;
    m_quality.detect((short)data.m_2 >= 0);
    if (sensorMode == MODE_NORMAL) {
        m_updateCount++;
        m_wheel.update(data, m_motion);
        m_quality.report(m_motion);
        m_standstill.update(m_motion);
        m_calibration.addMotion(m_motion.distance(), m_motion.angle());
        update(0, 1);
    }
}
