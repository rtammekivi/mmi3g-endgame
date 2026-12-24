/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __assert=0x0804cd20 _ZN17CSensorDataWriterC1EPci=0x09375d58 _ZN17CSensorDataWriterD1Ev=0x09377bf8 */
#include "CSensorDataWriter.h"
#include "CSensorPhalanx.h"

extern "C" unsigned strlen(const char *text);

extern const char textBuffer[] __asm__("s_09a1af24");
extern const char textSave[] __asm__("s_09a1b06c");
extern const char textCodingDefect[] __asm__("s_09a1b078");
extern const char textRequest[] __asm__("s_09a1b2f8");
extern const char formatReset[] __asm__("s_09a1b318");
extern const char formatManufacturer[] __asm__("s_09a1b338");
extern const char textInsufficient[] __asm__("s_09a1b350");
extern const char formatVersion[] __asm__("s_09a1b0d4");

enum { DATA_VERSION = 1003 };

enum {
    BLOCK_STATE = 0,
    BLOCK_1 = 1,
    BLOCK_2 = 2,
    BLOCK_VERSION = 3,
    BLOCK_MANUFACTURER = 4,
    BLOCK_5 = 5,
    BLOCK_6 = 6,
    BLOCK_7 = 7,
    BLOCK_GPS_USAGE = 8,
    BLOCK_9 = 9,
    BLOCK_MILEAGE = 10,
    BLOCK_11 = 11,
    BLOCK_SAVED_MILEAGE = 12,
    BLOCK_CONSOLE = 13,
    BLOCK_MODE = 14,
    BLOCK_TEMPERATURE_SENSOR = 15,
    BLOCK_END = 32767
};

void CSensorPhalanx::saveCalibration(int isWritten)
{
    if (sensorMode == MODE_GPS_ONLY || sensorMode == MODE_GPS_ONLY_PLUS)
        m_calibration.setPosition((int)(m_x * 100000.0f), (int)(m_y * 100000.0f), m_heading);
    char *buffer = 0;
    int size = 0;
    calibrationBuffer(buffer, size);
    if (!buffer)
        __assert(textBuffer, sensorPhalanxFile, 2101, 0);
    CSensorDataWriter writer(buffer, size);
    encodeCalibration(writer, m_calibrationState < m_savedState);
    char *data;
    int length;
    int capacity;
    if (writer.finish(data, length, capacity) == 1) {
        dump(textSave, data, length);
        if (isWritten) {
            writeFlash(data, length);
            traceCalibration();
        }
    } else {
        trace(TRACE_ERROR, textCodingDefect);
    }
}

void CSensorPhalanx::checkCalibrationRequest()
{
    if (m_isCalibrationRequested == 1) {
        m_isCalibrationRequested = 0;
        trace(TRACE_INFO, textRequest);
        trace(TRACE_INFO, formatReset, m_requestedCalibration);
        m_isCalibrated = -1;
        m_calibrationState = CALIBRATION_NONE;
        m_wheel.clear();
        m_quality.CSensorGyroQuality::clear();
        m_calibration.clear(m_requestedCalibration);
        m_manufacturerCalibration = m_requestedCalibration;
        trace(TRACE_INFO, formatManufacturer, m_manufacturerCalibration);
        if (m_requestedCalibration) {
            m_savedState = CALIBRATION_NONE;
            m_calibrationState = 3;
            m_isCalibrated = 1;
        } else {
            m_savedState = CALIBRATION_NONE;
            if (sensorMode != MODE_GPS_ONLY && sensorMode != MODE_GPS_ONLY_PLUS) {
                m_calibrationState = CALIBRATION_NONE;
                m_isCalibrated = 0;
                trace(TRACE_IMPORTANT, textInsufficient);
            } else {
                m_isCalibrated = 1;
                m_calibrationState = CALIBRATION_COMPLETE;
            }
        }
        saveCalibration(1);
        traceSetup();
        onCalibrationState(m_calibrationState);
        updateMode();
    }
}

int CSensorPhalanx::loadBlock(CSensorDataReader &reader)
{
    if (reader.identifier() == BLOCK_VERSION) {
        int version = reader.readShort();
        if (version != DATA_VERSION)
            m_hasOtherVersion = 1;
        trace(TRACE_INFO, formatVersion, version, DATA_VERSION);
        return 1;
    }
    if (reader.identifier() == BLOCK_STATE) {
        m_savedState = m_calibrationState = reader.readShort();
        onCalibrationState(m_calibrationState);
        return 1;
    }
    if (reader.identifier() == BLOCK_1) {
        reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_2) {
        reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_MANUFACTURER) {
        m_manufacturerCalibration = reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_5) {
        reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_6) {
        reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_7)
        return 1;
    if (reader.identifier() == BLOCK_GPS_USAGE) {
        m_gpsUsage = reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_9) {
        reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_MILEAGE) {
        m_mileage = reader.readInteger();
        return 1;
    }
    if (reader.identifier() == BLOCK_SAVED_MILEAGE) {
        m_savedMileage = reader.readInteger();
        return 1;
    }
    if (reader.identifier() == BLOCK_11) {
        reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_MODE) {
        switch (reader.readShort()) {
        default:
            sensorMode = MODE_NORMAL;
            break;
        case MODE_IGNORE_WHEEL:
            sensorMode = MODE_IGNORE_WHEEL;
            break;
        case MODE_GPS_ONLY:
            sensorMode = MODE_GPS_ONLY;
            break;
        case MODE_GPS_ONLY_PLUS:
            sensorMode = MODE_GPS_ONLY_PLUS;
            break;
        }
        return 1;
    }
    if (reader.identifier() == BLOCK_TEMPERATURE_SENSOR) {
        m_temperatureSensor = reader.readShort();
        return 1;
    }
    if (reader.identifier() == BLOCK_CONSOLE) {
        m_console.setText(reader.data());
        return 1;
    }
    if (m_quality.CSensorGyroQuality::load(reader) == 1)
        return 1;
    if (m_calibration.CGyroKalman::load(reader) == 1)
        return 1;
    if (m_gps.CSensorGps::load(reader) == 1)
        return 1;
    return reader.identifier() == BLOCK_END;
}
