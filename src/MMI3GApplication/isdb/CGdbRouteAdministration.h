#ifndef CGDBROUTEADMINISTRATION_H
#define CGDBROUTEADMINISTRATION_H

#include "CGdb.h"
#include "CGdbMrdRoot.h"
#include "CGdbRawRoute.h"
#include "CGnTrace.h"
#include "CMutex.h"

#pragma interface

class IGdbRouteAdministrationCallback {
public:
    virtual int processRoute(const CRouteIdentifier &identifier, int action) = 0;
};

struct CGdbMrdAdministration {
    CGdbMrdObjectPointer m_root;
    CGdbMrdObjectPointer m_current;
    CRouteIdentifier m_identifier;
};

class CGdbRouteAdministrationPointer : public CHeapObjectPointer {
};

class CGdbRouteAdministration : public CHeapObject {
public:
    enum { MaximumCallbackAmount = 8 };

    CGdbRouteAdministration(CGdbPointer &gdb);
    virtual ~CGdbRouteAdministration();
    virtual void destroy() __asm__("FUN_08cbbcd4");

    static bool create(CGdbPointer &gdb, unsigned char navId, CGdbRouteAdministrationPointer &administration)
        __asm__("FUN_08cbb908");
    void Reset() __asm__("FUN_08cbbc40");
    unsigned GetObject(const CRouteIdentifier &identifier, CGdbMrdObjectPointer &object) const __asm__("FUN_08cbaffc");
    unsigned GetObjects(unsigned type, CGdbMrdObjectPointer *objects, unsigned maximumAmount, unsigned &amount) const
        __asm__("FUN_08cbb054");
    unsigned GetChangedObject(CGdbMrdObjectPointer &object) const __asm__("FUN_08cbb0c4");
    unsigned DeleteObject(const CRouteIdentifier &identifier) __asm__("FUN_08cbb114");
    unsigned AddChange(const CRouteIdentifier &identifier, const TIsGdbMrdChange &change) __asm__("FUN_08cbb164");
    unsigned BeginProcess(const CRouteIdentifier &identifier, int subtree, unsigned offset) __asm__("FUN_08cbb1f4");
    unsigned Process(const CRouteIdentifier &identifier, TGdbMrdInformation &information) __asm__("FUN_08cbb27c");
    unsigned AbortProcess(const CRouteIdentifier &identifier) __asm__("FUN_08cbbb40");
    unsigned EndProcess(const CRouteIdentifier &identifier, int &processed) __asm__("FUN_08cbba38");
    unsigned GetRawRoute(const CRouteIdentifier &identifier, CGdbRawRoutePointer &rawRoute) const
        __asm__("FUN_08cbb368");
    bool addCallback(IGdbRouteAdministrationCallback *callback) __asm__("FUN_08cbb404");
    bool removeCallback(IGdbRouteAdministrationCallback *callback) __asm__("FUN_08cbb684");
    unsigned ProcessRoute(const CRouteIdentifier &identifier, int action) __asm__("FUN_08cbb730");
    void Dump() __asm__("FUN_08cbb848");

    CGdbPointer m_gdb;
    unsigned char m_navId;
    mutable CMutex m_lock;
    char m_callbackAmount;
    IGdbRouteAdministrationCallback *m_callbacks[MaximumCallbackAmount];
    CGdbMrdAdministration m_mrd;
};

#endif
