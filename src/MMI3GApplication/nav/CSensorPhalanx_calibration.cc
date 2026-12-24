/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __assert=0x0804cd20 _ZN17CSensorDataReaderC1EPKci=0x09375e00 _ZN17CSensorDataReaderD1Ev=0x09377690 */
#include "CSensorPhalanx.h"

extern const char textChange[] __asm__("s_09a1adb0");
extern const char textFfsImpossible[] __asm__("s_09a1ae7c");
extern const char textNoBssImpossible[] __asm__("s_09a1ae94");
extern const char textLoad[] __asm__("s_09a1aeac");
extern const char textUnknownData[] __asm__("s_09a1aeb8");
extern const char textFfsSize[] __asm__("s_09a1aed4");
extern const char textNoBssSize[] __asm__("s_09a1aef4");
extern const char textDecodeDefect[] __asm__("s_09a1af14");
extern const char textBuffer[] __asm__("s_09a1af24");
extern const char textBufferLength[] __asm__("s_09a1af8c");
extern const char textNoBssLength[] __asm__("s_09a1af9c");
extern const char textDecodeError[] __asm__("s_09a1afb4");
extern const char textWheel[] __asm__("s_09a1ae28");
extern const char textGyro[] __asm__("s_09a1ae54");
extern const char textWheelScale[] __asm__("s_09a1ae70");
extern const char textManufacturer[] __asm__("s_09a1b43c");
extern const char textUseChanged[] __asm__("s_09a1b460");
extern const char textUseOld[] __asm__("s_09a1b480");

extern unsigned short sensorState9ec __asm__("d_09a5f9ec");
extern unsigned short sensorState9fc __asm__("d_09a5f9fc");
extern unsigned short sensorState9fe __asm__("d_09a5f9fe");

void CSensorPhalanx::updateMode()
{
    if (sensorPhalanx()->m_variant == 1)
        sensorState9fe = 0;
    const int &mode = sensorMode;
    if (sensorState9ec <= 5 && mode != MODE_NORMAL)
        sensorState9ec = 6;
    if (mode != MODE_NORMAL || sensorPhalanx()->m_variant == 1)
        sensorState9fc = 0;
    setGpsMode(mode != MODE_NORMAL);
    onCalibrationState(m_calibrationState);
}

void CSensorPhalanx::raiseCalibration(int state)
{
    if (m_calibrationState < state) {
        trace(TRACE_INFO, textChange, m_calibrationState, state, CALIBRATION_COMPLETE);
        m_calibrationState = state;
        onCalibrationState(state);
    }
}

void CSensorPhalanx::traceCalibration()
{
    trace(TRACE_INFO, textWheel, m_calibrationState, 0, m_wheel.scale(), m_quality.quality(), m_quality.quality(), 0.0);
    trace(TRACE_INFO, textGyro, m_calibrationState, m_calibration.gyroScale(), m_calibration.gyroOffset(), m_calibration.quality());
    trace(TRACE_INFO, textWheelScale, m_calibration.wheelScale());
}

int CSensorPhalanx::decodeCalibration(int isFfs, const char *data, int length)
{
    CSensorDataReader reader(data, length);
    if (!reader.isValid()) {
        if (isFfs)
            trace(TRACE_WARNING, textFfsImpossible);
        else
            trace(TRACE_WARNING, textNoBssImpossible);
        return 0;
    }
    int isDecoded = 0;
    dump(textLoad, data, reader.size());
    int count = 0;
    beginLoad();
    while (reader.next()) {
        count++;
        isDecoded = 1;
        if (!loadBlock(reader))
            trace(TRACE_WARNING, textUnknownData, reader.identifier(), reader.length());
    }
    if (isFfs)
        trace(TRACE_INFO, textFfsSize, length, count);
    else
        trace(TRACE_INFO, textNoBssSize, length, count);
    if (!reader.isValid()) {
        trace(TRACE_ERROR, textDecodeDefect);
        isDecoded = 0;
    }
    return isDecoded;
}

void CSensorPhalanx::loadCalibration()
{
    char *buffer = 0;
    int length = 0;
    calibrationBuffer(buffer, length);
    if (!buffer)
        __assert(textBuffer, sensorPhalanxFile, 1942, 0);
    if (!length)
        __assert(textBufferLength, sensorPhalanxFile, 1943, 0);
    trace(TRACE_INFO, textNoBssLength, length);
    if (!decodeCalibration(0, buffer, length)) {
        trace(TRACE_WARNING, textDecodeError);
        readFlash(buffer, length);
        if (length)
            decodeCalibration(1, buffer, length);
    }
    if (sensorMode == MODE_GPS_ONLY || sensorMode == MODE_GPS_ONLY_PLUS) {
        float x;
        float y;
        m_calibration.position(x, y);
        setPosition(y, x);
        m_data.m_heading = (int)(m_calibration.heading() + 0.5f);
        m_calibrationState = CALIBRATION_COMPLETE;
        m_isCalibrated = 1;
    }
}

void CSensorPhalanx::resetCalibration()
{
    m_calibrationState = CALIBRATION_NONE;
    m_isCalibrated = -1;
    m_manufacturerCalibration = 0;
    m_savedState = 0;
    m_hasOtherVersion = 0;
    m_quality.initialize();
    m_calibration.clear();
    m_gps.forgetHeight();
}

void CSensorPhalanx::checkManufacturerCalibration()
{
    int data = 0;
    manufacturerCalibration(data);
    trace(TRACE_INFO, textManufacturer, data);
    if (data != 0 && data != m_manufacturerCalibration) {
        m_manufacturerCalibration = data;
        trace(TRACE_INFO, textUseChanged);
        useManufacturerCalibration();
    } else if (m_manufacturerCalibration != 0 && m_calibrationState == CALIBRATION_NONE) {
        trace(TRACE_INFO, textUseOld);
        useManufacturerCalibration();
    }
}
