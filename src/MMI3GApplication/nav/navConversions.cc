/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CNavRouteC1Ev=0x0833d098 _ZN9CNavRouteD1Ev=0x0833d48c _ZN19CNavRouteDescriptorC1Ev=0x085cee00 _ZN22CNavLocationDescriptorC1Ev=0x085cfef0 _ZN22CNavLocationDescriptorD1Ev=0x0855e270 _ZN16CHmiLocationDataC1Ev=0x08345418 _ZN16CHmiLocationDataD1Ev=0x08112304 _ZN20CHmiRouteDestinationC1Ev=0x0833f6c0 _ZN20CHmiRouteDestinationD1Ev=0x0833f620 */
#include "CHBString.h"

class CNavRoute {
public:
    CNavRoute();
    ~CNavRoute();
    CNavRoute &operator=(const CNavRoute &other) __asm__("FUN_0833e998");
    CHBString toString() const __asm__("FUN_0833e0d8");

private:
    int m_0[3];
};

struct CNavRouteDescriptor {
    CNavRouteDescriptor();
    void convertFrom(const CNavRoute &route) __asm__("FUN_085cee48");
    void convertTo(CNavRoute &route) const __asm__("FUN_085cee14");
    bool operator==(const CNavRouteDescriptor &other) const __asm__("FUN_085ceec8");
    CHBString toString() const __asm__("FUN_085cee7c");

    int m_routeID;
    int m_version;
};

struct CHmiLocationData {
    CHmiLocationData();
    ~CHmiLocationData();
    CHmiLocationData &operator=(const CHmiLocationData &other) __asm__("FUN_08344ee0");
    int m_0[25];
};

struct CNavLocationDescriptor {
    CNavLocationDescriptor();
    ~CNavLocationDescriptor();
    CNavLocationDescriptor &operator=(const CNavLocationDescriptor &other) __asm__("FUN_085655c4");
    void convertFrom(const CHmiLocationData &location) __asm__("FUN_085d0308");
    void convertTo(CHmiLocationData &location) const __asm__("FUN_085cff28");
    bool operator==(const CNavLocationDescriptor &other) const __asm__("FUN_085d004c");
    int m_0[26];
};

struct CHmiRouteDestination : public CHmiLocationData {
    CHmiRouteDestination();
    ~CHmiRouteDestination();
    void setDestinationType(int type) { m_destinationType = type; }
    CNavRoute m_route;
    int m_destinationType;
};

struct CNavRouteDestination : public CNavLocationDescriptor {
    void convertFrom(const CHmiRouteDestination &destination) __asm__("FUN_085cfab8");
    void convertTo(CHmiRouteDestination &destination) const __asm__("FUN_085cfa28");
    bool isEqual(const CNavRouteDestination &other) const __asm__("FUN_085cf950");
    CNavRouteDescriptor m_route;
    int m_destinationType;
};

class CHmiRoute {
public:
    void setName(const CHBString &name) __asm__("FUN_0833ea88");
    void setIndexOfCurrentDestination(int index) __asm__("FUN_0833eab6");
    void clear() __asm__("FUN_08153734");
    void append(const CHmiRouteDestination &destination) __asm__("FUN_0813d140");
};

class CNavRouteDestinationList {
public:
    int count() const { return m_count; }
    const CNavRouteDestination &operator[](int index) const __asm__("FUN_08574eec");
    bool isEqual(const CNavRouteDestinationList &other) const __asm__("FUN_085cf19c");

private:
    int m_count;
    int m_4[31];
};

struct CNavRouteInfo {
    void convertTo(CHmiRoute &route) const __asm__("FUN_085cf08c");
    bool operator==(const CNavRouteInfo &other) const __asm__("FUN_085cf1c8");

    CNavRouteDestinationList m_destinations;
    CHBString m_name;
    int m_indexOfCurrentDestination;
    int m_routeID;
};

CHBString CNavRouteDescriptor::toString() const
{
    CNavRoute route;
    convertTo(route);
    return route.toString();
}

void CNavRouteInfo::convertTo(CHmiRoute &route) const
{
    route.setName(m_name);
    route.setIndexOfCurrentDestination(m_indexOfCurrentDestination);
    route.clear();
    int count = m_destinations.count();
    for (int i = 0; i < count; i++) {
        CHmiRouteDestination destination;
        m_destinations[i].convertTo(destination);
        route.append(destination);
    }
}

bool CNavRouteInfo::operator==(const CNavRouteInfo &other) const
{
    return m_destinations.isEqual(other.m_destinations) && m_name == other.m_name
        && m_indexOfCurrentDestination == other.m_indexOfCurrentDestination && m_routeID == other.m_routeID;
}

bool CNavRouteDestination::isEqual(const CNavRouteDestination &other) const
{
    return m_destinationType == other.m_destinationType && *static_cast<const CNavLocationDescriptor *>(this) == other && m_route == other.m_route;
}

void CNavRouteDestination::convertTo(CHmiRouteDestination &destination) const
{
    destination.setDestinationType(m_destinationType);
    CNavRoute route;
    m_route.convertTo(route);
    destination.m_route = route;
    CHmiLocationData location;
    CNavLocationDescriptor::convertTo(location);
    static_cast<CHmiLocationData &>(destination) = location;
}

void CNavRouteDestination::convertFrom(const CHmiRouteDestination &destination)
{
    m_destinationType = destination.m_destinationType;
    CNavRouteDescriptor route;
    route.convertFrom(destination.m_route);
    m_route = route;
    CNavLocationDescriptor location;
    location.convertFrom(destination);
    static_cast<CNavLocationDescriptor &>(*this) = location;
}
