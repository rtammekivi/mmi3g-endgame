/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

enum ESensorId { SENSOR_GPS_FIX = 0x200ae, SENSOR_GPS_HEIGHT = 0x200bf };
enum ESensorCommand { SENSOR_STATUS = 0, SENSOR_VALUE = 6 };

struct CSensorRequest;

extern const CSensorRequest heightRequest __asm__("d_09cdfb94");
extern const CHBTraceInfo traceGetHeight __asm__("d_09cdfbe4");
extern const CHBTraceInfo traceStatus __asm__("d_09cdfbd8");
extern const CHBTraceInfo traceValue __asm__("d_09cdfbcc");
extern const CHBTraceInfo traceConnected __asm__("d_09cdfbc0");
extern const char s_getHeight[] __asm__("s_09553660");
extern const char s_notConnected[] __asm__("s_09553674");
extern const char s_setFix[] __asm__("s_095536a0");
extern const char s_setHeight[] __asm__("s_095536bc");
extern const char s_requestHeight[] __asm__("s_095536dc");
extern const char s_heightStatus[] __asm__("s_09553704");
extern const char s_commandInfo[] __asm__("s_09553724");
extern const char s_heightNotification[] __asm__("s_09553768");
extern const char s_fixNotification[] __asm__("s_095537a0");
extern const char s_satellitesChanged[] __asm__("s_095537e0");
extern const char s_currentStatus[] __asm__("s_09553818");
extern const char s_gotCommand[] __asm__("s_0955383c");
extern const char s_satellitesState[] __asm__("s_09553888");
extern const char s_updatedHeight[] __asm__("s_095538b4");
extern const char s_connected[] __asm__("s_095538d0");

extern "C" const char **hbProgramName() __asm__("FUN_0804d424");

class CSensorCommand {
public:
    virtual void vf0();
    virtual void vf1();
    virtual int id() const;
    virtual void vf3();
    virtual int command() const;
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual int integer() const;
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual int number() const;
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual int isValid() const;
    virtual int isValueValid() const;
};

class CSensorProxy {
public:
    void notify(int sensor, const CHBString &client) __asm__("FUN_0853c4dc");
    int request(const CSensorRequest &request) __asm__("FUN_0853c49c");

private:
    int m_data[7];
};

class CHddMgrHeightSensor {
public:
    bool getHeight(int &height) __asm__("FUN_0853c654");
    void onStatus(const CSensorCommand &command) __asm__("FUN_0853c7a4");
    void onValue(const CSensorCommand &command) __asm__("FUN_0853c978");
    void onConnected() __asm__("FUN_0853cab4");

private:
    void notify(int sensor)
    {
        const char *name = *hbProgramName();
        CHBString client(name);
        m_sensors.notify(sensor, client);
    }

    char m_0[108];
    CSensorProxy m_sensors;
    int m_height;
    int m_heightValid;
    int m_satellites;
    int m_heightNotified;
    int m_fixNotified;
    int m_connected;
};

bool CHddMgrHeightSensor::getHeight(int &height)
{
    CHBTrace trace(&traceGetHeight);
    trace.info(s_getHeight);
    if (m_connected == 0) {
        trace.warning(s_notConnected);
        return false;
    }
    if (m_fixNotified == 0) {
        trace.warning(s_setFix);
        notify(SENSOR_GPS_FIX);
        m_fixNotified = 1;
    }
    if (m_heightNotified == 0) {
        trace.warning(s_setHeight);
        notify(SENSOR_GPS_HEIGHT);
        m_heightNotified = 1;
    }
    if (m_heightValid == 0 && m_satellites == 1) {
        trace.info(s_requestHeight);
        m_sensors.request(heightRequest);
    }
    bool valid = false;
    if (m_heightValid == 1 && m_satellites == 1) {
        height = m_height;
        valid = true;
    }
    trace.info(s_heightStatus, valid);
    return valid;
}

void CHddMgrHeightSensor::onStatus(const CSensorCommand &command)
{
    CHBTrace trace(&traceStatus);
    if (trace.isEnabled(64))
        trace.debug(s_commandInfo, command.isValid(), command.isValueValid(), command.command(), command.id());
    if (command.isValid() == 1 && command.command() == SENSOR_STATUS && command.id() == SENSOR_GPS_HEIGHT) {
        trace.info(s_heightNotification, m_heightNotified, m_satellites);
        m_heightNotified = 1;
        if (m_satellites == 1)
            m_sensors.request(heightRequest);
        return;
    }
    if (command.isValid() == 1 && command.isValueValid() == 1 && command.command() == SENSOR_STATUS
        && command.id() == SENSOR_GPS_FIX) {
        trace.info(s_fixNotification, m_fixNotified, m_satellites);
        m_fixNotified = 1;
        int previous = m_satellites;
        if (command.integer() == 3) {
            m_satellites = 1;
            m_sensors.request(heightRequest);
        } else {
            m_satellites = 0;
        }
        if (previous != m_satellites) {
            trace.warning(s_satellitesChanged);
            m_heightValid = 0;
        }
        trace.info(s_currentStatus, m_satellites);
    }
}

void CHddMgrHeightSensor::onValue(const CSensorCommand &command)
{
    CHBTrace trace(&traceValue);
    if (trace.isEnabled(64))
        trace.debug(s_gotCommand, command.isValid(), command.isValueValid(), command.command(), command.id());
    if (command.isValid() == 1 && command.isValueValid() == 1 && command.id() == SENSOR_GPS_HEIGHT
        && command.command() == SENSOR_VALUE) {
        trace.info(s_satellitesState, m_satellites, m_heightValid);
        if (m_satellites == 1) {
            m_height = command.number() / 10;
            m_heightValid = 1;
            trace.info(s_updatedHeight, m_height);
        }
    }
}

void CHddMgrHeightSensor::onConnected()
{
    CHBTrace trace(&traceConnected);
    m_connected = 1;
    trace.warning(s_connected);
    notify(SENSOR_GPS_FIX);
    m_fixNotified = 1;
    notify(SENSOR_GPS_HEIGHT);
    m_heightNotified = 1;
}
