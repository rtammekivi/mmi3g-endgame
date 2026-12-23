#ifndef CGDBMRDWAY_H
#define CGDBMRDWAY_H

#include "CGdbMrdObject.h"
#include "CGdbRawRoute.h"

#pragma interface

struct CGdbMrdRouteInformation {
    CGdbMrdRouteInformation()
        : m_length(0), m_destinationIndex(0), m_startIndex(0), m_destinationId(0), m_startX(0), m_startY(0), m_entryX(0), m_entryY(0), m_destinationX(0), m_destinationY(0), m_exitX(0), m_exitY(0)
    {
    }

    CGdbRawRoutePointer m_rawRoute;
    int m_length;
    int m_destinationIndex;
    int m_startIndex;
    int m_destinationId;
    int m_startX;
    int m_startY;
    int m_entryX;
    int m_entryY;
    int m_destinationX;
    int m_destinationY;
    int m_exitX;
    int m_exitY;
};

class CGdbMrdWay : public CGdbMrdObject {
public:
    CGdbMrdWay(CGdbRouteAdministration *administration);
    virtual ~CGdbMrdWay();
    virtual void getDescription(char *description) __asm__("FUN_08cbde4c");
    virtual void Destroy() __asm__("FUN_08cbdf60");
    virtual unsigned GetType() __asm__("FUN_08cbcb80");
    virtual void AddChange(const TIsGdbMrdChange &change) __asm__("FUN_08cbcb88");
    virtual unsigned BeginProcess(int subtree, unsigned offset) __asm__("FUN_08cbcbd8");
    virtual unsigned Process(TGdbMrdInformation &information, CGdbRouteAdministration &administration)
        __asm__("FUN_08cbcd20");
    virtual unsigned AbortProcess() __asm__("FUN_08cbd6e8");
    virtual unsigned EndProcess(int &processed) __asm__("FUN_08cbd7e8");
    virtual void Dump() __asm__("FUN_08cbdc38");

    static void Create(const CRouteIdentifier &identifier, const CGdbMrdObjectPointer &trip, CGdb &gdb,
                       CGdbRouteAdministration &administration, CGdbMrdObjectPointer &way) __asm__("FUN_08cbe074");
    unsigned GetRawRoute(CGdbRawRoutePointer &rawRoute) __asm__("FUN_08cbdc18");

    CGdbRouteAdministration *m_administration;
    CGdbMrdObjectPointer m_trip;
    unsigned m_72;
    unsigned m_76;
    unsigned m_80;
    unsigned short m_84;
    unsigned short m_86;
    unsigned char m_routeType;
    CGdbRawRoutePointer m_rawRoute;
    CGdbMrdRouteInformation m_new;
};

#endif
