#ifndef CMAPSCROLLSETTINGS_H
#define CMAPSCROLLSETTINGS_H

#pragma interface
#include "CGeneralTimeSettings.h"

struct CEvTime {
    ~CEvTime();
    int m_0[2];
};

class CVMValue {
public:
    CVMValue();
    ~CVMValue();
    void clear() __asm__("FUN_0807a1cc");

    int m_type;
    int m_data[5];
};

class CMapScrollSetting : public CPersistentData {
public:
    CMapScrollSetting(unsigned short id, const CInterfaceVersion &version, void *owner);
    CEvTime time() const __asm__("FUN_08368b20");
};

class CMapScrollFrameRate : public CMapScrollSetting {
public:
    CMapScrollFrameRate(void *owner);
    ~CMapScrollFrameRate();
    CMapScrollFrameRate &operator=(const CMapScrollFrameRate &other) __asm__("FUN_0856df80");

private:
    int m_value;
};

class CMapScrollTimeInterval : public CMapScrollSetting {
public:
    CMapScrollTimeInterval(void *owner);
    ~CMapScrollTimeInterval();
    CMapScrollTimeInterval &operator=(const CMapScrollTimeInterval &other) __asm__("FUN_0856dfcc");

private:
    int m_value;
};

class CMapScrollSpeed1 : public CMapScrollSetting {
public:
    CMapScrollSpeed1(void *owner);
    ~CMapScrollSpeed1();
    CMapScrollSpeed1 &operator=(const CMapScrollSpeed1 &other) __asm__("FUN_0856e018");

private:
    int m_value;
};

class CMapScrollSpeed2 : public CMapScrollSetting {
public:
    CMapScrollSpeed2(void *owner);
    ~CMapScrollSpeed2();
    CMapScrollSpeed2 &operator=(const CMapScrollSpeed2 &other) __asm__("FUN_0856e064");

private:
    int m_value;
};

class CMapScrollSpeed3 : public CMapScrollSetting {
public:
    CMapScrollSpeed3(void *owner);
    ~CMapScrollSpeed3();
    CMapScrollSpeed3 &operator=(const CMapScrollSpeed3 &other) __asm__("FUN_0856e0b0");

private:
    int m_value;
};

class CMapScrollMode : public CMapScrollSetting {
public:
    CMapScrollMode(void *owner);
    ~CMapScrollMode();
    CMapScrollMode &operator=(const CMapScrollMode &other) __asm__("FUN_0856e0fc");

private:
    int m_value;
};

CHBDataStream &operator>>(CHBDataStream &stream, CMapScrollFrameRate &data) __asm__("FUN_0856df64");
int pack(int *data, const CMapScrollFrameRate &item) __asm__("FUN_0856e4e8");
CHBDataStream &operator>>(CHBDataStream &stream, CMapScrollTimeInterval &data) __asm__("FUN_0856dfb0");
int pack(int *data, const CMapScrollTimeInterval &item) __asm__("FUN_0856e504");
CHBDataStream &operator>>(CHBDataStream &stream, CMapScrollSpeed1 &data) __asm__("FUN_0856dffc");
int pack(int *data, const CMapScrollSpeed1 &item) __asm__("FUN_0856e520");
CHBDataStream &operator>>(CHBDataStream &stream, CMapScrollSpeed2 &data) __asm__("FUN_0856e048");
int pack(int *data, const CMapScrollSpeed2 &item) __asm__("FUN_0856e53c");
CHBDataStream &operator>>(CHBDataStream &stream, CMapScrollSpeed3 &data) __asm__("FUN_0856e094");
int pack(int *data, const CMapScrollSpeed3 &item) __asm__("FUN_0856e558");
CHBDataStream &operator>>(CHBDataStream &stream, CMapScrollMode &data) __asm__("FUN_0856e0e0");
int pack(int *data, const CMapScrollMode &item) __asm__("FUN_0856e574");

class CMapScrollSettingsListener {
public:
    CMapScrollSettingsListener();
    virtual ~CMapScrollSettingsListener();
    virtual void onFrameRateChanged();
    virtual void onTimeIntervalChanged();
    virtual void onSpeed1Changed();
    virtual void onSpeed2Changed();
    virtual void onSpeed3Changed();
    virtual void onModeChanged();
    virtual void onData(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data);
    virtual void onDataSaved(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data);
    virtual void onNoData();
    virtual void onNoDataSaved();
    virtual void onAllData();
    virtual void onAllDataSaved();
};

class CMapScrollSettings : public CPersistentDataClient {
public:
    CMapScrollSettings(const CHBString &name, CMapScrollSettingsListener *listener);
    virtual ~CMapScrollSettings();
    virtual void onData(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data)
        __asm__("FUN_0856e124");
    void store() __asm__("FUN_0856e590");

private:
    int send(int id, const CEvTime &time, const CVMValue &value, const int &flags, const int &priority)
        __asm__("FUN_08523a8c");

    CMapScrollSettingsListener *m_listener;
    CMapScrollFrameRate m_frameRate;
    CMapScrollTimeInterval m_timeInterval;
    CMapScrollSpeed1 m_speed1;
    CMapScrollSpeed2 m_speed2;
    CMapScrollSpeed3 m_speed3;
    CMapScrollMode m_mode;
};

#endif
