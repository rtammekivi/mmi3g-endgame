/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __assert=0x0804cd20 */
#include "CSensorPhalanx.h"

extern const char textSwitchSensor[] __asm__("s_09a1acdc");
extern const char textIllegalTemperature[] __asm__("s_09a1ad04");
extern const char textUseGps[] __asm__("s_09a1b0bc");

inline short absolute(short value)
{
    if (value < 0)
        return -value;
    return value;
}

void CGyroKalman::distance(int longitude, int latitude, float *x, float *y) const
{
    distanceTo(longitude * 0.017453292f * 1e-5f, latitude * 0.017453292f * 1e-5f, x, y);
}

float CGyroKalman::heading() const
{
    if (!hasHeading())
        return m_headingDegrees;
    return m_heading * 57.295776f;
}

void CSensorPhalanx::onOdometer(const CSensorOdometerTelegram *telegram)
{
    if (isStandstill())
        return;
    unsigned short age = m_lastTime - telegram->m_time;
    if (age > 50)
        return;
    m_calibration.addOdometer(telegram->m_4, telegram->m_8, telegram->speed(), telegram->isReverse());
}

void CSensorPhalanx::onTemperature(const CSensorTemperatureTelegram *telegram)
{
    if (telegram->m_sensor > m_temperatureSensor && m_temperatureSensor <= 2) {
        if (m_calibration.compensation().isUsed()) {
            trace(TRACE_WARNING, textSwitchSensor, m_temperatureSensor, telegram->m_sensor);
            m_calibration.changeSensor();
        }
        m_temperatureSensor = telegram->m_sensor;
    }
    if (telegram->m_sensor == m_temperatureSensor) {
        if (telegram->m_temperature > -500 && telegram->m_temperature < 2000
            && (m_calibration.isSwitchRequested() == 1
                || absolute(m_calibration.compensation().temperature() - telegram->m_temperature) < 100))
            m_calibration.setTemperature(telegram->m_temperature);
        else
            trace(TRACE_WARNING, textIllegalTemperature, telegram->m_temperature, telegram->m_sensor);
    }
}

void CSensorPhalanx::checkDistance()
{
    if (m_distance > 30000.0f) {
        m_distance = 0.0f;
        onDistance();
    }
}

void CSensorPhalanx::setDirection(float speed, float heading)
{
    m_data.m_52 = speed;
    m_data.m_heading = 90 - (int)(heading + 0.5f);
    if (m_data.m_heading < 0)
        m_data.m_heading += 360;
}

void CSensorPhalanx::onPosition(const CSensorPositionTelegram *telegram)
{
    if (telegram->m_type != 23) {
        m_gps.checkTimeout();
        return;
    }
    m_gps.readPosition(telegram->m_data);
    unsigned short time = m_gps.time();
    unsigned short elapsed = time - m_data.m_time;
    if (elapsed > 300)
        elapsed = 0;
    if ((m_gps.fix() & 3) > 1) {
        if (m_gps.speed() > 250) {
            setDirection(m_gps.speed() * 0.01f, m_gps.heading());
            float distance = m_gps.speed() * 2.7777776e-5f * elapsed;
            m_gpsDistance += distance;
        } else {
            m_data.m_52 = 0.0f;
        }
        setPosition(m_gps.longitude() * 1e-5f, m_gps.latitude() * 1e-5f);
    }
    setPositionTime(time);
}

void CSensorPhalanx::onGyro(const CSensorGyroTelegram *telegram)
{
    if (isExternalGyro) {
        m_elapsedTime += (unsigned short)(telegram->time() - m_lastTime);
        m_lastTime = telegram->time();
        m_calibration.addGyro(telegram);
        update(1, 0);
    }
}

inline int CSensorPhalanx::isGpsFar()
{
    float x;
    float y;
    m_calibration.distance(m_gps.longitude(), m_gps.latitude(), &y, &x);
    float distance = (y * y + x * x) * 0.25f;
    if (distance > 900.0f) {
        trace(TRACE_INFO, textUseGps, distance);
        return 1;
    }
    return 0;
}

int CSensorPhalanx::isGpsUsed()
{
    if ((m_gpsUsage == 1 || m_gpsUsage == 2) && m_elapsedTime > m_gpsUsageTime) {
        if (m_gpsUsage == 2 && m_gps.fix() == 3 && (!m_calibration.hasHeading() || (m_3248 && isGpsFar()))) {
            m_gpsUsageTime = m_elapsedTime + 30000;
            return 0;
        }
        return 1;
    }
    return 0;
}
