#ifndef CGSNAVDBID_H
#define CGSNAVDBID_H

#pragma interface
#include "CGSNavEntryData.h"

class CGSNavFileCountAttribute : public CGSNavTrigger {
public:
    void set(const CHBString &file, int count) __asm__("FUN_08dc29e0");

private:
    void *m_value;
};

class CGSNavCountryLocation : public CNavLocation {
public:
    CGSNavCountryLocation(const CNavLocation &location);
};

class CGSNavDbIdData {
public:
    CGSNavDbIdData();
    ~CGSNavDbIdData();

protected:
    CGSNavFileCountAttribute m_result;
    CGSNavAppProxyReference m_proxyReference;
    CGSNavFlagAttribute m_isLocationSet;
    CGSNavLocationReference m_location;
};

class CGSNavDBID;
typedef void (CGSNavDBID::*GSNavDbIdCallback)();

class CGSNavDbIdCommand : public CNavCommand {
public:
    explicit CGSNavDbIdCommand(int id);
    virtual ~CGSNavDbIdCommand();
    void connect(CGSNavDBID *target, GSNavDbIdCallback callback, int isPending, int reserved) __asm__("FUN_08dc2934");

private:
    int m_16[5];
};

class CGSNavDBID : public CGSNavDbIdData, public CSGNavAppEventListener {
public:
    explicit CGSNavDBID(int id);
    virtual ~CGSNavDBID();
    virtual void processEvent(const CSGNavAppNotificationEvent &event) __asm__("FUN_08dc2cf4");
    int countEntries(const CHBString &name) __asm__("FUN_08dc2a18");
    void requestIds(int type, const CNavAppStringList &names, int count, const CHBString &file, const CHBString &options) __asm__("FUN_08dc2bc8");

private:
    CGSNavDbIdCommand m_attachCommand;
    CSGNavAppProxy *m_proxy;
};

#endif
