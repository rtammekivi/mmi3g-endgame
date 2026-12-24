/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __assert=0x0804cd20 _ZN10CTextInputC1EPKcii=0x08e7d8d0 atoi=0x0804c9d8 */
#include "CSensorPhalanx.h"

extern const char formatTemperature[] __asm__("s_09a1b0fc");
extern const char textInformation[] __asm__("s_09a1b100");
extern const char formatStatus[] __asm__("s_09a1b11c");
extern const char formatGyro[] __asm__("s_09a1b12c");
extern const char formatWheel[] __asm__("s_09a1b144");
extern const char formatRange[] __asm__("s_09a1b158");
extern const char formatCoefficients01[] __asm__("s_09a1b16c");
extern const char formatCoefficients23[] __asm__("s_09a1b180");
extern const char formatMileage[] __asm__("s_09a1b194");
extern const char textNormalGps[] __asm__("s_09a1b1a4");
extern const char textIgnoreGps[] __asm__("s_09a1b1b8");
extern const char textIgnoreGpsUnlessNeeded[] __asm__("s_09a1b1c4");
extern const char textIllegalValue[] __asm__("s_09a1b1e4");
extern const char textConsole[] __asm__("s_09a1b25c");
extern const char textCalibrationReset[] __asm__("s_09a1b388");
extern const char textModeNormal[] __asm__("s_09a1b3b8");
extern const char textModeIgnoreWheel[] __asm__("s_09a1b3c8");
extern const char textModeGpsOnly[] __asm__("s_09a1b3dc");
extern const char textModeGpsOnlyPlus[] __asm__("s_09a1b3ec");
extern const char textSetup[] __asm__("s_09a1b26c");
extern const char textGpsMode[] __asm__("s_09a1b2ac");
extern const char textExternal[] __asm__("s_09a1b2bc");
extern const char textInternal[] __asm__("s_09a1b2c8");
extern const char textUseGyro[] __asm__("s_09a1b2d4");
extern const char textGpsUsage[] __asm__("s_09a1b2e0");

int formatText(char *text, unsigned size, const char *format, ...) __asm__("FUN_080492f0");
extern "C" int atoi(const char *text);

class CTextInput {
public:
    CTextInput(const char *text, int, int);
    void skipSpaces() __asm__("FUN_08e7d984");
    unsigned readInteger() __asm__("FUN_08e78850");

private:
    int m_0[8];
};

const char *CSensorPhalanx::temperatureText(const char *, int)
{
    formatText(m_text, TEXT_SIZE, formatTemperature, m_gps.temperature());
    return m_text;
}

const char *CSensorPhalanx::statusText(const char *text, int key)
{
    int isInformation = text != 0 && key <= '8';
    if (isInformation) {
        formatText(m_text, TEXT_SIZE, textInformation);
    } else if (key == '1') {
        formatText(m_text, TEXT_SIZE, formatStatus, m_calibrationState, CALIBRATION_COMPLETE);
    } else if (key == '2') {
        formatText(m_text, TEXT_SIZE, formatGyro, m_calibration.gyroScale(), m_calibration.gyroOffset(), m_calibration.quality());
    } else if (key == '3') {
        formatText(m_text, TEXT_SIZE, formatWheel, m_calibration.wheelScale(), m_quality.quality());
    } else if (key == '4') {
        int from;
        int current;
        int to;
        m_calibration.compensation().range(from, current, to);
        formatText(m_text, TEXT_SIZE, formatRange, from, current, to);
    } else if (key == '5') {
        float c3;
        float c0;
        float c1;
        float c2;
        m_calibration.compensation().coefficients(c0, c1, c2, c3);
        formatText(m_text, TEXT_SIZE, formatCoefficients01, c0, c1);
    } else if (key == '6') {
        float c3;
        float c0;
        float c1;
        float c2;
        m_calibration.compensation().coefficients(c0, c1, c2, c3);
        formatText(m_text, TEXT_SIZE, formatCoefficients23, c2, c3);
    } else {
        return 0;
    }
    return m_text;
}

const char *CSensorPhalanx::mileageText(const char *text, int)
{
    if (text) {
        int mileage = atoi(text + 2);
        if (mileage)
            m_savedMileage = m_mileage = mileage * 1000;
    }
    formatText(m_text, TEXT_SIZE, formatMileage, m_mileage / 1000.0f);
    return m_text;
}

const char *CSensorPhalanx::gpsUsageText(const char *text, int)
{
    if (text) {
        m_gpsUsage = atoi(text + 3);
        if (m_gpsUsage < 0)
            m_gpsUsage = 0;
        else if (m_gpsUsage > 2)
            m_gpsUsage = 2;
    }
    switch (m_gpsUsage) {
    case 0:
        formatText(m_text, TEXT_SIZE, textNormalGps);
        break;
    case 1:
        formatText(m_text, TEXT_SIZE, textIgnoreGps);
        break;
    case 2:
        formatText(m_text, TEXT_SIZE, textIgnoreGpsUnlessNeeded);
        break;
    default:
        formatText(m_text, TEXT_SIZE, textIllegalValue);
        break;
    }
    return m_text;
}

void CSensorPhalanx::traceConsole()
{
    char *name;
    char *value;
    m_console.first();
    while (m_console.next(name, value))
        sensorPhalanx()->trace(TRACE_ALWAYS, textConsole, name, value);
}

void CSensorPhalanx::traceSetup()
{
    traceConsole();
    trace(TRACE_ALWAYS, textSetup, 100, m_calibrationState, m_temperatureSensor, m_manufacturerCalibration, 0, 0);
    m_wheel.trace();
    m_quality.trace();
    m_calibration.trace();
    trace(TRACE_ALWAYS, textGpsMode, sensorMode);
    if (sensorMode <= MODE_IGNORE_WHEEL)
        trace(TRACE_ALWAYS, textUseGyro, isExternalGyro ? textExternal : textInternal);
    trace(TRACE_ALWAYS, textGpsUsage, m_gpsUsage);
}

const char *CSensorPhalanx::modeText(const char *text, int)
{
    if (text) {
        CTextInput input(text, 0, 0);
        input.skipSpaces();
        unsigned mode = input.readInteger();
        if (mode <= MODE_GPS_ONLY_PLUS && mode != sensorMode) {
            switch ((int)mode) {
            case MODE_IGNORE_WHEEL:
                sensorMode = MODE_IGNORE_WHEEL;
                break;
            case MODE_GPS_ONLY:
                sensorMode = MODE_GPS_ONLY;
                break;
            case MODE_GPS_ONLY_PLUS:
                sensorMode = MODE_GPS_ONLY_PLUS;
                break;
            default:
                sensorMode = MODE_NORMAL;
                break;
            }
            trace(TRACE_INFO, textCalibrationReset);
            requestCalibration(0, 1);
        }
        switch (sensorMode) {
        default:
            formatText(m_text, TEXT_SIZE, textModeNormal);
            break;
        case MODE_IGNORE_WHEEL:
            formatText(m_text, TEXT_SIZE, textModeIgnoreWheel);
            break;
        case MODE_GPS_ONLY:
            formatText(m_text, TEXT_SIZE, textModeGpsOnly);
            break;
        case MODE_GPS_ONLY_PLUS:
            formatText(m_text, TEXT_SIZE, textModeGpsOnlyPlus);
            break;
        }
    }
    return m_text;
}
