#ifndef CSENSORPHALANX_H
#define CSENSORPHALANX_H

#pragma interface

typedef __builtin_va_list va_list;
#include "CGyroKalman.h"
#include "CSensorCorrelation.h"
#include "CSensorDataReader.h"
#include "CSensorGps.h"
#include "CSensorWheel.h"
#include "CSensorWheelMotion.h"
#include "SSensorData.h"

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

class CSentenceReader;

struct CSensorPositionTelegram {
    int m_type;
    union {
        char m_data[432];
        struct {
            unsigned short m_identifier;
            char m_text[430];
        };
    };
};

struct CSensorMotionTelegram {
    unsigned short m_0;
    unsigned short m_flags;
    int m_4;
    int m_acceleration;
    int m_turnRate;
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

class CSensorGyroQuality : public CSensorStorage {
public:
    CSensorGyroQuality();
    void restart() __asm__("FUN_09381e14");
    void setDirection(int direction)
    {
        m_direction = direction;
        if (direction)
            m_changeCount = 10;
    }
    void initialize() __asm__("FUN_09381f14");
    void addDistance(float distance) __asm__("FUN_093821b0");
    int quality() const __asm__("FUN_09381f84");
    void trace() const __asm__("FUN_09381e44");
    void detect(int isReverse) __asm__("FUN_09381fc4");
    int changeCount() const { return m_changeCount; }
    int hasTurned() const { return m_wasReverse != m_isReverse; }
    int isInverted() const __asm__("FUN_09382088");
    void report(const CSensorWheelMotion &motion) __asm__("FUN_093820c0");
    int readSimulation(const char *text) __asm__("FUN_09381e80");
    virtual void clear() __asm__("FUN_09381e28");
    virtual int load(CSensorDataReader &reader) __asm__("FUN_09381f24");
    virtual void save(CSensorDataWriter &writer) const;

private:
    enum { SettledCount = 2 };

    short m_direction;
    int m_changeCount;
    int m_isChanged;
    float m_distance;
    int m_isReverse;
    int m_counter;
    int m_wasReverse;
    int m_reportedGear;
    int m_reportedDirection;
};

class CSensorConsole {
public:
    void first() __asm__("FUN_093791d4");
    int next(char *&name, char *&value) __asm__("FUN_09378c1c");
    const char *text() const __asm__("FUN_09377ca0");
    void setText(const void *text) __asm__("FUN_09378794");
    CSensorConsole();
    int find(const char *name, char **value) __asm__("FUN_093791f4");
    void remove(const char *name) __asm__("FUN_09379eb4");
    void add(const char *name, const char *value) __asm__("FUN_09379ed0");
    void replace(const char *name, const char *value) __asm__("FUN_09379ce0");

private:
    enum { TextSize = 500, NameSize = 31, ValueSize = 101 };

    char m_text[TextSize];
    char m_name[NameSize];
    char m_value[ValueSize];
    int m_input[8];
};

class CSensorTelegramSource {
public:
    CSensorTelegramSource();
    void initialize() __asm__("FUN_093822f4");
    const CSensorPositionTelegram *next(CSensorPositionTelegram *telegram, int size, CSensorPositionTelegram *target) __asm__("FUN_09382ba8");
    void restart() { m_receiver.restart(); }
    virtual void trace(const char *format, ...) __asm__("FUN_093823f0");

private:
    class CReceiver {
    public:
        void restart()
        {
            m_hasSatellites = 0;
            m_496 = 2;
        }
        int hasSatellites() const { return m_hasSatellites; }
        int checksum(const char *text) __asm__("FUN_08e792c8");
        int readRecord(CSentenceReader *reader, CSensorGpsRecord *record) __asm__("FUN_08e79cd0");
        int readText(const char *text, CSensorGpsData *data, int time) __asm__("FUN_09382250");
        int readMessage(const char *message, CSensorGpsData *data, int isChecked) __asm__("FUN_08e7bb2c");

    private:
        int m_0[124];
        int m_496;
        int m_500[3];
        int m_hasSatellites;
        int m_516;
    };

    class CText {
    public:
        CText() __asm__("FUN_0938369c");
        int decode(CSentenceReader *reader, CSensorPositionTelegram *telegram, int *size) __asm__("FUN_09383c60");

    private:
        int m_0;
    };

    void log(const CSensorPositionTelegram *telegram, int size) __asm__("FUN_09382484");
    void logSatellites(const CSensorGpsData *data) __asm__("FUN_09382518");
    int execute(CSentenceReader *reader) __asm__("FUN_09382654");
    int simulate(CSentenceReader *reader) __asm__("FUN_09382318");
    const CSensorPositionTelegram *finish(const CSensorPositionTelegram *telegram, int size, CSensorPositionTelegram *target)
        __asm__("FUN_09382290");

    CText m_text;
    CReceiver m_receiver;
    int m_isCoded;
    int m_532;
};

class CSensorHeadings {
public:
    void setRate(float rate) __asm__("FUN_09376126");
    void setTime(unsigned short time) __asm__("FUN_09376136");
    short degrees() const __asm__("FUN_09376148");

private:
    float m_rate;
    unsigned short m_time;
    int m_8;
};

class CSensorLine {
public:
    CSensorLine();

private:
    int m_0;
};

class CSensorPhalanx {
public:
    void trace(int level, const char *format, ...) __asm__("FUN_08ede47c");

    CSensorPhalanx();
    void initialize() __asm__("FUN_09379b58");
    void process(CSensorPositionTelegram *telegram, int size) __asm__("FUN_0937975c");
    void report(int isForced) __asm__("FUN_093794ac");
    void onReceiverData(const char *data) __asm__("FUN_0937808c");
    void onGpsData(const char *data) __asm__("FUN_093780c4");
    void onExtendedPosition(const CSensorPositionTelegram *telegram) __asm__("FUN_093770c0");
    void restart() __asm__("FUN_09376244");
    void clear() __asm__("FUN_093785f0");
    void updateMode() __asm__("FUN_09376338");
    void raiseCalibration(int state) __asm__("FUN_09376b20");
    void resetCalibration() __asm__("FUN_09377c44");
    int decodeCalibration(int isFfs, const char *data, int length) __asm__("FUN_093776b0");
    void loadCalibration() __asm__("FUN_093777f8");
    void traceCalibration() __asm__("FUN_093775a8");
    void updateSavedState() __asm__("FUN_09376318");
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
    float speed() const __asm__("FUN_09374d64");
    void update(int isGyro, int isWheel) __asm__("FUN_09377f24");
    int isWheelMissing() __asm__("FUN_09378e20");
    int isGpsFar();
    int isGpsIgnored() const __asm__("FUN_09378668");
    int isGpsUsed() __asm__("FUN_0937867c");

    const char *temperatureText(const char *text, int key) __asm__("FUN_09378a00");
    const char *statusText(const char *text, int key) __asm__("FUN_09378a40");
    const char *mileageText(const char *text, int key) __asm__("FUN_09378cc8");
    const char *gpsUsageText(const char *text, int key) __asm__("FUN_09378d60");
    const char *modeText(const char *text, int key) __asm__("FUN_09379954");

    const char *consoleText(const char *text, int key) __asm__("FUN_09379ee4");
    const char *command(const char *text, int key) __asm__("FUN_0937a1f4");
    void readSimulation(const char *text) __asm__("FUN_0937792c");
    void checkWheelSignal() __asm__("FUN_093767c4");
    int mileage() const __asm__("FUN_0937622e");
    float slope() const __asm__("FUN_09376e24");

    void encodeCalibration(CSensorDataWriter &writer, int isFfs) __asm__("FUN_09377cb0");
    void saveCalibration(int isWritten) __asm__("FUN_09377dd8");
    void checkCalibrationRequest() __asm__("FUN_09379394");
    void onWheel(const CSensorWheelData &data) __asm__("FUN_093784d4");
    void onSample(const CSensorSampleTelegram &telegram) __asm__("FUN_09378160");
    void checkGyro(const CSensorMotionTelegram &telegram) __asm__("FUN_0937642c");
    void checkTurnCorrelation() __asm__("FUN_09376c68");
    void updateTurnRatio() __asm__("FUN_09376d78");

    int variant() const { return m_variant; }
    void debug(const char *format, va_list arguments) { traceList(0, format, arguments); }
    unsigned short reportAge() const { return m_lastTime - m_data.m_time; }

    virtual void v0();
    virtual void beginLoad();
    virtual int loadBlock(CSensorDataReader &reader) __asm__("FUN_093787bc");
    virtual void v3();
    virtual void v4();
    virtual int clock();
    virtual void readFlash(char *data, int &length);
    virtual void writeFlash(char *data, int length);
    virtual void calibrationBuffer(char *&data, int &length);
    virtual void dump(const char *name, const char *data, int length);
    virtual void traceList(int level, const char *format, va_list arguments);
    virtual void v11();
    virtual void v12();
    virtual void manufacturerCalibration(int &data);
    virtual void onCalibrationState(int state);
    virtual void onData(const SSensorData &data);
    virtual void onPositionData(const CSensorGpsData &data);
    virtual void onDirection(short gear, short direction);
    virtual void onScales(float gyroScale, float gyroOffset, float wheelScale);
    virtual void loadStorage();
    virtual int isStandstill();
    virtual void onGyroSample(unsigned short angle, unsigned short time);
    virtual void onGyroOffset(float offset);
    virtual void onWheelSample(unsigned short count, unsigned short time);
    virtual void setReverse(int isReverse);
    virtual void setGpsMode(int isGpsMode);
    virtual void onGpsAge(unsigned short age);
    virtual void onVirtualWheelStop();
    virtual void v28();
    virtual void onWheelSignal(int isPresent);
    virtual void onWheelBackwards();
    virtual void onDistance();
    virtual void onBadGyro();

    enum { AccelerationCount = 5, ValueCount = 4 };

public:
    int m_isCalibrationRequested;
    int m_requestedCalibration;
    int m_calibrationState;
    int m_savedState;
    short m_isCalibrated;
    int m_isLoaded;
    short m_manufacturerCalibration;
    CSensorTelegramSource m_source;
    CSensorGps m_gps;
    CSensorWheel m_wheel;
    CSensorGyroQuality m_quality;
    CSensorWheelMotion m_motion;
    CSensorStandstill m_standstill;
    CGyroKalman m_calibration;
    int m_3248;
    CSensorSampleTelegram m_virtualSample;
    SSensorData m_data;
    float m_gpsDistance;
    float m_turnCorrelation;
    float m_turnRate;
    float m_turnRatio;
    float m_rotation;
    CSensorHeadings m_headings;
    short m_3372[ValueCount];
    short m_3380[ValueCount];
    unsigned short m_3388;
    unsigned short m_signalCount;
    unsigned short m_signalTime;
    int m_signalState;
    int m_checkCount;
    int m_reverseCount;
    int m_checkMileage;
    float m_checkDistance;
    int m_isChecked;
    float m_distance;
    short m_gpsUsage;
    unsigned m_gpsUsageTime;
    CSensorConsole m_console;
    unsigned short m_lastTime;
    unsigned m_elapsedTime;
    int m_updateCount;
    short m_4108;
    char m_text[TEXT_SIZE];
    char m_command[3];
    char m_argument[40];
    short m_number;
    int m_hasOtherVersion;
    short m_4240;
    int m_4244;
    int m_updateAge;
    unsigned m_mileage;
    unsigned m_savedMileage;
    unsigned m_mileageInterval;
    unsigned m_nextMileage;
    CSensorWheelData m_virtualWheel;
    int m_isVirtualWheelStopped;
    unsigned short m_gpsAge;
    int m_4292;
    unsigned short m_variant;
    short m_temperatureSensor;
    float m_gpsTurnRate;
    float m_gpsHeading;
    float m_gpsX;
    float m_gpsY;
    CSensorLine m_line;
    float m_accelerations[AccelerationCount];
    short m_accelerationIndex;
    int m_acceleration;
    int m_lastSpeed;
    unsigned short m_lastSpeedTime;
    int m_isWheelSeen;
    CSensorCorrelation m_correlation;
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
