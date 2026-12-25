#ifndef CGYROKALMAN_H
#define CGYROKALMAN_H

#pragma interface

#include "CISGyroBiasKalman.h"

struct CSensorGyroTelegram {
    unsigned short time() const { return m_time; }

    unsigned short m_time;
    short m_2;
    int m_angle;
    unsigned short m_period;
    short m_10;
};

struct CSensorSampleTelegram {
    unsigned short m_angle;
    unsigned short m_2;
    short m_value;
    unsigned short m_time;
};

class CSensorSum {
public:
    CSensorSum(float value);
    CSensorSum(const CSensorSum &other);
    CSensorSum &operator=(const float &value) __asm__("FUN_0937b2bc");
    CSensorSum operator+=(const float &value) __asm__("FUN_0937b36c");
    float value() const __asm__("FUN_0937b2e4");
    void normalize() __asm__("FUN_0937b344");

private:
    float m_sum;
    float m_rest;
    int m_count;
};

class CSensorInitialValues {
public:
    CSensorInitialValues();
    void clear() __asm__("FUN_0937b6e8");
    void reset() __asm__("FUN_0937bb6c");
    int set(unsigned short count, float gyroOffset, float gyroScale, float wheelScale) __asm__("FUN_0937c10c");
    void add(float gyroOffset, float gyroScale, float wheelScale) __asm__("FUN_0937cdd0");
    unsigned short count() const { return m_count; }
    int release() __asm__("FUN_0937d1ac");
    float gyroScale() const { return m_gyroScale; }
    float gyroOffset() const { return m_gyroOffset; }
    float gyroTolerance() const { return m_gyroTolerance; }
    float wheelScale() const { return m_wheelScale; }

    float m_gyroOffset;
    float m_gyroScale;
    float m_wheelScale;
    unsigned short m_count;
    float m_gyroTolerance;
    float m_wheelTolerance;
};

class CSensorGps;

class CGyroKalman : public CKalman<6>, public CSensorStorage {
public:
    CGyroKalman();
    int maximumIndex() const __asm__("FUN_0937b89c");
    virtual void applyCorrection(int row) __asm__("FUN_0937e538");
    virtual void updateTransition() __asm__("FUN_0937e248");
    virtual void multiplyLeft();
    virtual void multiplyRight();
    virtual void save(CSensorDataWriter &writer) const;
    virtual void clear() __asm__("FUN_0937c864");
    virtual int load(CSensorDataReader &reader) __asm__("FUN_0937c8b0");
    virtual void store(CSensorDataWriter &writer, int isSaved) const __asm__("FUN_0937bd0c");

    float heading() const __asm__("FUN_093760cc");
    void distance(int longitude, int latitude, float *x, float *y) const __asm__("FUN_09376020");
    void distanceTo(float longitude, float latitude, float *x, float *y) const __asm__("FUN_0937b3f0");
    void changeSensor() __asm__("FUN_09376064");
    int quality() const __asm__("FUN_0937cf90");
    void trace() __asm__("FUN_0937c29c");
    void checkHeading(const char *title) __asm__("FUN_0937bfe4");
    int position(float &x, float &y) const __asm__("FUN_0937e038");
    int positionVariance() const __asm__("FUN_0937b4a4");
    void checkPosition(CSensorGps *gps, float *x, float *y) __asm__("FUN_0937d3c8");
    void checkOffset() __asm__("FUN_0937d00c");
    void addGps(CSensorGps *gps) __asm__("FUN_0937f73c");
    void setPosition(int longitude, int latitude, int heading) __asm__("FUN_0937cc1c");
    void setTemperature(short temperature) __asm__("FUN_0937ea0c");
    void addGyro(const CSensorGyroTelegram *telegram) __asm__("FUN_0937f44c");
    void addOdometer(int, int, short, int isReverse) __asm__("FUN_0937f660");
    void resetScales(float wheelScale) __asm__("FUN_0937b4d4");
    void setScales(float gyroScale, float gyroOffset, int isInitial) __asm__("FUN_0937c520");
    void setScales(int isInitial) __asm__("FUN_0937b5e0");
    void initializeNoise() __asm__("FUN_0937bb80");
    void clearSamples() __asm__("FUN_0937bc88");
    void useInitialWheelScale() __asm__("FUN_0937c1f4");
    void initializeCovariance(int isInitial) __asm__("FUN_0937c540");
    void initializeVariances() __asm__("FUN_0937c63c");
    void reset(int isInitial) __asm__("FUN_0937c6c0");
    void clear(int isInitial) __asm__("FUN_09376090");
    void requestReset() __asm__("FUN_0937e860");
    float angleNoise() const { return m_angleNoise; }
    void addMotion(float distance, float angle)
    {
        m_912 += distance;
        m_908 += angle;
        m_1756 = 0;
    }
    void addSensors(const CSensorSampleTelegram &telegram) __asm__("FUN_0937f348");
    void restart() __asm__("FUN_0937c784");
    void updateInitialValues() __asm__("FUN_0937cf14");
    void ignoreReflection() __asm__("FUN_0937d2f0");
    float takeAngleRate() __asm__("FUN_0937db84");
    void updateAngleNoise() __asm__("FUN_0937dcec");
    int checkSamples() __asm__("FUN_0937dd58");

    unsigned short angle() const { return m_angle; }
    int hasHeading() const { return m_state != 0; }
    float inverseCosine() const
    {
        if (hasHeading() && m_latitudeCosine != 0.0f)
            return m_inverseCosine;
        return 0.0f;
    }
    void setWheelGap(float seconds) { m_wheelGap = seconds; }
    int invertedCount() const { return m_invertedCount; }
    int isSwitchRequested() const { return m_isSwitchRequested; }
    float compensatedOffset() const __asm__("FUN_09375f88");
    float degreesPerSecond() const __asm__("FUN_09375fc4");
    int readSimulation(const char *text) __asm__("FUN_0937c498");
    float headingVariance() const { return m_covariance[3][3]; }
    float variance(int index) const { return m_covariance[index][index]; }
    int isStanding() const { return m_isStanding; }
    float angleStep() const { return m_speed; }
    float gyroOffset() const { return m_gyroOffset; }
    float gyroScale() const { return m_gyroScale; }
    float wheelScale() const { return m_wheelScale; }
    const CISGyroBiasKalman &compensation() const { return m_bias; }
    CISGyroBiasKalman &compensation() { return m_bias; }

private:
    enum {
        SampleCount = 25
    };

    struct CSample {
        CSample() : m_angle(0), m_time(0), m_value(0) {}
        CSample(unsigned short angle, unsigned short time, short value) : m_angle(angle), m_time(time), m_value(value) {}

        unsigned short m_angle;
        unsigned short m_time;
        short m_value;
    };

    int isStandstill() const
    {
        if (m_isStandstill)
            return 1;
        return 0;
    }

    void setVariances(float x, float y, float heading);

    enum {
        FLAG_SCALE_RESET = 1,
        FLAG_RESTARTED = 16
    };

    void addSample(const CSample &sample) __asm__("FUN_0937dab0");
    void addMovingSample(const CSample &sample) __asm__("FUN_0937f188");
    void processSample() __asm__("FUN_0937eac4");
    void processSamples() __asm__("FUN_0937efe8");
    void processWithOffset() __asm__("FUN_0937f064");
    int checkMovement(int isStanding) __asm__("FUN_0937df60");
    void checkScale() __asm__("FUN_0937e0f8");
    void checkWheelScale() __asm__("FUN_0937e4ec");
    void predictPending() __asm__("FUN_0937e928");
    void predictStep(int time) __asm__("FUN_0937e8ec");
    int addBias(float offset) __asm__("FUN_0937e808");
    void addOffset(float offset, float variance, int isForced) __asm__("FUN_0937e970");
    int addPosition(int longitude, int latitude) __asm__("FUN_0937f54c");

    int m_state;
    int m_660;
    int m_isLoaded;
    float m_668;
    int m_672;
    int m_676;
    int m_680;
    unsigned short m_684;
    short m_686;
    short m_688;
    short m_count690;
    float m_692;
    float m_696;
    float m_700;
    float m_travelled;
    float m_708;
    unsigned short m_angle;
    unsigned short m_lastAngle;
    short m_lastTime;
    short m_lastValue;
    CSample m_samples[SampleCount];
    unsigned short m_sampleCount;
    unsigned short m_nextSample;
    unsigned short m_firstSample;
    unsigned short m_movementStart;
    float m_measuredOffset;
    int m_offsetCount;
    int m_isSwitchRequested;
    int m_movementCount;
    int m_unmarkedCount;
    int m_isMovementLeft;
    int m_isCounted;
    float m_908;
    float m_912;
    int m_invertedCount;
    float m_920;
    float m_gyroScale;
    float m_gyroOffset;
    float m_wheelScale;
    float m_savedGyroScale;
    float m_savedGyroOffset;
    float m_savedWheelScale;
    float m_heading;
    float m_speed;
    float m_sine;
    float m_cosine;
    float m_doubleSine;
    float m_doubleCosine;
    float m_972;
    CSensorSum m_latitude;
    CSensorSum m_longitude;
    float m_latitudeCosine;
    float m_inverseCosine;
    int m_1008;
    int m_1012;
    int m_headingDegrees;
    unsigned short m_initialCount;
    float m_lastTravelled;
    float m_initialGyroScale;
    float m_initialGyroOffset;
    float m_initialWheelScale;
    float m_1040;
    float m_1044;
    float m_1048;
    float m_1052;
    float m_1056;
    float m_1060;
    float m_1064;
    int m_1068;
    int m_1072;
    int m_1076;
    float m_angleNoise;
    int m_1084;
    int m_correctionCount;
    float m_1092;
    float m_1096;
    int m_isStandstill;
    float m_1104[6];
    int m_1128;
    int m_standstillCount;
    int m_isStanding;
    float m_wheelGap;
    int m_1144;
    short m_1148;
    short m_1150;
    float m_1152;
    int m_isOffsetForced;
    int m_1160;
    float m_gpsDistance;
    float m_1168;
    int m_1172;
    int m_1176;
    float m_1180;
    CISGyroBiasKalman m_bias;
    short m_1720;
    int m_1724;
    unsigned short m_reportedAngle;
    int m_1732;
    CSensorGyroTelegram m_lastTelegram;
    int m_1748;
    short m_1752;
    short m_1754;
    int m_1756;
    int m_1760;
    CSensorInitialValues m_initial;
    unsigned char m_flags;
    int m_isBiasUsed;
    short m_1796;
};

#endif
