#ifndef CGSNAVAPPACCESS_H
#define CGSNAVAPPACCESS_H

#pragma interface
#include "CGSNavCtrl.h"
#include "CNavRoute.h"
#include "CNavStringList.h"
#include "CSGNavProxies.h"

class CNavCtrlEvent;

struct SGSNavDestinationName {
    int m_id;
    int m_4;
    CHBString m_name;
};

class CGSNavDestinationNames {
public:
    CGSNavDestinationNames();
    ~CGSNavDestinationNames();
    CGSNavDestinationNames &operator=(const CNavNumberedDestinations &destinations) __asm__("FUN_08170154");
    SGSNavDestinationName &operator[](int index) __asm__("FUN_08dbfad4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[2];
    SGSNavDestinationName m_default;
};

struct SGSNavRange {
    int m_remaining;
    int m_last;
};

class CGSNavDestinationsInfoAttribute : public CGSNavTrigger {
public:
    void set(CNavStringList formats, CNavStringList names, int count, CHBString status) __asm__("FUN_08dbfdc0");

private:
    void *m_value;
};

class CGSNavPathAttribute : public CGSNavTrigger {
public:
    void set(CHBString path) __asm__("FUN_08dba2b8");

private:
    CHBString *m_value;
};

class CGSNavFileInfoAttribute : public CGSNavTrigger {
public:
    void set(CHBString path, int status, CHBString format) __asm__("FUN_08dbf340");

private:
    void *m_value;
};

class CGSNavRangeAttribute : public CGSNavTrigger {
public:
    void set(SGSNavRange range) __asm__("FUN_08dbf4b8");

private:
    SGSNavRange *m_value;
};

class CGSNavMetricSystemAttribute : public CGSNavTrigger {
public:
    void set(int metricSystem) __asm__("FUN_08dbf498");

private:
    int *m_value;
};

class CGSNavProxyReference {
public:
    CSGNavLiPoiProxy *&proxy() __asm__("FUN_08dbf26c");

private:
    CSGNavLiPoiProxy **m_proxy;
};

class CSGNavListener {
public:
    CSGNavListener();
    virtual ~CSGNavListener();
    virtual void processEvent(const CNavCtrlEvent &event);

private:
    int m_4[3];
};

class CGSNavAppAccessData {
public:
    CGSNavAppAccessData();
    ~CGSNavAppAccessData();

protected:
    CGSNavDestinationsInfoAttribute m_lastDestinationsInfo;
    CGSNavPathAttribute m_lastDestinationsPath;
    CGSNavLocationAttribute m_vicinity;
    CGSNavFileInfoAttribute m_fileInfo;
    CGSNavMuteAttribute m_guidanceState;
    CGSNavRangeAttribute m_destinationRange;
    CGSNavMetricSystemAttribute m_metricSystem;
    CGSNavFlagAttribute m_isLocationSet;
    CGSNavLocationReference m_location;
    CGSNavProxyReference m_proxyReference;
};

struct SGSNavEventResult {
    int m_requestId;
    int m_resultType;
    unsigned m_id;
};

class CGSNavAppAccess;
typedef void (CGSNavAppAccess::*GSNavAppAccessCallback)();

class CGSNavAppAccessCommand : public CNavCommand {
public:
    explicit CGSNavAppAccessCommand(int id);
    virtual ~CGSNavAppAccessCommand();
    void connect(CGSNavAppAccess *target, GSNavAppAccessCallback callback, int isPending, int reserved) __asm__("FUN_08dad6aa");

private:
    int m_16[5];
};

class CGSNavAppAccess : public CGSNavAppAccessData, public CSGNavListener {
public:
    explicit CGSNavAppAccess(int id);
    virtual ~CGSNavAppAccess();
    virtual void processEvent(const CNavCtrlEvent &event) __asm__("FUN_08dbff34");
    void mute(int isMuted) __asm__("FUN_08dbf1dc");
    void attach() __asm__("FUN_08dbf2b4");
    void getLastDestinationsFileInfo() __asm__("FUN_08dbf388");
    void setCurrentRoute(int id) __asm__("FUN_08dbf428");
    void updateCurrentRoute() __asm__("FUN_08dbf4dc");
    void updateRemainingRoute() __asm__("FUN_08dbf580");
    void updateGuidanceState() __asm__("FUN_08dbf624");
    void setRouteOptions(const int &criterion) __asm__("FUN_08dbf6bc");
    void setRouteGuidance(int isActive) __asm__("FUN_08dbf7b8");
    void createLastDestinationsFile() __asm__("FUN_08dbfb0c");
    void getLastDestinations(const CHBString &path, const CHBString &name, const CHBString &language) __asm__("FUN_08dbfd08");
    void getLastDestinationsInfo() __asm__("FUN_08dbfe18");
    void removeTownDetails(CNavLocation &location) __asm__("FUN_08dc0160");
    void removeStreetDetails(CNavLocation &location) __asm__("FUN_08dc02e4");

private:
    CGSNavAppAccessCommand m_attachCommand;
    CSGNavLiPoiProxy *m_proxy;
    CGSNavDestinationNames m_lastDestinations;
    CHBString m_name;
    CHBString m_path;
    CHBString m_language;
    int m_isGuidanceActive;
    int m_remainingDestinations;
    int m_currentDestinations;
    CNavLocation *m_destination;
    CNavLocation m_vicinityLocation;
};

#endif
