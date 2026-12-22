#ifndef CASWDLDEVICETIMEOUT_H
#define CASWDLDEVICETIMEOUT_H

#pragma interface

#include "CSWDeviceList.h"
#include "CSWString.h"

class CASWDLDeviceTimeOut {
public:
    CASWDLDeviceTimeOut();
    virtual ~CASWDLDeviceTimeOut();
    void setDevice(const CSWString &name, int id) __asm__("FUN_086cb698");

private:
    CSWString key(const CSWString &name, int id) __asm__("FUN_086cb0fc");
    long long maxTime(const CSWString &name) __asm__("FUN_086cb140");
    bool isEnabled() __asm__("FUN_086cb2b0");
    int find(const CSWString &name, int id) __asm__("FUN_086cb34c");
    bool updateTimeLeft() __asm__("FUN_086cb4e0");

    CSWString m_name;
    int m_id;
    CSWDeviceList m_timesLeft;
    unsigned m_ticksPerUnit;
    long long m_startTime;
};

#endif
