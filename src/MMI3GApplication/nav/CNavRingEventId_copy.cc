/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV15CNavRingEventId=0x0986c17c _ZN18CNavServiceEventIdC1ERKS_=0x08e46ea8 _ZTV18CNavServiceEventId=0x0986c1fc _ZN24CNavRouteGuidanceEventIdC1ERKS_=0x08e47f48 _ZTV24CNavRouteGuidanceEventId=0x0986c1bc _ZN18CNavControlEventIdC1ERKS_=0x08e48440 _ZTV18CNavControlEventId=0x0986c18c _ZN18CNavNewTripEventIdC1ERKS_=0x08e48938 _ZTV18CNavNewTripEventId=0x0986c1ec _ZN17CNavOutputEventIdC1ERKS_=0x08e48e30 _ZTV17CNavOutputEventId=0x0986c1ac _ZN23CNavRouteDisplayEventIdC1ERKS_=0x08e49328 _ZTV23CNavRouteDisplayEventId=0x0986c19c _ZN22CNavPositioningEventIdC1ERKS_=0x08e49820 _ZTV22CNavPositioningEventId=0x0986c1dc _ZN23CNavDistanceTimeEventIdC1ERKS_=0x08e49d18 _ZTV23CNavDistanceTimeEventId=0x0986c1cc */

#pragma interface

class CNavRingEventId {
public:
    CNavRingEventId(const CNavRingEventId &other) : m_id(other.m_id) {}
    virtual ~CNavRingEventId();

private:
    int m_id;
};

class CNavServiceEventId : public CNavRingEventId {
public:
    CNavServiceEventId(const CNavServiceEventId &other);
    virtual ~CNavServiceEventId();
};

class CNavRouteGuidanceEventId : public CNavRingEventId {
public:
    CNavRouteGuidanceEventId(const CNavRouteGuidanceEventId &other);
    virtual ~CNavRouteGuidanceEventId();
};

class CNavControlEventId : public CNavRingEventId {
public:
    CNavControlEventId(const CNavControlEventId &other);
    virtual ~CNavControlEventId();
};

class CNavNewTripEventId : public CNavRingEventId {
public:
    CNavNewTripEventId(const CNavNewTripEventId &other);
    virtual ~CNavNewTripEventId();
};

class CNavOutputEventId : public CNavRingEventId {
public:
    CNavOutputEventId(const CNavOutputEventId &other);
    virtual ~CNavOutputEventId();
};

class CNavRouteDisplayEventId : public CNavRingEventId {
public:
    CNavRouteDisplayEventId(const CNavRouteDisplayEventId &other);
    virtual ~CNavRouteDisplayEventId();
};

class CNavPositioningEventId : public CNavRingEventId {
public:
    CNavPositioningEventId(const CNavPositioningEventId &other);
    virtual ~CNavPositioningEventId();
};

class CNavDistanceTimeEventId : public CNavRingEventId {
public:
    CNavDistanceTimeEventId(const CNavDistanceTimeEventId &other);
    virtual ~CNavDistanceTimeEventId();
};

CNavServiceEventId::CNavServiceEventId(const CNavServiceEventId &other)
    : CNavRingEventId(other)
{
}

CNavRouteGuidanceEventId::CNavRouteGuidanceEventId(const CNavRouteGuidanceEventId &other)
    : CNavRingEventId(other)
{
}

CNavControlEventId::CNavControlEventId(const CNavControlEventId &other)
    : CNavRingEventId(other)
{
}

CNavNewTripEventId::CNavNewTripEventId(const CNavNewTripEventId &other)
    : CNavRingEventId(other)
{
}

CNavOutputEventId::CNavOutputEventId(const CNavOutputEventId &other)
    : CNavRingEventId(other)
{
}

CNavRouteDisplayEventId::CNavRouteDisplayEventId(const CNavRouteDisplayEventId &other)
    : CNavRingEventId(other)
{
}

CNavPositioningEventId::CNavPositioningEventId(const CNavPositioningEventId &other)
    : CNavRingEventId(other)
{
}

CNavDistanceTimeEventId::CNavDistanceTimeEventId(const CNavDistanceTimeEventId &other)
    : CNavRingEventId(other)
{
}
