#ifndef CSENSORPHALANX_H
#define CSENSORPHALANX_H

#pragma interface

typedef __builtin_va_list va_list;
#include "CSensorWheel.h"

enum {
    TRACE_ALWAYS = 1,
    TRACE_INFO = 2,
    TRACE_WARNING = 3,
    TRACE_IMPORTANT = 4,
    TRACE_ERROR = 5
};

enum {
    MODE_NORMAL,
    MODE_IGNORE_WHEEL,
    MODE_GPS_ONLY,
    MODE_GPS_ONLY_PLUS
};

enum {
    CALIBRATION_NONE = 0,
    CALIBRATION_COMPLETE = 5
};

enum { TEXT_SIZE = 80 };

struct CSensorTemperatureTelegram {
    unsigned short m_time;
    short m_temperature;
    unsigned short m_sensor;
};

struct CSensorPositionTelegram {
    int m_type;
    char m_data[1];
};

struct CSensorGyroTelegram {
    unsigned short time() const { return m_time; }

    unsigned short m_time;
};

struct CSensorOdometerTelegram {
    short speed() const { return m_speed; }
    int isReverse() const { return m_isReverse != 0; }

    int m_time;
    int m_4;
    int m_8;
    short m_speed;
    short m_isReverse;
};

class CSensorDataReader {
public:
    CSensorDataReader(const char *data, int length);
    ~CSensorDataReader();
    bool isValid() const __asm__("FUN_09375cac");
    int size() const __asm__("FUN_09375b5c");
    int next() __asm__("FUN_09375c54");
    int identifier() const __asm__("FUN_09375e24");
    int length() const __asm__("FUN_09375c80");

private:
    int m_0[12];
};

class CSensorGps {
public:
    int longitude() const __asm__("FUN_09375e3c");
    int latitude() const __asm__("FUN_09375e64");
    short altitude() const __asm__("FUN_09375ef8");
    int fix() const __asm__("FUN_09375e8c");
    short time() const __asm__("FUN_09375eb2");
    float heading() const __asm__("FUN_09375ec8");
    int speed() const __asm__("FUN_09375f20");
    void readPosition(const char *data) __asm__("FUN_093808b4");
    void read(const CSensorPositionTelegram *telegram) __asm__("FUN_09380ea8");
    void invalidate() __asm__("FUN_09380224");
    int temperature() const
    {
        if (m_20 > 0)
            return m_20;
        return m_temperature;
    }

private:
    int m_0[5];
    int m_20;
    int m_24[10];
    int m_64;
    int m_latitude;
    int m_longitude;
    int m_76[2];
    int m_altitude;
    int m_88[122];
    short m_temperature;
    int m_580[3];
};

class CSensorGyroQuality {
public:
    void initialize() __asm__("FUN_09381f14");
    int quality() const __asm__("FUN_09381f84");
    void trace() const __asm__("FUN_09381e44");

private:
    int m_0[7];
    int m_isReverse;
    int m_32[46];
};

class CSensorTemperatureCompensation {
public:
    void range(int &from, int &current, int &to) const __asm__("FUN_0937aff8");
    void coefficients(float &c0, float &c1, float &c2, float &c3) const __asm__("FUN_0937b01a");
    int isUsed() const { return m_isUsed > 0; }
    short temperature() const { return m_temperature; }

private:
    char m_0[476];
    short m_temperature;
    char m_478[34];
    int m_isUsed;
};

class CSensorCalibration {
public:
    float heading() const __asm__("FUN_093760cc");
    void distance(int longitude, int latitude, float &x, float &y) const __asm__("FUN_09376020");
    void distanceTo(float longitude, float latitude, float &x, float &y) const __asm__("FUN_0937b3f0");
    void changeSensor() __asm__("FUN_09376064");
    void clear() __asm__("FUN_0937c864");
    int quality() const __asm__("FUN_0937cf90");
    void trace() const __asm__("FUN_0937c29c");
    int position(float &x, float &y) const __asm__("FUN_0937e038");
    void setTemperature(short temperature) __asm__("FUN_0937ea0c");
    void addGyro(const CSensorGyroTelegram *telegram) __asm__("FUN_0937f44c");
    void addOdometer(int, int, short, int isReverse) __asm__("FUN_0937f660");
    int hasHeading() const { return m_hasHeading != 0; }
    int isSwitchRequested() const { return m_isSwitchRequested; }
    float gyroOffset() const { return m_gyroOffset; }
    float gyroScale() const { return m_gyroScale; }
    float wheelScale() const { return m_wheelScale; }
    const CSensorTemperatureCompensation &compensation() const { return m_compensation; }

private:
    int m_0[164];
    int m_hasHeading;
    int m_660[57];
    int m_isSwitchRequested;
    int m_892[8];
    float m_gyroOffset;
    float m_gyroScale;
    float m_wheelScale;
    int m_936[3];
    float m_heading;
    int m_952[16];
    int m_headingDegrees;
    int m_1020[41];
    CSensorTemperatureCompensation m_compensation;
    int m_1700[25];
};

class CSensorConsole {
public:
    void first() __asm__("FUN_093791d4");
    int next(char *&name, char *&value) __asm__("FUN_09378c1c");

private:
    int m_0[166];
};

class CSensorPhalanx {
public:
    void trace(int level, const char *format, ...) __asm__("FUN_08ede47c");

    void updateMode() __asm__("FUN_09376338");
    void raiseCalibration(int state) __asm__("FUN_09376b20");
    void resetCalibration() __asm__("FUN_09377c44");
    int decodeCalibration(int isFfs, const char *data, int length) __asm__("FUN_093776b0");
    void loadCalibration() __asm__("FUN_093777f8");
    void traceCalibration() __asm__("FUN_093775a8");
    void traceSetup() __asm__("FUN_093792b8");
    void traceConsole() __asm__("FUN_09379250");
    void checkManufacturerCalibration() __asm__("FUN_09379acc");
    void useManufacturerCalibration() __asm__("FUN_09379a64");
    int requestCalibration(int data, int isImmediate) __asm__("FUN_09379924");

    void onOdometer(const CSensorOdometerTelegram *telegram) __asm__("FUN_093763c8");
    void onTemperature(const CSensorTemperatureTelegram *telegram) __asm__("FUN_09376674");
    void onPosition(const CSensorPositionTelegram *telegram) __asm__("FUN_09376f48");
    void onGyro(const CSensorGyroTelegram *telegram) __asm__("FUN_093780fc");
    void checkDistance() __asm__("FUN_09376778");
    void setDirection(float speed, float heading) __asm__("FUN_09376e40");
    void setPosition(float x, float y) __asm__("FUN_09376e8c");
    void setPositionTime(unsigned short time) __asm__("FUN_09376ea4");
    void update(int isGyro, int isWheel) __asm__("FUN_09377f24");
    int isGpsFar();
    int isGpsUsed() __asm__("FUN_0937867c");

    const char *temperatureText() __asm__("FUN_09378a00");
    const char *statusText(const char *text, int key) __asm__("FUN_09378a40");
    const char *mileageText(const char *text) __asm__("FUN_09378cc8");
    const char *gpsUsageText(const char *text) __asm__("FUN_09378d60");
    const char *modeText(const char *text) __asm__("FUN_09379954");

    int variant() const { return m_variant; }

    virtual void v0();
    virtual void beginLoad();
    virtual int loadBlock(CSensorDataReader &reader);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void readFlash(char *data, int &length);
    virtual void writeFlash(char *data, int length);
    virtual void calibrationBuffer(char *&data, int &length);
    virtual void dump(const char *name, const char *data, int length);
    virtual void traceList(int level, const char *format, va_list arguments);
    virtual void v11();
    virtual void v12();
    virtual void manufacturerCalibration(int &data);
    virtual void onCalibrationState(int state);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual int isStandstill();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void setGpsMode(int isGpsMode);
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void onDistance();

private:
    int m_isCalibrationRequested;
    int m_requestedCalibration;
    int m_calibrationState;
    int m_savedState;
    short m_isCalibrated;
    int m_24;
    short m_manufacturerCalibration;
    int m_32[134];
    CSensorGps m_gps;
    CSensorWheel m_wheel;
    CSensorGyroQuality m_quality;
    CSensorCalibration m_calibration;
    int m_3248;
    int m_3252[2];
    unsigned short m_positionTime;
    short m_3262[7];
    short m_heading;
    int m_3280[8];
    float m_speed;
    float m_x;
    float m_y;
    int m_3324[4];
    float m_gpsDistance;
    int m_3344[19];
    float m_distance;
    short m_gpsUsage;
    unsigned m_gpsUsageTime;
    CSensorConsole m_console;
    unsigned short m_lastTime;
    unsigned m_elapsedTime;
    int m_updateCount;
    short m_4108;
    char m_text[TEXT_SIZE];
    int m_4192[11];
    int m_4236;
    int m_4240[3];
    unsigned m_mileage;
    unsigned m_savedMileage;
    int m_4260[9];
    unsigned short m_variant;
    short m_temperatureSensor;
};

CSensorPhalanx *sensorPhalanx() __asm__("FUN_09374d28");

extern "C" void __assert(const char *expression, const char *file, unsigned line, const char *function);

extern int sensorMode __asm__("d_09a5f9e0");
extern unsigned short isExternalGyro __asm__("d_09a5f9e4");
extern const char sensorPhalanxFile[] __asm__("s_09a1af2c");

inline int isGpsOnly()
{
    return sensorMode == MODE_GPS_ONLY || sensorMode == MODE_GPS_ONLY_PLUS;
}

#endif
