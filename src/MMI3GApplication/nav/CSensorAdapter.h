#ifndef CSENSORADAPTER_H
#define CSENSORADAPTER_H

#pragma interface

typedef __builtin_va_list va_list;
#include "CISPos.h"

struct SSensorData {
    void clear() __asm__("FUN_08eef2b0");

    short m_time;
    short m_2;
    int m_4;
    short m_8;
    short m_direction;
    int m_way;
    short m_heading;
    float m_20;
    float m_24;
    float m_28;
    float m_32;
    float m_speed;
    float m_40;
    float m_44;
    float m_48;
    float m_52;
    float m_y;
    float m_x;
    float m_64;
    float m_68;
    float m_72;
    float m_76;
};

struct SSensorRates {
    float m_first;
    float m_second;
    float m_third;
};

struct SSensorWheels {
    int m_left;
    int m_right;
};

struct SSensorState {
    int m_0[108];
};

struct SSensorMessage {
    SSensorMessage(int id);
    SSensorMessage(const SSensorRates &rates);

    int m_id;
    union {
        SSensorData m_data;
        SSensorState m_state;
        SSensorWheels m_wheels;
        int m_value;
        short m_short;
    };
};

struct SSensorPacket {
    SSensorPacket(int kind, int time);

    short m_kind;
    short m_2;
    short m_4;
    UInt16 m_length;
    int m_command;
    int m_time;
    int m_x;
    int m_y;
    short m_heading;
    short m_isSafe;
    char m_28[416];
};

struct SMounting {
    short m_0[6];
    short m_12;
    short m_14;
    short m_16;
};

class CSensorChannel {
public:
    CSensorChannel() { memset(this, 0, sizeof(*this)); }
    void setup(int module, const char *name, int output, int level, int isEnabled, int hasTime, int colour, int flags) __asm__("FUN_08e833b0");
    void setModule(int module) __asm__("FUN_08e834a4");
    void write(const char *format, va_list arguments) __asm__("FUN_08e83244");
    void dump(const char *data, int size, va_list arguments) __asm__("FUN_09388d64");
    void write(const char *text) __asm__("FUN_09388d28");

    int m_0[4];
};

class CSensorDataCallback {
public:
    void call(const SSensorData *data) __asm__("FUN_08ef05dc");

    void (*m_function)(void *context, const SSensorData *data);
    void *m_context;
};

class CSensorValueCallback {
public:
    void call(int *value) __asm__("FUN_08eef8b8");

    void (*m_function)(void *context, int *value);
    void *m_context;
};

class CSensorBase {
public:
    CSensorBase();

    virtual void run0() = 0;
    virtual void run1() = 0;
    virtual void run2() = 0;
    virtual void run3() = 0;
    virtual void run4() = 0;
    virtual int getTime() = 0;
    virtual void loadFromFlash(void *data, UInt32 *size) = 0;
    virtual void saveToFlash(const void *data, int size) = 0;
    virtual void run8() = 0;
    virtual void run9() = 0;
    virtual void trace(int channel, const char *format, va_list arguments) = 0;
    virtual void dump(int channel, const char *data, int size, va_list arguments) = 0;
    virtual void trace(int channel, const char *text) = 0;
    virtual void run13() = 0;
    virtual void run14() = 0;
    virtual void run15() = 0;
    virtual void run16() = 0;
    virtual void run17() = 0;
    virtual void setRates(float first, float second, float third) = 0;
    virtual void run19() = 0;
    virtual int getValue() = 0;
    virtual void run21() = 0;
    virtual void run22() = 0;
    virtual void run23() = 0;
    virtual void sendState6(int value) = 0;
    virtual void sendState7(int value) = 0;
    virtual void sendState9(short value) = 0;
    virtual void run27() = 0;
    virtual void run28() = 0;
    virtual void sendState11(int value) = 0;
    virtual void run30() = 0;
    virtual void run31() = 0;
    virtual void run32() = 0;
    virtual void start() = 0;
    virtual void process(const SSensorMessage *message) = 0;

    virtual void run35() = 0;
    virtual void run36() = 0;
    virtual void run37() = 0;

    char m_4[4380];
};

class CSensorSink {
public:
    CSensorSink();

    virtual void sink0() = 0;

    char m_test[16];
    CSensorDataCallback m_dataCallback;
    char m_4412[8];
    CSensorValueCallback m_valueCallback;
    char m_4428[36];
};

class CSensorFilter {
public:
    CSensorFilter(CSensorChannel *channel);

    char m_0[524];
};

class CSensorStorage {
public:
    CSensorStorage();

    char m_0[596];
};

template <class Value>
struct SSensorCleared : public Value {
    SSensorCleared() { memset(this, 0, sizeof(*this)); }
};

class CSensorAdapter : public CSensorBase, public CSensorSink {
public:
    CSensorAdapter();

    virtual int getTime() __asm__("FUN_08eef91c");
    virtual void loadFromFlash(void *data, UInt32 *size) __asm__("FUN_08eefbf8");
    virtual void saveToFlash(const void *data, int size) __asm__("FUN_08eefc78");
    virtual void trace(int channel, const char *format, va_list arguments) __asm__("FUN_08ef0034");
    virtual void dump(int channel, const char *data, int size, va_list arguments) __asm__("FUN_08ef0138");
    virtual void trace(int channel, const char *text) __asm__("FUN_08ef0234");
    virtual void setRates(float first, float second, float third) __asm__("FUN_08eef558");
    virtual int getValue() __asm__("FUN_08eef8d0");
    virtual void sendState6(int value) __asm__("FUN_08eef5a8");
    virtual void sendState7(int value) __asm__("FUN_08eef5ec");
    virtual void sendState9(short value) __asm__("FUN_08eef630");
    virtual void sendState11(int value) __asm__("FUN_08eef6f0");
    virtual void start() __asm__("FUN_08eefea0");
    virtual void process(const SSensorMessage *message) __asm__("FUN_08ef08e0");

    int reset();
    void getSharedMemory(int id, char **data, int *size) __asm__("FUN_08eef930");
    void setWheels(const SSensorWheels *wheels) __asm__("FUN_08eefa4c");
    void setRates(const SSensorRates *rates) __asm__("FUN_08eefb10");
    int receive(void *data) __asm__("FUN_08ef0300");
    int poll() __asm__("FUN_08ef0404");
    void setTunnelExit(const CISPosGeo *position, short isSafe, short heading) __asm__("FUN_08ef045c");
    void setPosition(const CISPosGeo *position, short heading) __asm__("FUN_08ef04f8");
    void setData(const SSensorData *data) __asm__("FUN_08ef0744");
    void getMounting(SMounting *mounting) __asm__("FUN_08ef09c0");
    void setState(const SSensorState *state) __asm__("FUN_08eefbb0");
    void setValue3(int value) __asm__("FUN_08eef7ac");
    void setValue6(int value) __asm__("FUN_08eef850");
    void setValue7(int value) __asm__("FUN_08eef864");
    void setActive() __asm__("FUN_08eef878");
    void setValue9(UInt16 value) __asm__("FUN_08eef88e");
    void setInactive() __asm__("FUN_08eef8a2");
    void trigger() __asm__("FUN_08eef8f8");
    void sendPacket(SSensorPacket *packet) __asm__("FUN_08edf298");
    void startBase() __asm__("FUN_09379b58");
    void setTraceLevel(int level) __asm__("FUN_08ede4f8");
    void setSensorPosition(int x, int y, int heading) __asm__("FUN_093798f8");

    CSensorFilter m_filter;
    CSensorStorage m_storage;
    CSensorChannel m_debug;
    CSensorChannel m_notice;
    CSensorChannel m_info;
    CSensorChannel m_error;
    CSensorChannel m_extra;
    CSensorChannel m_plain;
    int m_lastTime;
    int m_lastPoll;
    int m_5688;
    short m_dataTime;
    SSensorCleared<SSensorData> m_data;
    SSensorCleared<CISPosGeo> m_position;
    int m_dataAmount;
    int m_isBackward;
    SSensorCleared<SSensorState> m_state;
    int m_6228;
    int m_6232;
    int m_6236;
    int m_6240;
    int m_6244;
    short m_6248;
    int m_queueSize;
    int m_queuePercent;
    int m_queueTime;
};

#endif
