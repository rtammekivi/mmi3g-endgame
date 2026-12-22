#ifndef CVIDEOCONNECTION_H
#define CVIDEOCONNECTION_H

#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceVideoConnection __asm__("d_09cdbf9c");

enum {
    FEATURE_BRIGHTNESS,
    FEATURE_CONTRAST,
    FEATURE_COLOR,
    FEATURE_TINT,
    FEATURE_VIDEO_STANDARD,
    FEATURE_VIDEO_RECT,
    FEATURE_WATCHDOG = 8,
    FEATURE_DEINTERLACING = 10
};

const char *featureName(const int &feature) __asm__("FUN_08426b00");

class CVideoValue {
public:
    CVideoValue();
    CVideoValue(int size);
    CVideoValue(const CVideoValue &other);
    ~CVideoValue();
    CVideoValue &operator=(const CVideoValue &other) __asm__("FUN_0807d6b4");
    const signed char *data() const __asm__("FUN_0807d964");
    int size() const { return m_0[4]; }
    char *stream() { return (char *)&m_0[1]; }

private:
    int m_0[6];
};

int writeValue(char *stream, const signed char &value) __asm__("FUN_080ee4d2");

class CVideoWatchdog;
class CVideoWatchdogTable;
const char *watchdogName(const CVideoWatchdog &watchdog) __asm__("FUN_08429718");
char *writeTable(const CVideoWatchdogTable &table, char *stream) __asm__("FUN_08433768");

class CVideoDataMapper;

class CVideoPersistency {
public:
    int isFeatureValid(unsigned char source, unsigned char sink, const int &feature) __asm__("FUN_0842e384");
    CVideoValue get(unsigned char source, unsigned char sink, const int &feature) __asm__("FUN_0842e4f0");
    int set(unsigned char source, unsigned char sink, const int &feature, CVideoValue value) __asm__("FUN_0842e818");

private:
    int m_0;
    CVideoDataMapper *m_mapper;
};

class CVideoRect {
public:
    CVideoRect();
    ~CVideoRect();
    CVideoRect &operator=(const CVideoRect &other) __asm__("FUN_08430bfc");
    const char *text() const __asm__("FUN_08430c2c");

    short m_x;
    short m_y;
    short m_width;
    short m_height;
};

class CVideoWatchdog {
public:
    CVideoWatchdog();
    CVideoWatchdog(const CVideoWatchdog &other);
    ~CVideoWatchdog();
    CVideoWatchdog &operator=(const CVideoWatchdog &other);
    unsigned char id() const { return m_id; }
    int enabled() const { return m_enabled; }

private:
    unsigned char m_id;
    int m_enabled;
    short m_timeout;
    short m_period;
};

class CVideoWatchdogTable {
public:
    CVideoWatchdogTable();
    ~CVideoWatchdogTable();
    CVideoWatchdogTable &operator=(const CVideoWatchdogTable &other) __asm__("FUN_08434210");
    int count() const { return m_count; }
    CVideoWatchdog &operator[](int i) __asm__("FUN_0843184c");

private:
    int m_count;
    int m_4[5];
};

class CVideoFocusState {
public:
    CVideoFocusState();
    int state() const { return m_state; }

private:
    int m_state;
    int m_4[4];
};

class CVideoClientIds {
public:
    CVideoClientIds();

private:
    int m_0[4];
};

struct CVideoConnectionId {
    unsigned char m_source;
    unsigned char m_sink;
    unsigned char m_client;
};

class CVideoConnection {
public:
    CVideoConnection(CVideoPersistency *persistency, const CVideoConnectionId &id);
    int isFeatureValid(const int &feature) __asm__("FUN_08433420");
    int setProperty(const int &feature) __asm__("FUN_084337d0");
    int getValue(const int &feature) __asm__("FUN_08433274");
    int getVideoStandard() __asm__("FUN_084331e0");
    CVideoRect getVideoRect() __asm__("FUN_08433564");
    CVideoWatchdogTable getVideoWatchdogTable() __asm__("FUN_08434560");
    void printVideoWatchdogTable(const CVideoWatchdogTable &table) __asm__("FUN_08433e18");
    void applyProperty(const int &feature) __asm__("FUN_08434618");
    void setDeInterlacing(const int &mode) __asm__("FUN_084334f0");
    void setVideoStandard(const int &standard) __asm__("FUN_08434a54");
    void setFeature(const int &feature, const signed char &value) __asm__("FUN_08434bbc");
    void changeFeature(const int &feature, const short &step) __asm__("FUN_08434d18");
    void errorVideoFocus(const int &error) __asm__("FUN_08433b6c");
    void errorFeature(const int &feature, const int &error) __asm__("FUN_08433ee0");
    void setVideoWatchdog(const CVideoWatchdog &watchdog) __asm__("FUN_08435728");
    void storeVideoWatchdog(CVideoWatchdogTable &table, const CVideoWatchdog &watchdog) __asm__("FUN_08435624");
    void print() __asm__("FUN_08434de4");
    void focusGranted() __asm__("FUN_08433cc4");
    const unsigned char &source() const { return m_source; }
    const unsigned char &sink() const { return m_sink; }

    CVideoPersistency *m_persistency;
    unsigned char m_source;
    unsigned char m_sink;
    unsigned char m_client;
    CVideoFocusState m_focus;
    CVideoClientIds m_clients;
    int m_deInterlacing;
};

class CVideoConnectionList {
public:
    CVideoConnectionList();
    ~CVideoConnectionList();
    int count() const { return m_count; }
    CVideoConnection *&operator[](int i) __asm__("FUN_0805f3e4");
    void append(CVideoConnection *const &connection) __asm__("FUN_0805f580");
    void add(CVideoConnection *connection) { append(connection); }
    void resize(int n, CVideoConnection *const &fill = 0) __asm__("FUN_080774b0");

private:
    int m_count;
    int m_capacity;
    CVideoConnection **m_data;
    CVideoConnection *m_default;
};

#endif
