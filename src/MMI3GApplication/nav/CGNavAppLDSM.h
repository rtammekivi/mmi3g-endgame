#ifndef CGNAVAPPLDSM_H
#define CGNAVAPPLDSM_H

#pragma interface

#include "CGNavAppSM.h"

typedef CHBString (*CNavLocationNameFunction)(const CNavLocationDetails &location);

CHBString createLocationName(const CNavLocationDetails &location) __asm__("FUN_0814dbe8");

class CGNavPersistentLastDestinations {
public:
    CGNavPersistentLastDestinations(CHBList<CNavLastDestination> *destinations, const CHBString &name, IPNavPersistenceCtrl *ctrl);
    virtual void serialize();

private:
    CHBList<CNavLastDestination> *m_destinations;
    CHBString m_name;
};

class CGNavAppLDInterface {
public:
    CGNavAppLDInterface();
    virtual void onBootstrapEvent(int event) = 0;
    virtual void getAll() = 0;
    virtual void getDestination(unsigned id) = 0;
    virtual CNavLocation getLastDestinationDescription(unsigned index) = 0;
    virtual void deleteDestination(unsigned id) = 0;
    virtual void deleteAll() = 0;
    virtual void addDestination(const CNavLocationDetails &location, const CHBString &title, int isNotified) = 0;
    virtual void replaceDestination(const unsigned &id, const CNavLocationDetails &location, const CHBString &title) = 0;
    virtual void replaceAll(const CHBList<CNavLastDestination> &destinations) = 0;
};

class CGNavAppLDSM : public CGNavAppSM, public CGNavAppLDInterface, public IPNavPersistenceCtrlClient {
public:
    CGNavAppLDSM(const SNavLDElement *const *defaultDestinations, int maxListSize, CGNavAppBase *app, CNavLocationNameFunction createName);
    virtual ~CGNavAppLDSM();
    virtual void onBootstrapEvent(int event) __asm__("FUN_0814d578");
    virtual void getAll() __asm__("FUN_0814e5e8");
    virtual void getDestination(unsigned id) __asm__("FUN_0814daf4");
    virtual CNavLocation getLastDestinationDescription(unsigned index) __asm__("FUN_0814dea8");
    virtual void deleteDestination(unsigned id) __asm__("FUN_0814e088");
    virtual void deleteAll() __asm__("FUN_0814eab0");
    virtual void addDestination(const CNavLocationDetails &location, const CHBString &title, int isNotified) __asm__("FUN_0814e6e4");
    virtual void replaceDestination(const unsigned &id, const CNavLocationDetails &location, const CHBString &title) __asm__("FUN_0814d914");
    virtual void replaceAll(const CHBList<CNavLastDestination> &destinations) __asm__("FUN_0814e3d4");
    virtual CHBString createName(const CNavLocationDetails &location) const __asm__("FUN_0814d530");
    virtual void updateList(int isStored) __asm__("FUN_0814ed3c");
    virtual void processEvent(IPNavPersistenceCtrl *ctrl, int event) __asm__("FUN_0814e1a8");

private:
    CHBList<CNavLastDestination> m_destinations;
    CGNavPersistentLastDestinations m_persistentDestinations;
    int m_maxListSize;
    unsigned m_lastId;
    const SNavLDElement *const *m_defaultDestinations;
    CNavLocationNameFunction m_createName;
};

#endif
