#ifndef MAPPRESSCROLLSETTINGS_H
#define MAPPRESSCROLLSETTINGS_H

#pragma interface
#include "CHBString.h"
#include "CHBTrace.h"

class CMapScrollListener;

class CMapScrollValue {
public:
    void setFrameRate(unsigned short value) __asm__("FUN_0856d7e0");
    void setTimeInterval(unsigned short value) __asm__("FUN_0856d8e8");
    void setSpeed1(unsigned short value) __asm__("FUN_0856d9f0");
    void setSpeed2(unsigned short value) __asm__("FUN_0856daf8");
    void setSpeed3(unsigned short value) __asm__("FUN_0856dc00");
    void setMode(int value) __asm__("FUN_0856dd04");
};

class CMapScrollClientBase {
public:
    CMapScrollClientBase();
    ~CMapScrollClientBase();
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void setFrameRate(unsigned short value); virtual void setTimeInterval(unsigned short value);
    virtual void setSpeed1(unsigned short value); virtual void setSpeed2(unsigned short value);
    virtual void setSpeed3(unsigned short value); virtual void setMode(int value); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22();

protected:
    int m_4[36];
};

class CMapScrollDataListener {
public:
    CMapScrollDataListener();
    ~CMapScrollDataListener();
    virtual void slot0();
};

class CMapScrollMapper {
public:
    CMapScrollMapper(const CHBString &name, CMapScrollDataListener *observer);
    ~CMapScrollMapper();
    CMapScrollValue *frameRate() __asm__("FUN_08569044");
    CMapScrollValue *timeInterval() __asm__("FUN_08569056");
    CMapScrollValue *speed1() __asm__("FUN_08569068");
    CMapScrollValue *speed2() __asm__("FUN_0856907a");
    CMapScrollValue *speed3() __asm__("FUN_0856908c");
    CMapScrollValue *mode() __asm__("FUN_085690a0");

private:
    int m_0[49];
};

class CMapScrollClient {
public:
    CMapScrollClient(const CHBString &name, CMapScrollMapper *mapper);
    ~CMapScrollClient();

private:
    int m_0[29];
};

class MapPresScrollSettings : public CMapScrollClientBase,
        public CMapScrollDataListener {
public:
    MapPresScrollSettings(CMapScrollListener *listener, const CHBString &name);
    void setReady(int isReady) __asm__("FUN_09060180");
    void setDefaults() __asm__("FUN_085692fc");
    virtual ~MapPresScrollSettings();

private:
    CMapScrollMapper m_mapper;
    CMapScrollClient m_client;
    int m_isWideScreen;
    CMapScrollListener * m_listener;
};

#endif
