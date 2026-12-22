#ifndef CCISSOTGPSMOST_H
#define CCISSOTGPSMOST_H

#pragma interface
#include "SotPositionQueue.h"

struct SGpsMessage {
    enum {
        RawData = 701,
        Position = 803,
        SensorData = 808,
        Attributes = 810,
        CarPosition = 812,
        SetFrequency = 813,
        FrequencySet = 814
    };

    int m_type;
    int m_id;
    int m_size;
    int m_values[21];
};

struct SFrequencyRequest {
    int m_type;
    int m_id;
    int m_size;
    int m_context;
    int m_frequency;
};

class CGpsRingQueue {
public:
    static CGpsRingQueue *instance() __asm__("FUN_081fcb04");
    static CGpsRingQueue *requests() __asm__("FUN_081fcb20");
    int readerCount() __asm__("FUN_08ea1d10");
    int put(const SGpsMessage *message, unsigned int size, int flags) __asm__("FUN_08ea1938");
    int peek(void *data, unsigned int size, unsigned int *read, void **context) __asm__("FUN_08ea1b88");
    int pop() __asm__("FUN_08ea1958");
    int isEmpty() const { return m_first == m_last; }

private:
    int m_0[3];
    int m_first;
    int m_last;
};

class SotTimer {
public:
    SotTimer();
    void restart() __asm__("FUN_08f3c9d8");
    int start() const __asm__("FUN_08f3b9ae");
    int isElapsed(int milliseconds) const __asm__("FUN_08f3c9f8");

private:
    int m_start;
};

class CPositionReliability {
public:
    CPositionReliability(const int *isLogging);
    void setStatus(unsigned int status) __asm__("FUN_08f3c3a8");
    int isCalibrated() const __asm__("FUN_08f3b9e0");
    int property() const __asm__("FUN_08f3c404");
    void setMatched(int isMatched) { m_isMatched = isMatched; }

private:
    const int *m_isLogging;
    unsigned int m_status;
    int m_8;
    int m_isDeadReckoning;
    int m_16;
    int m_20;
    int m_isMatched;
    int m_isCalibrated;
};

struct SGpsRawData {
    SGpsRawData() { memset(this, 0, sizeof(*this)); }

    int m_0[2];
    int m_fix;
    int m_12;
    int m_mode;
    int m_20[2];
    short m_day;
    short m_month;
    short m_year;
    short m_hour;
    short m_minute;
    short m_second;
    short m_milliseconds;
    short m_visible;
    short m_used;
    short m_tracked;
    int m_longitude;
    int m_latitude;
    int m_altitude;
    int m_60;
    int m_speed;
    int m_68;
    short m_course;
    short m_74;
    short m_horizontal;
    short m_vertical;
    short m_precision;
    int m_84[87];
};

class SotMessageBase {
public:
    SotMessageBase() __asm__("FUN_08f37284");
    virtual ~SotMessageBase();

protected:
    SotNavigation *m_navigation;
};

class CCISSotGpsMost : public SotMessageBase {
public:
    CCISSotGpsMost();
    virtual ~CCISSotGpsMost();
    void update() __asm__("FUN_08f3bb10");
    int handleCommand(int id, const char *command, char *output, int size) __asm__("FUN_08f3bd4c");
    void sendRawData() __asm__("FUN_08f3bfcc");
    void sendSensorData(const SNavPosition *position) __asm__("FUN_08f42200");
    void sendDummyPosition() __asm__("FUN_08f422e0");
    void sendPosition(const SNavPosition *position) __asm__("FUN_08f42388");
    void sendCarPosition(const SNavPosition *position) __asm__("FUN_08f42524");
    int checkFrequency() __asm__("FUN_08f426e8");
    void sendAttributes(const SNavPosition *position) __asm__("FUN_08f428ec");
    void sendRealVelocity() __asm__("FUN_08f42bc4");
    void sendStreet(const SNavPosition *position) __asm__("FUN_08f3b9fe");
    void sendTraffic(const SNavPosition *position) __asm__("FUN_08f3c380");
    void sendSatellites(const SNavPosition *position) __asm__("FUN_08f42cc4");
    void sendDilution(const SNavPosition *position) __asm__("FUN_08f42d1c");
    void sendDummies() __asm__("FUN_08f42d70");
    void growQueue() __asm__("FUN_08f3bd30");
    SotNavigation *navigation() const __asm__("FUN_08f3c358");

private:
    int m_8;
    int m_12;
    int m_unread;
    int m_limit;
    int m_24;
    SNavPosition m_position;
    SotTimer m_secondTimer;
    SotTimer m_slowTimer;
    SotTimer m_carTimer;
    SotTimer m_statisticsTimer;
    int m_carPositions;
    SGpsRawData m_raw;
    int m_hasRawData;
    int m_isLogging;
    int m_isStatic;
    int m_frequency;
    int m_velocity;
    short m_speedCategory;
    CPositionReliability m_reliability;
};

#endif
