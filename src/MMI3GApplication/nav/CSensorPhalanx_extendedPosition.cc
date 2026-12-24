/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 fabsf=0x08049f68 _FSin=0x0804a10c __sdivsi3_i4=0x08048e3c */
#include "CSensorPhalanx.h"

float absolute(float value) __asm__("fabsf");
extern "C" float _FSin(float angle, unsigned quadrant);

extern const char textVirtualWheel[] __asm__("s_09a1ae0c");

inline float sine(float angle)
{
    return _FSin(angle, 0);
}

inline float cosine(float angle)
{
    return _FSin(angle, 1);
}

void CSensorPhalanx::onExtendedPosition(const CSensorPositionTelegram *telegram)
{
    if (telegram->m_type != 23) {
        m_gps.checkTimeout();
        if (telegram->m_type == 2) {
            const CSensorSampleTelegram *sample = reinterpret_cast<const CSensorSampleTelegram *>(telegram->m_data);
            unsigned short time = sample->m_angle;
            unsigned short age = time - m_lastSpeedTime;
            unsigned short pause = time - m_data.m_time;
            unsigned short elapsed = time - m_lastTime;
            m_lastTime = sample->m_angle;
            if (age < 500) {
                m_gpsHeading += m_gpsTurnRate * elapsed * 0.01f;
                int speed = m_gps.speed();
                if (age) {
                    if (age <= 149) {
                        m_acceleration = (speed - m_lastSpeed) * 100 / age;
                        if (m_acceleration > 1800)
                            m_acceleration = 1800;
                        if (m_acceleration < -3600)
                            m_acceleration = -3600;
                    } else {
                        m_acceleration = 0;
                    }
                    m_lastSpeed = m_gps.speed();
                }
                if (age <= 149) {
                    speed += m_acceleration * age / 100;
                    if (speed < 0)
                        speed = 0;
                }
                float distance = speed * 2.7777776e-5f * elapsed;
            m_gpsDistance += distance;
                if (m_isVirtualWheelStopped)
                    restart();
            } else if (!m_isVirtualWheelStopped) {
                m_isVirtualWheelStopped = 1;
                trace(TRACE_INFO, textVirtualWheel);
                onVirtualWheelStop();
            }
            int isFar = m_gpsDistance > 4.0f;
        int isLate = pause > 100;
        if (isFar | isLate) {
                if (!m_isVirtualWheelStopped) {
                    if (m_gps.age() > 2000) {
                        m_gpsAge = m_gps.age() / 10;
                        onGpsAge(m_gpsAge);
                    } else if (m_gpsAge) {
                        m_gpsAge = 0;
                        onGpsAge(0);
                    }
                }
                float scale = cosine(m_gpsY * 0.017453292f);
                if (scale != 0) {
                    float distance = (short)(int)m_gpsDistance;
                    float north = cosine(m_gpsHeading * 0.017453292f) * distance;
                    float east = distance * sine(m_gpsHeading * 0.017453292f);
                    m_gpsY += north * 1.5704889e-7f * 57.295776f;
                    m_gpsX += east * 1.5704889e-7f * 57.295776f / scale;
                }
                setDirection(m_gps.speed() * 0.01f, m_gpsHeading);
                setPosition(m_gpsX, m_gpsY);
                setPositionTime(sample->m_angle);
            }
        }
    } else {
        m_gps.readPosition(telegram->m_data);
        if ((m_gps.fix() & 3) > 1) {
            if (m_gps.speed() > 500) {
                float turn = m_gps.heading() - m_gpsHeading;
                if (turn > 180.0f)
                    turn -= 360.0f;
                else if (turn < -180.0f)
                    turn += 360.0f;
                if (absolute(turn) < 60.0f)
                    m_gpsTurnRate = (m_gpsTurnRate + turn) * 0.5f;
                m_gpsHeading = m_gps.heading();
            } else {
                m_gpsTurnRate = 0;
            }
            m_gpsX = m_gps.longitude() * 1e-5f;
            m_gpsY = m_gps.latitude() * 1e-5f;
            m_lastSpeedTime = m_lastTime;
        }
    }
}
