#ifndef CGENERALTIMESETTINGS_H
#define CGENERALTIMESETTINGS_H

#pragma interface

#include "CHBString.h"

class CInterfaceVersion {
public:
    CInterfaceVersion(int major, int minor);
    ~CInterfaceVersion();
    int major() const { return m_major; }
    int minor() const { return m_minor; }

private:
    short m_major;
    short m_minor;
    short m_patch;
};

class CHBDataStream {
public:
    int size() const { return m_size; }

private:
    int m_0[4];
    int m_size;
};

class CPersistentData {
public:
    CPersistentData(unsigned short id, const CInterfaceVersion &version, int access, int storage, void *owner);
    CPersistentData &operator=(const CPersistentData &other) __asm__("FUN_0836bf20");
    virtual ~CPersistentData();
    int accepts(const unsigned char &id, const CInterfaceVersion &version) __asm__("FUN_0836a740");
    unsigned short id() const { return m_id; }

private:
    int m_access;
    int m_storage;
    void *m_owner;
    unsigned short m_id;
    CInterfaceVersion m_version;
};

class CGeneralTimeSettingsData : public CPersistentData {
public:
    CGeneralTimeSettingsData(void *owner);
    CGeneralTimeSettingsData &operator=(const CGeneralTimeSettingsData &other) __asm__("FUN_08555fc4");
    virtual ~CGeneralTimeSettingsData();
    int daylightsaving() const { return m_daylightsaving; }
    short userOffset() const { return m_userOffset; }
    void setUserOffset(short minutes) __asm__("FUN_08555d8a");

private:
    int m_timeSource;
    short m_timezone;
    CHBString m_timezoneName;
    short m_timezoneOffset;
    int m_daylightsaving;
    short m_userOffset;
    short m_format;
};

CHBDataStream &operator>>(CHBDataStream &stream, CGeneralTimeSettingsData &data) __asm__("FUN_08555fa8");

class CGeneralTimeSettingsListener {
public:
    CGeneralTimeSettingsListener();
    virtual ~CGeneralTimeSettingsListener();
    virtual void onDataSetGeneralTimeSettings_3_0Changed();
    virtual void onData(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data);
    virtual void onDataSaved(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data);
    virtual void onNoData();
    virtual void onNoDataSaved();
    virtual void onAllData();
    virtual void onAllDataSaved();
};

class CPersistentDataClient {
public:
    CPersistentDataClient(const CHBString &name);
    virtual ~CPersistentDataClient();
    virtual void onMessage(void *message);
    virtual void onSaved(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data);
    virtual void onData(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data);

private:
    int m_4[5];
};

class CGeneralTimeSettings : public CPersistentDataClient {
public:
    CGeneralTimeSettings(const CHBString &name, CGeneralTimeSettingsListener *listener);
    virtual ~CGeneralTimeSettings();
    virtual void onData(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data)
        __asm__("FUN_0855602c");
    CGeneralTimeSettingsData &data() __asm__("FUN_08552ec4");

private:
    CGeneralTimeSettingsListener *m_listener;
    CGeneralTimeSettingsData m_data;
};

#endif
