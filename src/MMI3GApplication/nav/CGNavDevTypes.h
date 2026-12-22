#ifndef CGNAVDEVTYPES_H
#define CGNAVDEVTYPES_H

#pragma interface

#include "CGRouteSegment.h"
#include "CHBList.h"
#include "CHBTrace.h"
#include "CNavRoute.h"

CHBMemoryStream &operator>>(CHBMemoryStream &stream, CHBString &value) __asm__("FUN_0807809c");

const char *mostFunctionName(int functionId) __asm__("FUN_08d883f8");
const char *navResultName(int result) __asm__("FUN_08d89e18");
const char *navCriterionName(int criterion) __asm__("FUN_08d89d20");
const char *navMetricSystemName(int metricSystem) __asm__("FUN_08d89dc0");
const char *navWaypointErrorName(int error) __asm__("FUN_0833994c");
const char *navTrailVisibilityName(int visibility) __asm__("FUN_083399d8");
const char *navRecordingModeName(int mode) __asm__("FUN_08339998");
const char *navTrackpointModeName(int mode) __asm__("FUN_08339a18");

class CGNavDevSegmentId {
public:
    CGNavDevSegmentId();
    CHBString toString() const __asm__("FUN_08339810");

private:
    int m_0[4];
};

class CGNavDevWaypoint {
public:
    CGNavDevWaypoint();
    CHBString toString() const __asm__("FUN_08339344");

private:
    int m_0[7];
};

class CGNavDevSegments {
public:
    CGNavDevSegments();
    ~CGNavDevSegments();
    const int &count() const { return m_count; }
    CGRouteSegment &at(int index) __asm__("FUN_08162d44");
    const CGRouteSegment &at(int index) const __asm__("FUN_08132548");

private:
    int m_count;
    int m_4[94];
};

class CGNavDevValue {
public:
    CHBString toString() const __asm__("FUN_0833cb38");
    const int &criterion() const { return m_criterion; }

    CHBString m_name;
    int m_isNavigable;
    int m_hasDetail;
    int m_12[3];
    int m_criterion;
};

class CGNavDevValues {
public:
    CGNavDevValues();
    ~CGNavDevValues();
    const int &count() const { return m_count; }
    const CGNavDevValue &at(int index) const __asm__("FUN_08132350");

private:
    int m_count;
    int m_4[19];
};

class CGNavDevIntList {
public:
    CGNavDevIntList();
    ~CGNavDevIntList();
    const int &count() const { return m_count; }
    const int &at(int index) const __asm__("FUN_080d3950");

private:
    int m_count;
    int m_4[3];
};

class CGNavDevByteList {
public:
    void append(const unsigned char &value) __asm__("FUN_08066ae0");
    CGNavDevByteList();
    ~CGNavDevByteList();
    const int &count() const { return m_count; }
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

private:
    int m_count;
    int m_4[3];
};

class CGNavDevTextList {
public:
    CGNavDevTextList();
    CGNavDevTextList(int capacity);
    ~CGNavDevTextList();
    const int &count() const { return m_count; }
    CHBString &at(int index) __asm__("FUN_080643b4");
    const CHBString &at(int index) const __asm__("FUN_0806c590");

private:
    int m_count;
    int m_4[3];
};

class CGNavDevLane {
public:
    CHBString toString() const __asm__("FUN_0833aaa0");
};

class CGNavDevLanes {
public:
    CGNavDevLanes();
    ~CGNavDevLanes();
    const int &count() const { return m_count; }
    const CGNavDevLane &at(int index) const __asm__("FUN_080c1678");

private:
    int m_count;
    int m_4[15];
};

class CGNavDevSpeaker {
public:
    CHBString toString() const __asm__("FUN_0833a928");
};

class CGNavDevSpeakers {
public:
    const int &count() const { return m_count; }
    const CGNavDevSpeaker &at(int index) const __asm__("FUN_08584d20");

private:
    int m_count;
};

class CGNavDevSignpost {
public:
    CGNavDevSignpost();
    ~CGNavDevSignpost();
    CHBString toString() const __asm__("FUN_083411ac");

private:
    int m_0[6];
};

class CGNavDevLocations {
public:
    ~CGNavDevLocations();
    const int &count() const { return m_count; }
    const CNavLocation &at(int index) const __asm__("FUN_083354fc");

private:
    int m_count;
    int m_4[10];
};

class CGNavDevBestMatches {
public:
    CGNavDevBestMatches();
    CHBString toString() const __asm__("FUN_08335770");
    const CGNavDevLocations &locations() const { return m_locations; }

private:
    int m_0[6];
    CGNavDevLocations m_locations;
};

class CGNavDevIconStream {
public:
    CGNavDevIconStream();
    ~CGNavDevIconStream();
    const int &size() const { return m_size; }

private:
    int m_0[4];
    int m_size;
    int m_20;
};

class CGNavDevVersionIds {
public:
    CGNavDevVersionIds();

    int m_routeTree;
    int m_routeGuidance;
    int m_audio;
    int m_disk;
    int m_control;
    int m_language;
    int m_roadDistance;
    int m_speechOutput;
    int m_waypoint;
    int m_speech;
    int m_lastDescriptor;
    int m_prepareRoute;
    int m_locationInput;
    int m_onOff;
    int m_intersection;
    int m_zipCode;
};

#endif
