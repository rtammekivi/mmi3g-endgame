#ifndef CGROUTESEGMENT_H
#define CGROUTESEGMENT_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"

class CGCoordinates {
public:
    CGCoordinates();
    CGCoordinates(const int &longitude, const int &latitude);
    CGCoordinates(const CGCoordinates &other);
    ~CGCoordinates();
    CHBString toString() const __asm__("FUN_08340560");
    bool operator==(const CGCoordinates &other) const __asm__("FUN_08340448");
    CGCoordinates &operator=(const CGCoordinates &other) __asm__("FUN_08340678");

private:
    int m_0[2];
};

class CGSegmentId {
public:
    CGSegmentId();
    CGSegmentId(const CGSegmentId &other);
    ~CGSegmentId();
    CHBString &toString(CHBString &text) const __asm__("FUN_081b060c");
    bool operator==(const CGSegmentId &other) const __asm__("FUN_081b029c");
    CGSegmentId &operator=(const CGSegmentId &other) __asm__("FUN_081b03bc");
    void clear() __asm__("FUN_081b02d4");
    void set(int tile, int segment, int level, int offset) __asm__("FUN_081b047c");

private:
    int m_0[5];
};

class CNavLocation;

class CGLocationText {
public:
    CGLocationText();
    CGLocationText(const CGLocationText &other);
    ~CGLocationText();
    bool operator==(const CGLocationText &other) const __asm__("FUN_0834483c");
    CGLocationText &operator=(const CGLocationText &other) __asm__("FUN_0834498c");
    CGLocationText &operator=(const CNavLocation &location) __asm__("FUN_0834498c");

private:
    int m_0[8];
};

class CGManeuverStep;

class CGManeuverDescriptor {
public:
    CGManeuverDescriptor();
    CGManeuverDescriptor(unsigned char direction, unsigned char angle);
    CGManeuverDescriptor(const CGManeuverDescriptor &other);
    ~CGManeuverDescriptor();
    CHBString toString() const __asm__("FUN_0833fc08");
    bool operator==(const CGManeuverDescriptor &other) const __asm__("FUN_0833fcec");
    CGManeuverDescriptor &operator=(const CGManeuverDescriptor &other) __asm__("FUN_08340234");
    int append(const CGManeuverStep &step) __asm__("FUN_083403f0");

private:
    int m_0[6];
};

class CHBMemoryStream {
public:
    CHBMemoryStream();
    CHBMemoryStream(const CHBMemoryStream &other);
    ~CHBMemoryStream();
    bool operator==(const CHBMemoryStream &other) const __asm__("FUN_0807d8e4");
    CHBMemoryStream &operator=(const CHBMemoryStream &other) __asm__("FUN_0807d6b4");
    const int &size() const { return m_size; }
    int length() const { return m_size; }
    void rewind() { m_20 = 0; }

private:
    int m_0[4];
    int m_size;
    int m_20;
};

class CGSignpostEntry;

class CGSignPostInfo {
public:
    CGSignPostInfo();
    CGSignPostInfo(const CGSignPostInfo &other);
    ~CGSignPostInfo();
    CHBString toString() const __asm__("FUN_083411ac");
    bool operator==(const CGSignPostInfo &other) const __asm__("FUN_08341394");
    CGSignPostInfo &operator=(const CGSignPostInfo &other) __asm__("FUN_08341458");
    int append(const CGSignpostEntry &entry) __asm__("FUN_08341788");

private:
    int m_0[6];
};

class CGPois {
public:
    CGPois();
    CGPois(const CGPois &other);
    ~CGPois();
    int count() const { return m_0[0]; }
    bool operator==(const CGPois &other) const __asm__("FUN_08335960");
    CGPois &operator=(const CGPois &other) __asm__("FUN_08335b00");
    void append(const CNavLocation &location) __asm__("FUN_0814d244");

private:
    int m_0[11];
};

class CGRouteSegment {
    friend class CGRouteTreeNode;
    friend class CGNavDevRTSM;
    friend class CGNavDevRTv2SM;

public:
    CGRouteSegment();
    CGRouteSegment(const CGRouteSegment &segment);
    ~CGRouteSegment();
    CGRouteSegment &operator=(const CGRouteSegment &segment) __asm__("FUN_0833be90");
    CHBString &nodeText(CHBString &text, int type) const __asm__("FUN_0833ad58");
    CHBString &routeText(CHBString &text, int type) const __asm__("FUN_0833ac80");
    CHBString &destinationText(CHBString &text, int type) const __asm__("FUN_0833ae54");
    CHBString toString() const __asm__("FUN_0833af28");
    CHBList<CHBString> &dump(CHBList<CHBString> &lines) const __asm__("FUN_0833c074");
    bool isSameContent(const CGRouteSegment &segment) const __asm__("FUN_0833b53c");
    bool operator==(const CGRouteSegment &segment) const __asm__("FUN_0833b7dc");
    const int &routeHandle() const { return m_routeHandle; }
    int distance() const { return m_distance; }
    int remainingDistance() const { return m_remainingDistance; }
    int nodeType() const { return m_nodeType; }
    int routeType() const { return m_routeType; }
    int isExpandable() const { return m_isExpandable; }
    int isCalculatedRoute() const { return m_routeType == 1 || m_routeType == 3; }
    const CGSegmentId &segmentId() const { return m_id; }
    void setNodeType(int nodeType) { m_nodeType = nodeType; }
    void setRouteType(int routeType) { m_routeType = routeType; }
    void setExpandable(int isExpandable) { m_isExpandable = isExpandable; }
    void setId(const CGSegmentId &id) { m_id = id; }
    const CGSegmentId &parentSegmentId() const { return m_parentId; }
    void setParentId(const CGSegmentId &parentId) { m_parentId = parentId; }
    int &nodeType() { return m_nodeType; }
    int &routeHandle() { return m_routeHandle; }

    int m_nodeType;
    int m_routeType;
    int m_isExpandable;
    CGSegmentId m_id;
    CGSegmentId m_parentId;
    int m_childCount;
    int m_routeHandle;
    int m_restrictions;
    int m_status;
    int m_distance;
    int m_remainingDistance;
    int m_eta;
    int m_timeZone;
    CGLocationText m_location;
    int m_country;
    int m_state;
    int m_language;
    int m_roadClass;
    CGCoordinates m_start;
    CGCoordinates m_end;
    CGCoordinates m_southWest;
    CGCoordinates m_northEast;
    CGCoordinates m_changeSouthWest;
    CGCoordinates m_changeNorthEast;
    CHBString m_street;
    CHBString m_turnToStreet;
    CHBString m_intersection;
    CGManeuverDescriptor m_maneuver;
    CHBMemoryStream m_icon;
    CGSignPostInfo m_signPost;
    int m_motorwayMeters;
    int m_tollMeters;
    int m_alternatives;
    CGPois m_pois;
    int m_destinationType;
    int m_gdtId;
    int m_gdtSubId;
    int m_isCyclic;
    int m_access;
    CHBString m_gdtPath;
    int m_importance;
    int m_properties;
    int m_heading;
    int m_direction;
    CGCoordinates m_destination;
};

#endif
