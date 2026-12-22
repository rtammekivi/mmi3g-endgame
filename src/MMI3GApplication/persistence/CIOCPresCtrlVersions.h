#ifndef CIOCPRESCTRLVERSIONS_H
#define CIOCPRESCTRLVERSIONS_H

#pragma interface

#include "CPersistencePresCtrl.h"

class CByteAttribute {
public:
    unsigned char value() const { return get(); }

private:
    int get() const __asm__("FUN_0809d03c");

    int m_0[6];
};

class CWordAttribute {
public:
    unsigned short value() const { return get(); }

private:
    int get() const __asm__("FUN_0809d2a8");

    int m_0[6];
};

class CStringAttribute {
public:
    const CHBString &value() const __asm__("FUN_08c57118");

private:
    int m_0[12];
};

char *formatNumber(unsigned value, char *buffer, int base) __asm__("FUN_08049e18");

class CVersionInfoAccess : public CRemoteAccess {
public:
    const CStringAttribute &name() const { return m_name; }
    const CByteAttribute &major() const { return m_major; }
    const CByteAttribute &minor() const { return m_minor; }
    const CByteAttribute &patch() const { return m_patch; }

private:
    int m_4[105];
    CStringAttribute m_name;
    CByteAttribute m_major;
    CByteAttribute m_minor;
    CByteAttribute m_patch;
};

class CApplicationVersionAccess : public CRemoteAccess {
public:
    const CByteAttribute &major() const { return m_major; }
    const CByteAttribute &minor() const { return m_minor; }
    const CByteAttribute &day() const { return m_day; }
    const CByteAttribute &month() const { return m_month; }
    const CByteAttribute &year() const { return m_year; }

private:
    int m_4[105];
    CByteAttribute m_major;
    CByteAttribute m_minor;
    CByteAttribute m_day;
    CByteAttribute m_month;
    CByteAttribute m_year;
};

class CBootloaderVersionAccess : public CRemoteAccess {
public:
    const CByteAttribute &first() const { return m_first; }
    const CByteAttribute &third() const { return m_third; }
    int send(int mode) __asm__("FUN_08c5ae20");

private:
    int m_4[105];
    CByteAttribute m_first;
    CByteAttribute m_second;
    CByteAttribute m_third;
};

class CHardwareVersionAccess : public CRemoteAccess {
public:
    const CByteAttribute &number() const { return m_number; }
    const CWordAttribute &variant() const { return m_variant; }
    int send(int mode) __asm__("FUN_08c5ae20");

private:
    int m_4[105];
    CByteAttribute m_number;
    CWordAttribute m_variant;
};

class CStreamAttribute {
public:
    CDiagBusData &value() const __asm__("FUN_0809baa4");

private:
    int m_0;
};

class CMostVersionAccess : public CRemoteAccess {
public:
    const CStreamAttribute &data() const { return m_data; }

private:
    int m_4[105];
    CStreamAttribute m_data;
};

class CVersionInfoDevice {
public:
    CVersionInfoAccess *access() __asm__("FUN_08754df0");
};

class CApplicationVersionDevice {
public:
    CApplicationVersionAccess *access() __asm__("FUN_08754e04");
};

class CBootloaderVersionDevice {
public:
    CBootloaderVersionAccess *access() __asm__("FUN_08754e18");
};

class CHardwareVersionDevice {
public:
    static CHardwareVersionDevice *create(int id, CLogDevClient *client, int instance) __asm__("FUN_084dff14");
    CHardwareVersionAccess *access() __asm__("FUN_08754e40");
};

class CMostVersionDevice {
public:
    CMostVersionAccess *access() __asm__("FUN_08754e90");
};

class CVersionRequests {
public:
    CVersionRequests() : m_bits(0) {}
    int table() const { return m_bits & 1; }
    int vector() const { return m_bits >> 1 & 1; }
    int text() const { return m_bits >> 2 & 1; }
    bool isEmpty() const { return m_bits == 0; }
    void addTable() { m_bits |= 1; }
    void addVector() { m_bits |= 2; }
    void addText() { m_bits |= 4; }
    void clear() { m_bits = 0; }

private:
    unsigned char m_bits : 8;
};

class CBootloaderStatus {
public:
    const unsigned &version() const { return m_version; }
    int versionState() const { return m_versionState; }
    const int &mode() const { return m_mode; }
    const int &modeState() const { return m_modeState; }

private:
    int m_0[28];
    unsigned m_version;
    int m_74[3];
    int m_mode;
    int m_84[9];
    int m_versionState;
    int m_ac[4];
    int m_modeState;
};

class CMostVersionRequests {
public:
    int vector() const { return m_bits & 1; }
    int table() const { return m_bits >> 1 & 1; }
    int configString() const { return m_bits >> 2 & 1; }
    int firmware() const { return m_bits >> 3 & 1; }
    void clear() { m_bits = 0; }

private:
    unsigned char m_bits;
};

class CIOCPresCtrlSWVersionInfoIOC : public CIOCPresCtrlVersion, public CLogDevClient {
public:
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_08905348");

private:
    CSPHPersistenceStub *m_stub;
    CVersionInfoDevice *m_device;
};

class CIOCPresCtrlSWApplication : public CIOCPresCtrlVersion {
public:
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_0891a3f4");

private:
    int m_14[8];
    CSPHPersistenceStub *m_stub;
    CApplicationVersionDevice *m_device;
    int m_3c;
    char m_40;
    CVersionRequests m_requests;
};

class CIOCPresCtrlBootloaderIOC : public CIOCPresCtrlVersion {
public:
    void requestReadBuffer(const long long &key) __asm__("FUN_0891bdc4");
    void requestReadString(const long long &key) __asm__("FUN_0891b164");
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_0891b814");

private:
    int m_14[8];
    int m_state;
    CSPHPersistenceStub *m_stub;
    CBootloaderVersionDevice *m_device;
    CBootloaderStatus *m_status;
    char m_44;
    CVersionRequests m_requests;
    int m_connected;
};

class CIOCPresCtrlHWVersionMU : public CIOCPresCtrlVersion, public CLogDevClient {
public:
    CIOCPresCtrlHWVersionMU(CSPHPersistenceStub *stub);
    virtual ~CIOCPresCtrlHWVersionMU();
    virtual void requestWriteArray(const long long &key, const CPersistenceIntArray &data);
    virtual void requestReadArray(const long long &key);
    virtual void onEvent();
    void requestReadBuffer(const long long &key) __asm__("FUN_0891da64");
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_0891d554");

private:
    enum { MODE_OFF, MODE_ON, MODE_ENDING };

    int m_24;
    CSPHPersistenceStub *m_stub;
    CHardwareVersionDevice *m_device;
    char m_30;
    CVersionRequests m_requests;
    int m_connected;
    int m_mode;
    unsigned char m_sample;
    unsigned short m_variant;
};

class CIOCPresCtrlVersionMostData : public CIOCPresCtrlVersion {
public:
    void processResponse(const CHBLogDevInfoEvent *event, int error) __asm__("FUN_0891e770");

private:
    int m_14[4];
    CSPHPersistenceStub *m_stub;
    CMostVersionDevice *m_device;
    CMostVersionRequests m_requests;
};

#endif
