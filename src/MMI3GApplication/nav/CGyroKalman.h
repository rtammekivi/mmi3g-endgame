#ifndef CGYROKALMAN_H
#define CGYROKALMAN_H

#pragma interface

#include "CISGyroBiasKalman.h"

struct CSensorGyroTelegram {
    unsigned short time() const { return m_time; }

    unsigned short m_time;
};

class CSensorSum {
public:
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
    float wheelScale() const { return m_wheelScale; }

    float m_gyroOffset;
    float m_gyroScale;
    float m_wheelScale;
    unsigned short m_count;
    float m_gyroTolerance;
    float m_wheelTolerance;
};

class CGyroKalman : public CKalman<6>, public CSensorStorage {
public:
    virtual void applyCorrection(int row);
    virtual void updateTransition();
    virtual void multiplyLeft();
    virtual void multiplyRight();
    virtual void clear() __asm__("FUN_0937c864");
    virtual int load(CSensorDataReader &reader) __asm__("FUN_0937c8b0");
    virtual int save(void *writer) const;

    float heading() const __asm__("FUN_093760cc");
    void distance(int longitude, int latitude, float *x, float *y) const __asm__("FUN_09376020");
    void distanceTo(float longitude, float latitude, float *x, float *y) const __asm__("FUN_0937b3f0");
    void changeSensor() __asm__("FUN_09376064");
    int quality() const __asm__("FUN_0937cf90");
    void trace() const __asm__("FUN_0937c29c");
    void traceState(const char *title) const __asm__("FUN_0937bfe4");
    int position(float &x, float &y) const __asm__("FUN_0937e038");
    void setPosition(int longitude, int latitude, int heading) __asm__("FUN_0937cc1c");
    void setTemperature(short temperature) __asm__("FUN_0937ea0c");
    void addGyro(const CSensorGyroTelegram *telegram) __asm__("FUN_0937f44c");
    void addOdometer(int, int, short, int isReverse) __asm__("FUN_0937f660");
    void resetScales(float wheelScale) __asm__("FUN_0937b4d4");
    void setScales(int isInitial) __asm__("FUN_0937b5e0");
    void initializeNoise() __asm__("FUN_0937bb80");
    void clearSamples() __asm__("FUN_0937bc88");
    void useInitialWheelScale() __asm__("FUN_0937c1f4");
    void initializeCovariance(int isInitial) __asm__("FUN_0937c540");
    void initializeVariances() __asm__("FUN_0937c63c");
    void reset(int isInitial) __asm__("FUN_0937c6c0");
    void restart() __asm__("FUN_0937c784");
    void updateInitialValues() __asm__("FUN_0937cf14");
    void ignoreReflection() __asm__("FUN_0937d2f0");
    float takeAngleRate() __asm__("FUN_0937db84");
    void updateAngleNoise() __asm__("FUN_0937dcec");
    int checkSamples() __asm__("FUN_0937dd58");

    int hasHeading() const { return m_state != 0; }
    int isSwitchRequested() const { return m_isSwitchRequested; }
    float gyroOffset() const { return m_gyroOffset; }
    float gyroScale() const { return m_gyroScale; }
    float wheelScale() const { return m_wheelScale; }
    const CISGyroBiasKalman &compensation() const { return m_bias; }

private:
    enum {
        SampleCount = 25,
        FLAG_RESTARTED = 16
    };

    void setVariances(float x, float y, float heading);

    struct CFlags {
        unsigned char m_bits;
        int m_isBiasUsed;
    };

    struct CSample {
        short m_angle;
        unsigned short m_time;
        short m_value;
    };

    int m_state;
    int m_660;
    int m_isLoaded;
    float m_668;
    int m_672[4];
    short m_688;
    int m_692[2];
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
    int m_876[3];
    int m_isSwitchRequested;
    int m_892[4];
    float m_908;
    float m_912;
    int m_916[2];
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
    int m_972;
    CSensorSum m_latitude;
    CSensorSum m_longitude;
    float m_latitudeCosine;
    float m_inverseCosine;
    int m_1008[2];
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
    int m_1068[3];
    float m_angleNoise;
    int m_1084[2];
    float m_1092;
    int m_1096;
    int m_1100;
    float m_1104[6];
    int m_1128;
    int m_1132[2];
    float m_1140;
    int m_1144;
    int m_1148[2];
    int m_isOffsetForced;
    int m_1160;
    float m_gpsDistance;
    float m_1168;
    int m_1172;
    int m_1176;
    float m_1180;
    CISGyroBiasKalman m_bias;
    int m_1720[2];
    unsigned short m_reportedAngle;
    int m_1732[6];
    int m_1756[2];
    CSensorInitialValues m_initial;
    CFlags m_flags;
    int m_1796;
};

#endif
