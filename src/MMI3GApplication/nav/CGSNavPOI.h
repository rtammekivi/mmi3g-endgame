#ifndef CGSNAVPOI_H
#define CGSNAVPOI_H

#pragma interface
#include "CGSNavEntryData.h"

class CGSNavPoiLocationAttribute : public CGSNavTrigger {
public:
    void set(int result, CNavLocation *location) __asm__("FUN_08dc20dc");

private:
    void *m_value;
};

class CGSNavIndexLocation : public CNavLocation {
public:
    CGSNavIndexLocation(const CNavLocation &location);
};

class CGSNavValueLocation : public CNavLocation {
public:
    CGSNavValueLocation(const CNavLocation &location);
};

class CGSNavPoiData {
public:
    CGSNavPoiData();
    ~CGSNavPoiData();

protected:
    CGSNavFlagAttribute m_isLocationSet;
    CGSNavMuteAttribute m_isAvailable;
    CGSNavPoiLocationAttribute m_result;
    CGSNavLocationReference m_location;
    CGSNavAppProxyReference m_proxyReference;
};

class CGSNavPOI;
typedef void (CGSNavPOI::*GSNavPoiCallback)();

class CGSNavPoiCommand : public CNavCommand {
public:
    explicit CGSNavPoiCommand(int id);
    virtual ~CGSNavPoiCommand();
    void connect(CGSNavPOI *target, GSNavPoiCallback callback, int isPending, int reserved) __asm__("FUN_08dad702");

private:
    int m_16[5];
};

class CGSNavPOI : public CGSNavPoiData, public CSGNavAppEventListener {
public:
    explicit CGSNavPOI(int id);
    virtual ~CGSNavPOI();
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_08dc226c");
    void requestInfo() __asm__("FUN_08dc1fc8");
    void resetLocation() __asm__("FUN_08dc209c");
    void prepareValueLD(int count) __asm__("FUN_08dc23bc");
    void setValue(int count, const CHBString &value) __asm__("FUN_08dc24b4");
    void prepareIndexLD(int count) __asm__("FUN_08dc2534");
    void setIndex(int count, const CHBString &value) __asm__("FUN_08dc2628");
    void setAttribute(int count, int criterion, const CHBString &value) __asm__("FUN_08dc26d4");

private:
    CGSNavPoiCommand m_attachCommand;
    CSGNavAppProxy *m_proxy;
    CGSNavStreetLocation m_poiLocation;
    CHBString m_name;
};

#endif
