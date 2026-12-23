#ifndef CGSNAVENTRYDATA_H
#define CGSNAVENTRYDATA_H

#pragma interface
#include "CGSNavAppAccess.h"
#include "CSGNavEvents.h"

class CSGNavAppEventListener {
public:
    CSGNavAppEventListener();
    virtual ~CSGNavAppEventListener();
    virtual void processEvent(const CSGNavAppNotificationEvent &event);

private:
    int m_4[3];
};

class CGSNavTownLocation : public CNavLocation {
public:
    CGSNavTownLocation();
    CGSNavTownLocation &operator=(const CNavLocation &location) __asm__("FUN_08dc060c");
    CGSNavTownLocation &operator+=(const CNavLocation &location) __asm__("FUN_08dc317c");
};

class CGSNavStreetLocation : public CNavLocation {
public:
    CGSNavStreetLocation();
    CGSNavStreetLocation &operator=(const CNavLocation &location) __asm__("FUN_08dc063c");
};

class CGSNavCountryLocation : public CNavLocation {
public:
    CGSNavCountryLocation(const CNavLocation &location);
};

class CGSNavAppProxyReference {
public:
    CSGNavAppProxy *&proxy() __asm__("FUN_08dc2de4");

private:
    CSGNavAppProxy **m_proxy;
};

class CGSNavLocationInfoAttribute : public CGSNavTrigger {
public:
    void set(CNavLocation *location, int criterion) __asm__("FUN_08dc05e8");

private:
    void *m_value;
};

#endif
