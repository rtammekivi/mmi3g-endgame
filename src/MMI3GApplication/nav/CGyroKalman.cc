/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memset=0x0804b7cc memcpy=0x08049910 absolute=0x08049f68 abs=0x0804cdac _FSin=0x0804a10c squareRoot=0x08049788 __sdivsi3_i4=0x08048e3c */
#include "CSensorPhalanx.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size);
extern "C" float absolute(float value);
extern "C" float squareRoot(float value);
extern "C" float _FSin(float value, unsigned quadrant);
extern "C" int magnitude(int value) __asm__("abs");

extern float configuredGyroRange __asm__("d_09a5fa10");

inline float defaultGyroScale(CSensorPhalanx *)
{
    if (configuredGyroRange > 0)
        return 25.0f / configuredGyroRange * 0.16f * 0.017453292f;
    return 0.0027f;
}

extern float configuredGyroOffset __asm__("d_09a5fa08");
extern const unsigned short isNoiseRaised __asm__("d_09a5fa0c");
extern unsigned short isDriftSmall __asm__("d_09a5fa14");
extern unsigned short isRestartMarked __asm__("d_09a5fa16");
extern unsigned short sampleCapacity __asm__("d_09a5fa00");
extern unsigned short sampleReserve __asm__("d_09a5fa02");
extern unsigned short sampleSpread __asm__("d_09a5f9fa");
extern unsigned short sampleTolerance __asm__("d_09a5f9f8");
extern unsigned short sensorState9fc __asm__("d_09a5f9fc");
extern unsigned short sensorState9fe __asm__("d_09a5f9fe");
extern const char textWheelScale[] __asm__("s_09a1ba08");
extern const char textLoadData[] __asm__("s_09a1bacc");
extern const char textInit[] __asm__("s_09a1bad8");
extern const char formatInit[] __asm__("s_09a1bae0");
extern const char textMismatchIgnored[] __asm__("s_09a1bc00");
extern const char formatMismatch[] __asm__("s_09a1bc34");
extern const char formatRange[] __asm__("s_09a1bcf4");
extern const char formatDeviation[] __asm__("s_09a1bd10");

inline float cosine(float angle)
{
    return _FSin(angle, 1);
}

inline float sine(float angle)
{
    return _FSin(angle, 0);
}

void CGyroKalman::distanceTo(float longitude, float latitude, float *x, float *y) const
{
    float north = latitude - m_latitude.value();
    float east = longitude - m_longitude.value();
    if (x)
        *x = east * m_latitudeCosine * m_cosine * 12734888.0f - north * m_sine * 12734888.0f;
    if (y)
        *y = east * m_latitudeCosine * m_sine * 12734888.0f + north * m_cosine * 12734888.0f;
}

void CGyroKalman::resetScales(float wheelScale)
{
    if (m_state > 1)
        m_state = 1;
    m_isLoaded = 0;
    m_isBiasUsed = 0;
    m_668 = 0;
    m_gyroScale = defaultGyroScale(0);
    m_gyroOffset = 0;
    m_wheelScale = 0.005f;
    if (configuredGyroOffset != 0) {
        m_isOffsetForced ^= 1;
        if (m_isOffsetForced)
            m_gyroOffset = configuredGyroOffset;
    }
    const CSensorInitialValues &initial = m_initial;
    if (initial.m_count > 1) {
        m_gyroScale = initial.m_gyroScale;
        m_gyroOffset = initial.m_gyroOffset;
        m_wheelScale = initial.m_wheelScale;
    }
    if (m_bias.isValid()) {
        m_gyroOffset = m_bias.bias();
        m_isBiasUsed = 1;
    }
    if (wheelScale != 0)
        m_wheelScale = wheelScale;
}

void CGyroKalman::initializeNoise()
{
    if (!sensorPhalanx())
        return;
    if (isDriftSmall) {
        m_noise[0] = 1e-8f;
        m_noise[1] = 2.5e-5f;
        m_noise[2] = 1e-4f;
        m_noise[3] = 0.00017453292f;
    } else {
        m_noise[0] = 5e-7f;
        m_noise[1] = 2.5e-5f;
        m_noise[2] = 1e-4f;
        m_noise[3] = 0.00017453292f;
    }
    m_noise[4] = 1.0f;
    m_noise[5] = 1.0f;
    m_1180 = 1e-6f;
    if (sensorPhalanx()->variant() == 1) {
        m_noise[0] = m_1180;
        m_noise[1] = m_1180;
    }
    if (sensorMode != MODE_NORMAL)
        m_1180 = m_noise[2];
    for (int i = 0; i < Size; i++)
        m_noise[i] *= m_noise[i];
    m_1180 *= m_1180;
}

void CGyroKalman::clearSamples()
{
    if (m_sampleCount) {
        int last = m_nextSample - 1;
        if (last < 0)
            last = sampleCapacity - 1;
        m_lastValue = m_samples[last].m_value;
        m_lastAngle = m_samples[last].m_angle;
        m_lastTime = m_samples[last].m_time;
        m_angle = m_lastAngle;
    }
    memset(m_samples, 0, sizeof m_samples);
    m_sampleCount = 0;
    m_nextSample = 0;
    m_firstSample = 0;
}

void CGyroKalman::useInitialWheelScale()
{
    const CSensorInitialValues &initial = m_initial;
    if (initial.m_count > 2) {
        if (absolute(m_wheelScale - initial.m_wheelScale) > initial.m_wheelTolerance) {
            sensorPhalanx()->trace(TRACE_WARNING, textWheelScale, initial.wheelScale(), m_wheelScale);
            m_wheelScale = initial.m_wheelScale;
        }
    }
}

void CGyroKalman::initializeCovariance(int isInitial)
{
    if (isInitial) {
        m_covariance[0][0] = 0.0003f;
        m_covariance[1][1] = 0.05f;
        m_covariance[2][2] = 10.0f;
        m_covariance[3][3] = 1.0471976f;
        m_covariance[4][4] = 50.0f;
        m_covariance[5][5] = 50.0f;
        if (sensorPhalanx() && sensorPhalanx()->isGpsUsed())
            m_covariance[2][2] = 1e-4f;
    } else {
        m_covariance[0][0] = 1e-4f;
        m_covariance[1][1] = 1e-3f;
        m_covariance[2][2] = 1e-4f;
        m_covariance[3][3] = 0.5235988f;
        m_covariance[4][4] = 25.0f;
        m_covariance[5][5] = 25.0f;
    }
    for (int i = 0; i < Size; i++) {
        for (int j = 0; j < Size; j++)
            if (i != j)
                m_covariance[i][j] = 0;
        m_covariance[i][i] *= m_covariance[i][i];
    }
}

inline void CGyroKalman::setVariances(float x, float y, float heading)
{
    m_1052 = 0.00030461742f;
    m_1056 = x * x;
    m_1060 = y * y;
    m_1064 = heading * heading;
}

void CGyroKalman::initializeVariances()
{
    initializeCovariance(1);
    initializeNoise();
    setVariances(m_1044, m_1040, m_1048);
    for (int i = 0; i < Size; i++)
        m_1104[i] = 0;
    m_1128 = 0;
}

void CGyroKalman::reset(int isInitial)
{
    m_1040 = 50.0f;
    m_1044 = 50.0f;
    m_1048 = 150.0f;
    if (sensorMode != MODE_NORMAL || isNoiseRaised) {
        m_1040 = 5.0f;
        m_1044 = 5.0f;
        m_1048 = 50.0f;
    }
    setScales(isInitial);
    initializeVariances();
    m_angleNoise = 0;
    m_wheelGap = 0;
    m_1144 = 0;
    m_1160 = 0;
    m_1092 = 1.0f;
    if (!isInitial)
        m_state = 0;
    else if (m_state <= 0)
        m_state = 1;
}

void CGyroKalman::restart()
{
    m_initial.reset();
    m_isSwitchRequested = 1;
    m_bias.initializeCovariance();
    initializeNoise();
    m_sampleCount = 0;
    clearSamples();
    reset(0);
    if (sensorMode != MODE_NORMAL || sensorPhalanx()->variant() == 1)
        sensorState9fc = 0;
    if (sensorPhalanx()->variant() == 1)
        sensorState9fe = 0;
    if (isRestartMarked && !(m_flags >> 4 & 1))
        m_flags |= FLAG_RESTARTED;
}

void CGyroKalman::clear()
{
    resetScales(0);
    initializeVariances();
    m_bias.CISGyroBiasKalman::clear();
}

void CGyroKalman::setPosition(int longitude, int latitude, int heading)
{
    m_latitude = latitude * 0.017453292f * 1e-5f;
    m_longitude = longitude * 0.017453292f * 1e-5f;
    m_latitudeCosine = cosine(m_latitude.value());
    if (m_latitudeCosine != 0)
        m_inverseCosine = 1 / m_latitudeCosine;
    m_heading = heading * 0.017453292f;
    checkHeading(textInit);
    m_sine = sine(m_heading);
    m_cosine = cosine(m_heading);
    m_doubleSine = 2 * m_sine;
    m_doubleCosine = 2 * m_cosine;
    m_908 = 0;
    m_912 = 0;
    clearSamples();
    m_travelled = 0;
    m_708 = 0;
    for (int i = 0; i < Size; i++)
        m_1104[i] = 0;
    m_1128 = 0;
    m_688 = 0;
    m_state = 2;
    sensorPhalanx()->trace(TRACE_INFO, formatInit, latitude, longitude, heading);
    sensorPhalanx()->restart();
}

void CGyroKalman::updateInitialValues()
{
    CSensorInitialValues &initial = m_initial;
    int distance = (initial.count() + 1) * 1000;
    if (m_travelled - m_lastTravelled > distance) {
        initial.add(m_gyroOffset, m_gyroScale, m_wheelScale);
        m_lastTravelled = m_travelled;
    }
}

int CGyroKalman::quality() const
{
    int quality = 0;
    if (hasHeading()) {
        float distance = absolute(m_700 + m_travelled);
        if (distance > 500.0f)
            quality = 100;
        else if (distance > 100.0f)
            quality = 50;
        else
            quality = 25;
    }
    return quality;
}

void CGyroKalman::ignoreReflection()
{
    if (sensorPhalanx()->m_gps.residual() > 49) {
        sensorPhalanx()->trace(TRACE_WARNING, textMismatchIgnored);
    } else if (m_gpsDistance > 625.0f && m_1168 < 75.0f) {
        m_1168 += 300.0f;
        m_1172 = 1;
        sensorPhalanx()->trace(TRACE_WARNING, formatMismatch, squareRoot(m_gpsDistance));
    }
}

float CGyroKalman::takeAngleRate()
{
    float sum = 0;
    int time = 0;
    while (m_sampleCount > sampleReserve) {
        float difference = m_samples[m_firstSample].m_value - m_lastValue;
        if (difference < -32000.0f)
            difference += 65536.0f;
        else if (difference > 32000.0f)
            difference -= 65536.0f;
        sum += difference;
        time = (unsigned short)(m_samples[m_firstSample].m_time - m_lastTime + time);
        m_angle = m_samples[m_firstSample].m_angle;
        m_lastValue = m_samples[m_firstSample].m_value;
        m_lastAngle = m_angle;
        m_lastTime = m_samples[m_firstSample].m_time;
        m_sampleCount--;
        m_firstSample = (m_firstSample + 1) % sampleCapacity;
    }
    float rate = sum / time * m_gyroScale * 0.2f;
    m_reportedAngle = m_angle;
    return rate;
}

void CGyroKalman::updateAngleNoise()
{
    float speed = m_speed * 57.295776f;
    unsigned short time = m_angle - m_lastAngle;
    if (time != 0) {
        float noise = 100.0f * speed / time;
        m_angleNoise = (m_angleNoise * 4.0f + noise) * 0.2f;
    }
}

int CGyroKalman::checkSamples()
{
    if (m_sampleCount < sampleCapacity)
        return 1;
    int index = m_firstSample;
    int minimum = 999999;
    int maximum = -999999;
    float value = m_samples[index].m_value;
    unsigned short time = m_samples[index].m_time;
    index = (index + 1) % sampleCapacity;
    for (int i = 1; i < m_sampleCount; i++) {
        unsigned short elapsed = m_samples[index].m_time - time;
        int difference = (int)(m_samples[index].m_value - value);
        if (magnitude(difference) > 32767)
            difference = (short)difference;
        if (elapsed) {
            int rate = difference / elapsed;
            if (rate > maximum)
                maximum = rate;
            if (rate < minimum)
                minimum = rate;
        }
        value = m_samples[index].m_value;
        time = m_samples[index].m_time;
        index = (index + 1) % sampleCapacity;
    }
    if (maximum - minimum >= sampleSpread) {
        sensorPhalanx()->trace(6, formatRange, minimum, maximum);
        return 0;
    }
    if (m_isBiasUsed) {
        int current = (int)(m_gyroOffset * 5.0f / m_gyroScale);
        if (magnitude(maximum - current) > sampleTolerance || magnitude(minimum - current) > sampleTolerance) {
            sensorPhalanx()->trace(6, formatDeviation, current, minimum, maximum);
            return 0;
        }
    }
    return 1;
}

int CGyroKalman::load(CSensorDataReader &reader)
{
    if (reader.identifier() == 1000) {
        m_gyroScale = reader.readFloat();
        m_savedGyroScale = m_gyroScale;
        return 1;
    } else if (reader.identifier() == 1001) {
        m_gyroOffset = reader.readFloat();
        m_savedGyroOffset = m_gyroOffset;
        return 1;
    } else if (reader.identifier() == 1002) {
        m_wheelScale = reader.readFloat();
        m_savedWheelScale = m_wheelScale;
        return 1;
    } else if (reader.identifier() == 1010) {
        if (reader.length() == sizeof(float[Size])) {
            float variances[Size];
            memcpy(variances, reader.data(), sizeof variances);
            for (int i = 0; i < Size; i++) {
                for (int j = 0; j < Size; j++)
                    m_covariance[i][j] = 0;
                m_covariance[i][i] = variances[i];
            }
            initializeCovariance(m_initial.m_count <= 2);
            return 1;
        }
    } else if (reader.identifier() == 1011) {
        return 1;
    } else if (reader.identifier() == 1012) {
        m_1084 = reader.readInteger();
        return 1;
    } else if (reader.identifier() == 1031) {
        m_latitude = reader.readFloat();
        m_latitudeCosine = cosine(m_latitude.value());
        if (m_latitudeCosine != 0)
            m_inverseCosine = 1 / m_latitudeCosine;
        return 1;
    } else if (reader.identifier() == 1032) {
        m_longitude = reader.readFloat();
        return 1;
    } else if (reader.identifier() == 1030) {
        m_heading = reader.readFloat();
        checkHeading(textLoadData);
        if (m_longitude.value() != 0 && m_latitude.value() != 0)
            m_state = 2;
        else
            m_state = 1;
        m_isLoaded = 1;
        return 1;
    } else if (reader.identifier() == 1013) {
        int isSet = reader.readShort() != 0;
        m_isStandstill = isSet;
        return 1;
    } else if (reader.identifier() == 1003) {
        m_initialCount = reader.readShort();
        return 1;
    } else if (reader.identifier() == 1004) {
        m_initialGyroScale = reader.readFloat();
        return 1;
    } else if (reader.identifier() == 1005) {
        m_initialGyroOffset = reader.readFloat();
        return 1;
    } else if (reader.identifier() == 1006) {
        m_initialWheelScale = reader.readFloat();
        CSensorInitialValues &initial = m_initial;
        initial.set(m_initialCount, m_initialGyroOffset, m_initialGyroScale, m_initialWheelScale);
        useInitialWheelScale();
        initializeCovariance(initial.m_count <= 2);
        return 1;
    } else if (m_bias.CISGyroBiasKalman::load(reader)) {
        return 1;
    }
    return 0;
}
