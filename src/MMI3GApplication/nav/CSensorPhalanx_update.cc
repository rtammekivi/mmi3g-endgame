/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc */
#include "CSensorPhalanx.h"

extern "C" void *memset(void *target, int value, unsigned size);

extern const char formatMileage[] __asm__("s_09a1b094");
extern const char formatSensoric[] __asm__("s_09a1b4b8");
extern const char textNewVersion[] __asm__("s_09a1b4c8");

const char *sensorVersion() __asm__("FUN_0937a3fc");

void CSensorPhalanx::update(int isGyro, int isWheel)
{
    m_headings.setTime(m_lastTime);
    if (isWheel)
        m_gpsDistance += m_motion.distance();
    if (isGyro) {
        checkTurnCorrelation();
        updateTurnRatio();
        m_headings.setRate(m_calibration.heading());
        m_rotation += m_calibration.angleStep() * 57.295776f;
        if (m_calibration.isStanding() != 1 && m_updateAge > 10) {
            onScales(m_calibration.gyroScale(), m_calibration.gyroOffset(), m_calibration.wheelScale());
            saveCalibration(0);
            m_updateAge = 0;
        }
    }
    if (m_mileageInterval && m_elapsedTime >= m_nextMileage) {
        m_nextMileage = m_elapsedTime + m_mileageInterval;
        sensorPhalanx()->trace(TRACE_ALWAYS, formatMileage, m_mileage - m_savedMileage);
    }
}

void CSensorPhalanx::initialize()
{
    m_gps.initialize();
    m_wheel.restart();
    m_quality.restart();
    m_calibration.restart();
    m_source.initialize();
    m_isLoaded = 0;
    m_updateCount = 0;
    m_command[0] = 0;
    trace(TRACE_ALWAYS, formatSensoric, sensorVersion());
    memset(&m_virtualWheel, 0, sizeof m_virtualWheel);
    memset(&m_accelerations, 0, sizeof m_accelerations);
    for (int i = 0; i < ValueCount; i++) {
        m_3372[i] = 0;
        m_3380[i] = 0;
    }
    m_data.clear();
    m_rotation = 0;
    loadStorage();
    if (!m_isLoaded)
        loadCalibration();
    if (m_hasOtherVersion) {
        trace(TRACE_INFO, textNewVersion);
        requestCalibration(0, 1);
        m_hasOtherVersion = 0;
    }
    checkManufacturerCalibration();
    updateSavedState();
    traceSetup();
    m_source.restart();
    updateMode();
    m_correlation.clear();
}

void CSensorPhalanx::process(CSensorPositionTelegram *telegram, int size)
{
    CSensorPositionTelegram buffer;
    const CSensorPositionTelegram *next = m_source.next(telegram, size, &buffer);
    if (!next)
        return;
    switch (sensorMode) {
    case MODE_GPS_ONLY:
        onPosition(next);
        break;
    case MODE_GPS_ONLY_PLUS:
        onExtendedPosition(next);
        break;
    default:
        switch (next->m_type) {
        case 1: {
            const CSensorWheelData *data = reinterpret_cast<const CSensorWheelData *>(next->m_data);
            onWheel(*data);
            if (m_variant) {
                m_virtualSample.m_angle = data->m_time;
                m_virtualSample.m_2 = 0;
                m_virtualSample.m_time++;
                m_virtualSample.m_value += (int)(m_motion.turnRate() * 4.0f);
                onSample(m_virtualSample);
            }
            break;
        }
        case 2:
            if (!m_variant)
                onSample(*reinterpret_cast<const CSensorSampleTelegram *>(next->m_data));
            break;
        case 3:
            onGyro(reinterpret_cast<const CSensorGyroTelegram *>(next->m_data));
            break;
        case 27:
            checkGyro(*reinterpret_cast<const CSensorMotionTelegram *>(next->m_data));
            break;
        case 23:
            onGpsData(next->m_data);
            break;
        case 24:
            onReceiverData(next->m_data);
            break;
        case 22:
            onTemperature(reinterpret_cast<const CSensorTemperatureTelegram *>(next->m_data));
            break;
        case 26:
            onOdometer(reinterpret_cast<const CSensorOdometerTelegram *>(next->m_data));
            break;
        default:
            return;
        }
        report(0);
    }
}
