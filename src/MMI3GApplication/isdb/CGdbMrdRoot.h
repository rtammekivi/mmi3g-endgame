#ifndef CGDBMRDROOT_H
#define CGDBMRDROOT_H

#include "CGdbMrdObject.h"

#pragma interface

class CGdbMrdRoot : public CGdbMrdObject {
public:
    enum { MaximumTripAmount = 64 };

    CGdbMrdRoot();
    virtual ~CGdbMrdRoot();
    virtual void getDescription(char *description) __asm__("FUN_08cbe708");
    virtual void Destroy() __asm__("FUN_08cbead4");
    virtual unsigned GetType() __asm__("FUN_08cbe1f4");
    virtual unsigned GetObject(const CRouteIdentifier &identifier, CGdbMrdObjectPointer &object) __asm__("FUN_08cbe1fc");
    virtual unsigned GetObjects(unsigned type, CGdbMrdObjectPointer *objects, unsigned maximumAmount, unsigned &amount)
        __asm__("FUN_08cbe318");
    virtual unsigned GetChangedObject(CGdbMrdObjectPointer &object) __asm__("FUN_08cbe404");
    virtual unsigned DeleteObject(const CRouteIdentifier &identifier) __asm__("FUN_08cbe96c");
    virtual unsigned BeginProcess(int subtree, unsigned offset) __asm__("FUN_08cbe478");
    virtual unsigned Process(TGdbMrdInformation &information, CGdbRouteAdministration &administration)
        __asm__("FUN_08cbec40");
    virtual unsigned AbortProcess() __asm__("FUN_08cbe580");
    virtual unsigned EndProcess(int &processed) __asm__("FUN_08cbe808");
    virtual void Dump() __asm__("FUN_08cbe668");

    static void Create(CGdb *gdb, CGdbMrdObjectPointer &root, unsigned char navId) __asm__("FUN_08cbeb68");
    void Reset() __asm__("FUN_08cbea54");

    CGdbMrdObjectPointer m_trips[MaximumTripAmount];
    unsigned m_tripAmount;
};

#endif
