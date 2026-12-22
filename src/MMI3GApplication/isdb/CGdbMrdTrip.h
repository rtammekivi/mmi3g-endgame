#ifndef CGDBMRDTRIP_H
#define CGDBMRDTRIP_H

#include "CGdbMrdObject.h"

#pragma interface

class CGdbMrdTrip : public CGdbMrdObject {
public:
    enum { MaximumWayAmount = 64 };

    CGdbMrdTrip();
    virtual ~CGdbMrdTrip();
    virtual void getDescription(char *description) __asm__("FUN_08cc3720");
    virtual void Destroy() __asm__("FUN_08cc3b1c");
    virtual unsigned GetType() __asm__("FUN_08cc30f4");
    virtual unsigned GetObject(const CRouteIdentifier &identifier, CGdbMrdObjectPointer &object) __asm__("FUN_08cc30fc");
    virtual unsigned GetObjects(unsigned type, CGdbMrdObjectPointer *objects, unsigned maximumAmount, unsigned &amount)
        __asm__("FUN_08cc3250");
    virtual unsigned GetChangedObject(CGdbMrdObjectPointer &object) __asm__("FUN_08cc3340");
    virtual unsigned DeleteObject(const CRouteIdentifier &identifier) __asm__("FUN_08cc3a00");
    virtual unsigned BeginProcess(int subtree, unsigned offset) __asm__("FUN_08cc340c");
    virtual unsigned Process(TGdbMrdInformation &information, CGdbRouteAdministration &administration)
        __asm__("FUN_08cc3dcc");
    virtual unsigned AbortProcess() __asm__("FUN_08cc3504");
    virtual unsigned EndProcess(int &processed) __asm__("FUN_08cc3840");
    virtual void Dump() __asm__("FUN_08cc3648");

    static void Create(const CRouteIdentifier &identifier, const CGdbMrdObjectPointer &root, CGdb &gdb,
                       CGdbMrdObjectPointer &trip) __asm__("FUN_08cc3c30");

    CGdbMrdObjectPointer m_root;
    CGdbMrdObjectPointer m_ways[MaximumWayAmount];
    unsigned char m_wayAmount;
    char m_currentWay;
};

#endif
