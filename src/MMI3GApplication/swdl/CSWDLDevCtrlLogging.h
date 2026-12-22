#ifndef CSWDLDEVCTRLLOGGING_H
#define CSWDLDEVCTRLLOGGING_H

#pragma interface

#include "CSWDLDevCtrlBase.h"
#include "CSwdlFileLineList.h"

class CSwdlLogChecksums {
public:
    CSwdlLogChecksums(int, int);
    ~CSwdlLogChecksums();
    CSwdlByteList &bytes() __asm__("FUN_0860ab00");
    const CSwdlByteList &bytes() const __asm__("FUN_0860ab00");

private:
    int m_0[5];
};

class CASWDLLogFile {
public:
    static CASWDLLogFile *open(const CSwdlString &path) __asm__("FUN_0868d044");

    virtual ~CASWDLLogFile();
    virtual int read();
    virtual int version();
    virtual CSwdlString startTime();
    virtual int result();
    virtual CSwdlString medium();
    virtual int source();
    virtual CSwdlString endTime();
    virtual CSwdlLogChecksums metaInfoChecksum();
    virtual CSwdlLogChecksums signature();
    virtual int deviceCount();
};

class CASWDLLogDevices {
public:
    CASWDLLogDevices();
    virtual ~CASWDLLogDevices();
    void load() __asm__("FUN_0868ce74");
    unsigned count() __asm__("FUN_0868cb88");
    const CSwdlString &name(unsigned char device) __asm__("FUN_0868ce08");
    const CSwdlString &oldVersion(unsigned char device) __asm__("FUN_0868cd9c");
    const CSwdlString &newVersion(unsigned char device) __asm__("FUN_0868cd30");
    unsigned char state(unsigned char device) __asm__("FUN_0868cccc");
    unsigned error(unsigned char device) __asm__("FUN_0868cc64");

private:
    int m_4[8];
};

class CSPHSwdlLoggingStub {
public:
    virtual ~CSPHSwdlLoggingStub();
    virtual void v2();
    virtual void v3();
    virtual void requestGetEntries();
    virtual void requestSelectEntry(const CHBString &name);
    virtual void requestSelectSession(const unsigned short &session);
    virtual void requestGetGeneralInfo();
    virtual void requestGetDevices();
    virtual void requestGetDeviceInfo(const unsigned short &device);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();

    void acceptGetEntries() __asm__("FUN_086318f4");
    void acceptSelectEntry(const CHBString &name) __asm__("FUN_08631930");
    void acceptSelectSession(const unsigned short &session) __asm__("FUN_08631988");
    void acceptGetGeneralInfo() __asm__("FUN_086319d0");
    void acceptGetDevices() __asm__("FUN_08631a0c");
    void acceptGetDeviceInfo(const unsigned short &device) __asm__("FUN_08631a48");
    void responseSelectEntry(const unsigned short &sessions) __asm__("FUN_08631a90");
    void responseError(int error) __asm__("FUN_08631ae8");
    void responseGetDeviceInfo(const int &error, const CHBString &name, const CHBString &oldVersion,
                               const CHBString &newVersion, const unsigned char &state, const int &detail)
        __asm__("FUN_0863201c");
    void responseGetDevices(const CSwdlUnsignedList &errors, const CSwdlStringList &names) __asm__("FUN_086321b0");
    void responseGetGeneralInfo(const int &version, const CHBString &startTime, const CHBString &endTime,
                                const int &result, const CHBString &medium, const int &source,
                                const CSwdlUnsignedList &signature, const int &devices,
                                const unsigned short &session, const CSwdlUnsignedList &checksum)
        __asm__("FUN_08632294");
    void responseGetEntries(const CSwdlStringList &names, const CSwdlUnsignedList &types) __asm__("FUN_08632438");

private:
    int m_4[26];
};

class CSWDLDevCtrlLogging : public CSWDLDevCtrlBase, public CSPHSwdlLoggingStub {
public:
    virtual ~CSWDLDevCtrlLogging();
    virtual void v3();
    virtual void requestGetEntries();
    virtual void requestSelectEntry(const CHBString &name);
    virtual void requestSelectSession(const unsigned short &session);
    virtual void requestGetGeneralInfo();
    virtual void requestGetDevices();
    virtual void requestGetDeviceInfo(const unsigned short &device);

private:
    int errorNumber(int error) __asm__("FUN_08621bf4");
    int entryType(int type) __asm__("FUN_08621d5c");
    void countSessions() __asm__("FUN_08621db0");
    void convertChecksum(const CSwdlByteList &bytes, CSwdlUnsignedList &words) __asm__("FUN_0862228c");
    void readEntries(CSwdlFileLineList &entries, CSwdlStringList &names, CSwdlUnsignedList &types, int service)
        __asm__("FUN_086225b4");
    void findEntries(CSwdlFileLineList &entries, int service) __asm__("FUN_08622af4");

    int m_serviceStart;
    int m_serviceCount;
    int m_userStart;
    int m_userCount;
    CSwdlStringList m_servicePaths;
    CSwdlStringList m_userPaths;
    CSwdlStringList m_serviceNames;
    CSwdlStringList m_userNames;
    CASWDLLogDevices *m_devices;
    unsigned short m_sessions;
    unsigned short m_session;
};

#endif
