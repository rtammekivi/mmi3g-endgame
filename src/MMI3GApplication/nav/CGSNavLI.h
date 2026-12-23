#ifndef CGSNAVLI_H
#define CGSNAVLI_H

#pragma interface
#include "CGSNavEntryData.h"
#include "CGSNavLocationFilters.h"
#include "CNavResultCommand.h"

class CGSNavInputResultAttribute : public CGSNavTrigger {
public:
    void set(CHBString name, int result, int count, CNavLocation *location) __asm__("FUN_08dc3134");

private:
    void *m_value;
};

class CGSNavLiData {
public:
    CGSNavLiData();
    ~CGSNavLiData();

protected:
    CGSNavLocationInfoAttribute m_locationInfo;
    CGSNavFlagAttribute m_isLocationSet;
    CGSNavInputResultAttribute m_result;
    CGSNavLocationReference m_location;
    CGSNavLocationReference m_currentLocation;
    CGSNavAppProxyReference m_proxyReference;
    CHBString m_radius;
    int m_40[3];
};

class CGSNavLI;
typedef void (CGSNavLI::*GSNavLiCallback)();

class CGSNavLiCommand : public CNavCommand {
public:
    explicit CGSNavLiCommand(int id);
    virtual ~CGSNavLiCommand();
    void connect(CGSNavLI *target, GSNavLiCallback callback, int isPending, int reserved) __asm__("FUN_08dc30ac");

private:
    int m_16[5];
};

class CGSNavLiEvents {
public:
    explicit CGSNavLiEvents(CGSNavLI *target);
    ~CGSNavLiEvents();
    void connect(unsigned id, GSNavLiCallback callback) __asm__("FUN_08dc4378");
    void disconnect(unsigned id) __asm__("FUN_08dc4120");
    CSGNavAppEventListener *listener(unsigned id) __asm__("FUN_08dc3888");

private:
    int m_0[12];
};

enum {
    NAV_INPUT_MODE_COUNTRY = 4
};

union CGSNavLiHandler {
    CNavCallback m_raw;
    void (CGSNavLI::*m_callback)();
};

class CGSNavLI : public CGSNavLiData {
public:
    explicit CGSNavLI(int id);
    ~CGSNavLI();
    void removeLast() __asm__("FUN_08dc30c8");
    void responseDetails() __asm__("FUN_08dc31d0");
    void responseLocationTexts() __asm__("FUN_08dc3330");
    void responseTransformation() __asm__("FUN_08dc3490");
    void onDetailsForCountry() __asm__("FUN_08dc38e0");
    void processDestinationInvalid() __asm__("FUN_08dc3a10");
    void processRefinement() __asm__("FUN_08dc3b20");
    void processFullMatch() __asm__("FUN_08dc3c38");
    void responseValueList() __asm__("FUN_08dc3d98");
    void responseSpeakableContent() __asm__("FUN_08dc3f98");
    void responseInputMode() __asm__("FUN_08dc43b8");
    void setDestination(int index, const CHBString &name, int criterion, const CHBString &value, int isTownRequested) __asm__("FUN_08dc44a0");

private:
    void callHandler()
    {
        if (m_handlers[m_mode].m_raw.m_entry) {
            typedef void (*Function)(char *);
            (m_handlers[m_mode].m_raw.m_entry & 1
                 ? *(Function *)(*(char **)((char *)this + m_handlers[m_mode].m_raw.m_delta) + m_handlers[m_mode].m_raw.m_entry - 1)
                 : (Function)m_handlers[m_mode].m_raw.m_entry)((char *)this + m_handlers[m_mode].m_raw.m_delta);
        }
    }

    CGSNavLiCommand m_attachCommand;
    int m_88;
    CSGNavAppProxy *m_proxy;
    CGSNavTownLocation m_townLocation;
    CHBString m_name;
    int m_criterion;
    int m_matchResult;
    short m_index;
    CGSNavLiEvents m_events;
    CGSNavLiHandler m_handlers[6];
    int m_mode;
    int m_isTownMissing;
    int m_isTownRequested;
};

#endif
