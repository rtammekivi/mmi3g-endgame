#ifndef CNAVSECTIONINFO_H
#define CNAVSECTIONINFO_H

#pragma interface

#include "CGNavDevRequests.h"

class CGManeuverStep {
public:
    CGManeuverStep();
    ~CGManeuverStep();

    int m_type;
    unsigned char m_direction;
    unsigned char m_angle;
};

struct CNavManeuverElement {
    int m_0;
    int m_type;
    unsigned char m_direction;
    unsigned char m_angle;
};

class CNavManeuverElements {
public:
    explicit CNavManeuverElements(int capacity);
    ~CNavManeuverElements();
    int count() const __asm__("FUN_08e37d7c");
    const CNavManeuverElement &at(int index) const __asm__("FUN_08e37f6c");

private:
    int m_0[11];
};

struct CNavSignpostText {
    int type() const { return m_type; }
    const CHBString &text() const { return m_text; }

    int m_0;
    int m_type;
    CHBString m_text;
};

class CNavSignposts {
public:
    explicit CNavSignposts(int capacity);
    ~CNavSignposts();
    int count() const { return m_count; }
    const CNavSignpostText &at(int index) const __asm__("FUN_08e34218");
    int load(const char *data) __asm__("FUN_08e3453c");

private:
    int m_0[4];
    int m_count;
    int m_20[5];
};

class CNavSectionData {
public:
    int getStatus(int id, int &status) const __asm__("FUN_08e357d4");
    int getNumber(int id, int &number) const __asm__("FUN_08e35770");
    int getText(int id, CHBString &text) const __asm__("FUN_08e35870");
    int getRouteType(int &routeType) const __asm__("FUN_08e35b68");
    int getTurnToStreet(CHBString &street) const __asm__("FUN_08e35908");
    int getIntersection(CHBString &intersection, int options) const __asm__("FUN_08e35bf0");
    int getAlternatives(int &alternatives) const __asm__("FUN_08e35b2c");
    int getSignposts(CNavSignposts &signposts) const __asm__("FUN_08e35628");
    int getLocation(CNavTripStart &location) const __asm__("FUN_08e35ba4");
    int getPoisOnRoute(CNavTripStarts &locations) const __asm__("FUN_08e35500");
    int getPois(CNavTripStarts &locations) const __asm__("FUN_08e35518");

private:
    int m_0[1];
};

class CNavSectionInfo {
public:
    const CGSegmentId &segmentId() const { return m_segmentId; }
    const CNavSectionData &data() const { return m_data; }
    int getNumber(int id, int &number) const { return m_data.getNumber(id, number); }
    int getEta(int &eta, int &time) const __asm__("FUN_08d6b414");
    void getStatus(CHBString &street, int &distance, int &remainingDistance, int &status, int &isExpandable) const __asm__("FUN_08d6b3fc");
    int getPosition(int id, int &longitude, int &latitude) const __asm__("FUN_08d6b470");
    int getBoundingBox(int &west, int &south, int &east, int &north) const __asm__("FUN_08d6b444");
    int getWayChangeBoundingBox(int &west, int &south, int &east, int &north) const __asm__("FUN_08d88148");
    int getManeuver(unsigned char &direction, unsigned char &angle, CNavManeuverElements &elements) const __asm__("FUN_08d6b42c");

private:
    int m_0;
    CGSegmentId m_segmentId;
    CNavSectionData m_data;
};

void navManeuver(const CNavManeuverElements &elements, CGManeuverDescriptor &maneuver) __asm__("FUN_08d89d34");
CGSignPostInfo &navSignpost(CGSignPostInfo &signpost, const CNavSignposts &source) __asm__("FUN_08d8b02c");
CGNavDevSignpost &navSignpost(CGNavDevSignpost &signpost, const CNavSignposts &source) __asm__("FUN_08d8b02c");
CGSignPostInfo &navSignpost(CGSignPostInfo &signpost, const CNavTripStart &source) __asm__("FUN_08d8b138");

#endif
