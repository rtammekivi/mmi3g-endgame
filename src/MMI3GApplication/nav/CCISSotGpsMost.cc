/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12SNavPositionC1Ev=0x08f3e364 _ZN14SotMessageBaseC2Ev=0x08f37284 _ZN20CPositionReliabilityC1EPKi=0x08f3b9be _ZN14CCISSotGpsMostC1Ev=0x08f3ba0c _ZN8SotTimerC1Ev=0x08f3ab7c _ZTV14CCISSotGpsMost=0x099256f8 memset=0x0804b7cc __fpscr_values=0x09a61230 */
#include "SotTrace.h"
#include "CCISSotGpsMost.h"
#include "SotNavigation.h"


int tickCount() __asm__("FUN_08e882c4");
int triggerPort(int id) __asm__("FUN_08ea1dc4");
int sendTrigger(int port, unsigned int status) __asm__("FUN_08ea26c4");

extern const char s_calibrationStatus[] __asm__("s_09925924");
extern const char s_noHistory[] __asm__("s_09925730");
extern const char s_updateTime[] __asm__("s_09925758");

CCISSotGpsMost::CCISSotGpsMost() : m_8(0), m_12(0), m_unread(0), m_limit(0), m_24(0), m_carPositions(0), m_hasRawData(0), m_isLogging(0), m_isStatic(0), m_frequency(100), m_velocity(0), m_speedCategory(0), m_reliability(&m_isLogging)
{
}

void CPositionReliability::setStatus(unsigned int status)
{
    m_status = status;
    if (status <= 1) {
        m_isCalibrated = 0;
        m_isDeadReckoning = 0;
    } else {
        m_isCalibrated = 1;
        m_isDeadReckoning = 1;
    }
    sendTrigger(triggerPort(16), status);
    sotTrace(&sotWarning, s_calibrationStatus, m_isCalibrated, m_isDeadReckoning);
}

void CCISSotGpsMost::update()
{
    SNavPosition position;
    SotPositionQueue *positions = m_navigation->positions();
    if (!positions) {
        sotTrace(&sotError, s_noHistory);
        return;
    }
    int isNew = positions->readLatest(&m_position, &position);
    if (isNew) {
        m_position = position;
        if (m_carTimer.isElapsed(m_frequency)) {
            m_carTimer.restart();
            sendCarPosition(&position);
        }
    }
    if (m_secondTimer.isElapsed(1000)) {
        m_secondTimer.restart();
        sendRealVelocity();
        sendRawData();
        m_reliability.setMatched(position.m_segment != 0);
        if (position.isPredicted()) {
            if (!isNew)
                positions->getCurrent(&position);
            sendSensorData(&position);
            sendPosition(&position);
            sendStreet(&position);
            sendAttributes(&position);
            sendTraffic(&position);
            if (!m_reliability.isCalibrated() && position.m_country > 1)
                m_reliability.setStatus(position.m_country);
            if (m_slowTimer.isElapsed(5000)) {
                m_slowTimer.restart();
                sendSatellites(&position);
                sendDilution(&position);
            }
        }
        checkFrequency();
        if (__builtin_expect(m_statisticsTimer.isElapsed(10000), 0)) {
            float interval = 0.0f;
            if (m_carPositions)
                interval = (tickCount() - m_statisticsTimer.start()) * 10.0f / m_carPositions;
            sotTrace(&sotDebug, s_updateTime, interval);
            m_carPositions = 0;
            m_statisticsTimer.restart();
        }
    }
}
