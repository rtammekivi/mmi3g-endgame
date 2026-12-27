#ifndef CGDBMRDOBJECT_H
#define CGDBMRDOBJECT_H

#include "CHeapObject.h"
#include "CHeapObjectPointer.h"

#pragma interface

class CGdb;
class CGdbMrdObject;
class CGdbRouteAdministration;
struct TGdbMrdInformation;

class CRouteIdentifier {
public:
    enum { Undefined = -18 };
    enum { IdWay, IdTrip, IdRoute, IdSegment, IdAmount };

    CRouteIdentifier()
    {
        m_navId = (unsigned char)Undefined;
        m_ids[IdWay] = 0;
        m_ids[IdTrip] = 0;
        m_ids[IdRoute] = 0;
        m_ids[IdSegment] = 0;
    }

    CRouteIdentifier(unsigned char navId)
    {
        m_navId = navId;
        m_ids[IdWay] = 0;
        m_ids[IdTrip] = 0;
        m_ids[IdRoute] = 0;
        m_ids[IdSegment] = 0;
    }

    CRouteIdentifier &operator=(const CRouteIdentifier &other)
    {
        m_ids[IdWay] = other.m_ids[IdWay];
        m_ids[IdTrip] = other.m_ids[IdTrip];
        m_ids[IdRoute] = other.m_ids[IdRoute];
        m_ids[IdSegment] = other.m_ids[IdSegment];
        m_navId = other.m_navId;
        return *this;
    }

    bool equalNavIds(const CRouteIdentifier &other) const { return m_navId == other.m_navId; }
    void setNavId(unsigned char navId) { m_navId = navId; }
    const char *toString(char *text) const __asm__("FUN_08ca8c88");
    unsigned char getNavId() const { return m_navId; }

    int operator==(const CRouteIdentifier &other) const
    {
        return m_navId == other.m_navId && m_ids[IdWay] == other.m_ids[IdWay] && m_ids[IdTrip] == other.m_ids[IdTrip] &&
               m_ids[IdRoute] == other.m_ids[IdRoute] && m_ids[IdSegment] == other.m_ids[IdSegment];
    }

    int m_ids[IdAmount];
    unsigned char m_navId;
};

struct TIsGdbMrdChange {
    unsigned char m_flags;
    unsigned m_offset;
};

class CGdbMrdObjectPointer : public CHeapObjectPointer {
public:
    CGdbMrdObjectPointer() {}
    CGdbMrdObjectPointer(const CGdbMrdObjectPointer &other) : CHeapObjectPointer(other) {}
    CGdbMrdObjectPointer(CHeapObject *object) : CHeapObjectPointer(object) {}

    CGdbMrdObject *operator->() const { return (CGdbMrdObject *)m_object; }
};

class CGdbMrdObject : public CHeapObject {
public:
    enum { ObjectTypeRoot = 1, ObjectTypeTrip = 2, ObjectTypeWay = 3, AllObjectTypes = -1 };
    enum { StateIdle = 0, StateDestroyed = 1, StateReady = 2, StateBegin = 3, StateProcessed = 4, StateSubtree = 5 };

    CGdbMrdObject(unsigned char type, CHeapObjectBasePointer *selfReference);
    virtual ~CGdbMrdObject();
    virtual void Destroy() __asm__("FUN_08cbf0d0");
    virtual unsigned GetType() __asm__("FUN_08cbf160");
    virtual unsigned GetObject(const CRouteIdentifier &identifier, CGdbMrdObjectPointer &object) __asm__("FUN_08cbf168");
    virtual unsigned GetObjects(unsigned type, CGdbMrdObjectPointer *objects, unsigned maximumAmount, unsigned &amount)
        __asm__("FUN_08cbf1c8");
    virtual unsigned GetChangedObject(CGdbMrdObjectPointer &object) __asm__("FUN_08cbf2b4");
    virtual unsigned DeleteObject(const CRouteIdentifier &identifier) __asm__("FUN_08cbf2e8");
    virtual void AddChange(const TIsGdbMrdChange &change) __asm__("FUN_08cbf280");
    virtual unsigned BeginProcess(int subtree, unsigned offset) __asm__("FUN_08cbf348");
    virtual unsigned Process(TGdbMrdInformation &information, CGdbRouteAdministration &administration)
        __asm__("FUN_08cbf3a8");
    virtual unsigned AbortProcess() __asm__("FUN_08cbf408");
    virtual unsigned EndProcess(int &processed) __asm__("FUN_08cbf468");
    virtual void Dump() __asm__("FUN_08cbf4c8");

    void initialise(CGdb *gdb, const CRouteIdentifier &identifier)
    {
        m_gdb = gdb;
        m_identifier = identifier;
        m_index = 0;
        m_state = StateIdle;
        m_change.m_flags = 32;
        m_change.m_offset = 0;
    }

    CGdb *m_gdb;
    CRouteIdentifier m_identifier;
    unsigned char m_index;
    unsigned char m_state;
    TIsGdbMrdChange m_change;
};

#endif
