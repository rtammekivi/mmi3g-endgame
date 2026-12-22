#ifndef MAPPRESTIMESETTINGS_H
#define MAPPRESTIMESETTINGS_H

#pragma interface
#include "CHBString.h"

class CMapTimeSettingsListener;

class CMapTimeSettingsBase {
public:
    CMapTimeSettingsBase();
    ~CMapTimeSettingsBase();
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22();

protected:
    int m_4[36];
};

class CMapTimeSettingsObserver {
public:
    CMapTimeSettingsObserver();
    ~CMapTimeSettingsObserver();
    virtual void slot0();
};

class CMapTimeSettingsMapper {
public:
    CMapTimeSettingsMapper(const CHBString &name, CMapTimeSettingsObserver *observer);
    ~CMapTimeSettingsMapper();

private:
    int m_0[49];
};

class CMapTimeSettingsClient {
public:
    CMapTimeSettingsClient(const CHBString &name, CMapTimeSettingsMapper *mapper);
    ~CMapTimeSettingsClient();

private:
    int m_0[30];
};

class MapPresTimeSettings : public CMapTimeSettingsBase,
        public CMapTimeSettingsObserver {
public:
    MapPresTimeSettings(CMapTimeSettingsListener *listener, const CHBString &name);
    void setReady(int isReady) __asm__("FUN_09060180");
    virtual ~MapPresTimeSettings();

private:
    CMapTimeSettingsMapper m_mapper;
    CMapTimeSettingsClient m_client;
    CMapTimeSettingsListener * m_listener;
};

#endif
